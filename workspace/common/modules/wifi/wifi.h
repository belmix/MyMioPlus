#ifndef WIFI_H
#define WIFI_H
#include <stdbool.h>
#include <stddef.h>

#define WIFI_MAX_NETS 16
#define WIFI_SSID_MAX 33
#define WIFI_PSK_MAX  65
#define WIFI_IP_MAX   16

typedef enum {
    WIFI_SEC_OPEN = 0,
    WIFI_SEC_PSK = 1,      /* WPA/WPA2/WPA3-PSK */
    WIFI_SEC_8021X = 2,
} WifiSecurity;

typedef struct {
    char ssid[WIFI_SSID_MAX];
    int  rssi;             /* dBm, -100..-30 */
    int  sec;              /* WifiSecurity */
    bool saved;            /* есть в известной сети */
} WifiNetwork;

typedef enum {
    WIFI_IDLE, WIFI_SCANNING, WIFI_CONNECTING, WIFI_CONNECTED, WIFI_ERROR
} WifiPhase;

typedef struct {
    WifiPhase phase;
    char ssid[WIFI_SSID_MAX];
    char ip[WIFI_IP_MAX];
    int  rssi;
    char error[128];
    WifiNetwork nets[WIFI_MAX_NETS];
    int  net_count;
} WifiState;

bool wifi_init(void);
void wifi_deinit(void);
void wifi_poll(void);                          /* вызывается ~1 Гц */
void wifi_scan_async(void);                    /* стартует фоновый скан */
void wifi_connect_async(const char *ssid, const char *psk);
void wifi_forget(const char *ssid);
const WifiState *wifi_state(void);
bool wifi_has_ip(void);

#endif
