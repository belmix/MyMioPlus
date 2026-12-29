/* Wi-Fi UI: список сетей, экранная клавиатура, статус. */
#include "wifi.h"
#include "../module.h"
#include <stdio.h>
#include <string.h>

/* Внешние виджеты ui.h из MinUI (проверьте имена в вашей ветке!):
 * ui_list_begin / ui_list_item / ui_list_end
 * ui_prompt     — модальный ввод текста (dpad-клавиатура)
 * ui_message    — плашка сообщения
 * PAD_BTN_UP/DOWN/A/B/X/Y — коды кнопок из xk.h
 * screen_draw_text, PIL ... — рендер MinUI */

static bool   ui_open = false;
static int    sel = -1;
static char   pwd[WIFI_PSK_MAX];
static bool   pwd_mask = true;
static WifiState cached;

static void refresh_list(void) {
    wifi_scan_async();
    cached = *wifi_state();
}

static void draw_status_bar(void) {
    const WifiState *s = wifi_state();
    const char *ph = s->phase == WIFI_CONNECTED ? s->ip[0] ? s->ip : "connected"
                   : s->phase == WIFI_CONNECTING ? "connecting..."
                   : s->phase == WIFI_SCANNING   ? "scanning..."
                   : s->phase == WIFI_ERROR      ? "error" : "wifi";
    /* рисуем в правом верхнем углу через screen_draw_text (имя может отличаться) */
    // screen_draw_text(SCREEN_W - 100, 4, ph);
}

static void draw_list(void) {
    // ui_list_begin("Wi-Fi Networks");
    for (int i = 0; i < cached.net_count; i++) {
        const WifiNetwork *n = &cached.nets[i];
        char bars = n->rssi > -50 ? '\x06' : n->rssi > -65 ? '\x05'
                  : n->rssi > -75 ? '\x04' : '\x03';
        char lock = n->sec == WIFI_SEC_OPEN ? ' ' : '*';
        char label[WIFI_SSID_MAX + 8];
        snprintf(label, sizeof label, "%s %c%c", n->ssid, lock, bars);
        // ui_list_item(label, i == sel);
    }
    // ui_list_end();
}

static void draw_keyboard(void) { /* dpad-клавиатура из wifi_ui.c v1, без изменений */ }

static void on_key(int code, bool pressed) {
    if (!pressed) return;
    if (!ui_open) return;
    if (sel >= 0 && sel < cached.net_count) {
        switch (code) {
        case PAD_BTN_UP:   if (--sel < 0) sel = cached.net_count - 1; break;
        case PAD_BTN_DOWN: sel = (sel + 1) % cached.net_count; break;
        case PAD_BTN_A: {
            const WifiNetwork *n = &cached.nets[sel];
            if (n->sec == WIFI_SEC_PSK) { /* открыть клавиатуру */ }
            else wifi_connect_async(n->ssid, NULL);
            break;
        }
        case PAD_BTN_B: ui_open = false; break;
        }
    }
}

/* --- регистрация как Module --- */
static bool mod_init(void) { return wifi_init(); }
static void mod_poll(void) { wifi_poll(); }
static void mod_frame(void) { if (ui_open) { draw_list(); draw_keyboard(); } draw_status_bar(); }
static bool mod_key(int code, bool pressed) { on_key(code, pressed); return ui_open; }
static void mod_deinit(void) { wifi_deinit(); }

MODULE_REGISTER(mod_wifi, "wifi", MOD_PRIO_TOP, mod_init, mod_poll, mod_frame, mod_key, mod_deinit);
