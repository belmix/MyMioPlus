/* Модуль портов: скан Roms/Ports/*/launch.sh, per-port конфиг, fork/exec. */
#include "../module.h"
#include "port_conf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>

#define PORTS_DIR "Roms/Ports"

typedef struct { char name[128]; char path[256]; } PortEntry;
static PortEntry ports[64];
static int  port_count = 0;
static int  sel = -1;
static bool running_port = false;

static bool load_ports(void) {
    DIR *d = opendir(PORTS_DIR);
    if (!d) return false;
    port_count = 0;
    struct dirent *e;
    while ((e = readdir(d)) && port_count < 64) {
        if (e->d_name[0] == '.') continue;
        char path[512];
        snprintf(path, sizeof path, PORTS_DIR "/%s/launch.sh", e->d_name);
        if (access(path, F_OK) == 0) {
            strncpy(ports[port_count].name, e->d_name, 127);
            strncpy(ports[port_count].path, path, 255);
            port_count++;
        }
    }
    closedir(d);
    /* сортировка по имени */
    for (int i = 0; i < port_count; i++)
        for (int j = i + 1; j < port_count; j++)
            if (strcmp(ports[i].name, ports[j].name) > 0) {
                PortEntry t = ports[i]; ports[i] = ports[j]; ports[j] = t;
            }
    return true;
}

static int run_port(int idx) {
    PortEntry *p = &ports[idx];
    char cwd[256]; getcwd(cwd, sizeof cwd);
    char dir[512]; snprintf(dir, sizeof dir, PORTS_DIR "/%s", p->name);
    chdir(dir);
    PortConf conf; port_conf_load(&conf, dir);

    pid_t pid = fork();
    if (pid == 0) {
        setenv("LD_LIBRARY_PATH", ".:/mnt/.system/lib", 1); /* стаб libmmenu + sys libs */
        if (conf.cpu_percent > 0 && conf.cpu_percent != 100) {
            char cmd[256];
            snprintf(cmd, sizeof cmd, "cpufreq-set -f %d &", conf.cpu_mhz);
            system(cmd);
        }
        execl("/bin/sh", "sh", p->path, (char*)NULL);
        _exit(127);
    }
    chdir(cwd);
    running_port = true;
    int status; waitpid(pid, &status, 0);
    running_port = false;
    if (conf.cpu_percent > 0 && conf.cpu_percent != 100)
        system("cpufreq-set -f 1000 &"); /* вернуть сток (значение по устройству) */
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

/* --- Module --- */
static bool mod_init(void) { return load_ports(); }
static void mod_poll(void) { if (!running_port) load_ports(); }
static void mod_frame(void) {
    if (running_port || sel < 0) return;
    // отрисовка списка портов через ui_list_* аналогично wifi_ui
    for (int i = 0; i < port_count; i++) {
        // ui_list_item(ports[i].name, i == sel);
    }
}
static bool mod_key(int code, bool pressed) {
    if (running_port || !pressed || sel < 0) return false;
    if (code == PAD_BTN_UP)   { if (--sel < 0) sel = port_count - 1; return true; }
    if (code == PAD_BTN_DOWN) { sel = (sel + 1) % port_count; return true; }
    if (code == PAD_BTN_A)    { int rc = run_port(sel);
        if (rc != 0) { /* ui_message("port exited", rc) */ } return true; }
    return false;
}

MODULE_REGISTER(mod_ports, "ports", MOD_PRIO_DEFAULT, mod_init, mod_poll, mod_frame, mod_key, NULL);
