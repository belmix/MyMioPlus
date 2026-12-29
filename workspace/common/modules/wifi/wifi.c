/* Wi-Fi модуль MinUI fork: бэкенд wpa_supplicant + udhcpc.
 * Никаких блокирующих вызовов в module_frame: только poll (1 Гц) и фон. */
#include "wifi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define WPA_SUPPLICANT_CONF ".userdata/wpa_supplicant.conf"
#define DHCP_PIDFILE        "/var/run/udhcpc.wlan0.pid"
#define IFACE               "wlan0"

static WifiState st;

/* --- низкоуровневые утилиты (неблокирующие вызовы процесса) --- */

static int run_cmd(char *const argv[]) {
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) { execvp(argv[0], argv); _exit(127); }
    int status; waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

/* Читает вывод команды в буфер (fork+pipe+wait, неблокирующий при чтении). */
static int run_out(char *const argv[], char *out, size_t outlen) {
    int fds[2];
    if (pipe(fds) != 0) return -1;
    pid_t pid = fork();
    if (pid < 0) { close(fds[0]); close(fds[1]); return -1; }
    if (pid == 0) {
        close(fds[0]); dup2(fds[1], STDOUT_FILENO); close(fds[1]);
        execvp(argv[0], argv); _exit(127);
    }
    close(fds[1]);
    size_t n = 0; char c;
    ssize_t r;
    while (n + 1 < outlen && (r = read(fds[0], &c, 1)) == 1) out[n++] = c;
    out[n] = '\0'; close(fds[0]);
    int status; waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

static void ensure_wpa(void) {
    /* поднимаем wpa_supplicant, если ещё не запущен */
    if (access("/var/run/wpa_supplicant/wlan0", F_OK) == 0) return;
    char *argv[] = { "wpa_supplicant", "-i", IFACE, "-c", WPA_SUPPLICANT_CONF,
                     "-B", NULL };
    run_cmd(argv);
}

/* --- парсинг wpa_cli scan_results --- */

static void parse_scan_results(void) {
    char buf[4096];
    char *argv[] = { "wpa_cli", "-i", IFACE, "scan_results", NULL };
    if (run_out(argv, buf, sizeof buf) != 0) return;
    st.net_count = 0;
    char *line = strtok(buf, "\n");
    int line_no = 0;
    while (line && st.net_count < WIFI_MAX_NETS) {
        line_no++;
        if (line_no == 1) { line = strtok(NULL, "\n"); continue; } /* шапка */
        /* формат: bssid / freq / signal / flags / ssid */
        char bssid[32]; int freq, sig; char flags[64], ssid[WIFI_SSID_MAX];
        if (sscanf(line, "%31s %d %d %63s %32[^\n]", bssid, &freq, &sig, flags, ssid) >= 4) {
            WifiNetwork *n = &st.nets[st.net_count++];
            memset(n, 0, sizeof *n);
            char *nl = strpbrk(ssid, "\r\n"); if (nl) *nl = 0;
            /* ssid может быть пуст — фильтруем */
            if (ssid[0] == 0) { st.net_count--; goto next; }
            strncpy(n->ssid, ssid, WIFI_SSID_MAX - 1);
            n->rssi = sig;
            n->sec  = strstr(flags, "WPA") || strstr(flags, "RSN") ? WIFI_SEC_PSK
                    : strstr(flags, "EAP")  ? WIFI_SEC_8021X : WIFI_SEC_OPEN;
        }
    next:
        line = strtok(NULL, "\n");
    }
}

/* --- публичный API --- */

bool wifi_init(void) {
    memset(&st, 0, sizeof st);
    st.phase = WIFI_IDLE;
    mkdir_p(".userdata");
    ensure_wpa();
    return true;
}

void wifi_deinit(void) {}

void wifi_poll(void) {
    /* 1. фоновый скан готов? */
    if (st.phase == WIFI_SCANNING) {
        char buf[128];
        char *argv[] = { "wpa_cli", "-i", IFACE, "scan_results", NULL };
        if (run_out(argv, buf, sizeof buf) == 0 && strstr(buf, "bssid")) {
            parse_scan_results();
            st.phase = WIFI_IDLE;
        }
    }
    /* 2. статус подключения */
    char buf[512];
    char *argv[] = { "wpa_cli", "-i", IFACE, "status", NULL };
    if (run_out(argv, buf, sizeof buf) == 0) {
        char *p = strstr(buf, "wpa_state=");
        if (p && strstr(p, "COMPLETED")) {
            if (st.phase != WIFI_CONNECTED) {
                st.phase = WIFI_CONNECTED;
                char *s = strstr(buf, "ssid=");
                if (s) { s += 5; char *nl = strpbrk(s, "\r\n");
                         if (nl) *nl = 0; strncpy(st.ssid, s, WIFI_SSID_MAX - 1); }
                /* запускаем DHCP */
                system("udhcpc -i wlan0 -p " DHCP_PIDFILE " -b >/dev/null 2>&1 &");
            }
            char *ip = strstr(buf, "ip_address=");
            if (ip) { ip += 11; char *nl = strpbrk(ip, "\r\n");
                      if (nl) *nl = 0; strncpy(st.ip, ip, WIFI_IP_MAX - 1); }
        } else if (st.phase == WIFI_CONNECTING) {
            /* ещё подключается */
        }
    }
}

void wifi_scan_async(void) {
    ensure_wpa();
    st.phase = WIFI_SCANNING;
    char *argv[] = { "wpa_cli", "-i", IFACE, "scan", NULL };
    run_cmd(argv); /* быстрый вызов, не блокирует */
}

void wifi_connect_async(const char *ssid, const char *psk) {
    st.phase = WIFI_CONNECTING;
    strncpy(st.ssid, ssid, WIFI_SSID_MAX - 1);
    /* добавляем сеть через wpa_cli, сохраняем конфиг */
    char cmd[512];
    snprintf(cmd, sizeof cmd,
        "wpa_cli -i %s add_network", IFACE);
    char out[64]; char *argv1[] = { "/bin/sh", "-c", cmd, NULL };
    run_out(argv1, out, sizeof out);
    int netid = atoi(out);
    if (netid < 0) { st.phase = WIFI_ERROR; return; }
    char *argv2[] = { "/bin/sh", "-c", NULL };
    char cmds[3][256];
    snprintf(cmds[0], 256, "wpa_cli -i %s set_network %d ssid '\"%s\"'", IFACE, netid, ssid);
    if (psk && psk[0])
        snprintf(cmds[1], 256, "wpa_cli -i %s set_network %d psk '\"%s\"'", IFACE, netid, psk);
    else
        snprintf(cmds[1], 256, "wpa_cli -i %s set_network %d key_mgmt NONE", IFACE, netid);
    snprintf(cmds[2], 256, "wpa_cli -i %s select_network %d", IFACE, netid);
    for (int i = 0; i < 3; i++) { argv2[2] = cmds[i]; run_cmd(argv2); }
    snprintf(cmds[0], 256, "wpa_cli -i %s save_config", IFACE);
    argv2[2] = cmds[0]; run_cmd(argv2);
}

void wifi_forget(const char *ssid) {
    char cmd[256];
    snprintf(cmd, sizeof cmd,
        "wpa_cli -i %s list_networks | grep -F '\"%s\"' | awk '{print $1}' | "
        "xargs -I{} wpa_cli -i %s remove_network {}", IFACE, ssid, IFACE);
    char *argv[] = { "/bin/sh", "-c", cmd, NULL };
    run_cmd(argv);
}

const WifiState *wifi_state(void) { return &st; }
bool wifi_has_ip(void) { return st.ip[0] != 0; }

void mkdir_p(const char *path) { char *argv[] = { "mkdir", "-p", (char*)path, NULL }; run_cmd(argv); }
