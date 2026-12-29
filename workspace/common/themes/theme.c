#include "theme.h"
#include <stdio.h>
#include <string.h>

static Palette cur = {
    { 0x0A,0x0A,0x0A }, { 0xFF,0xFF,0xFF }, { 0x77,0x77,0x77 },
    { 0x00,0xC8,0xFF }, { 0x1E,0x60,0x91 }, { 0xFF,0xFF,0xFF }, { 0x33,0x33,0x33 }
};

static uint8_t *key_to_color(const char *key) {
    if (!strcmp(key, "bg")) return cur.bg;
    if (!strcmp(key, "text")) return cur.text;
    if (!strcmp(key, "text_dim")) return cur.text_dim;
    if (!strcmp(key, "accent")) return cur.accent;
    if (!strcmp(key, "selection")) return cur.selection;
    if (!strcmp(key, "selection_text")) return cur.selection_text;
    if (!strcmp(key, "border")) return cur.border;
    return NULL;
}

static void parse_hex(const char *hex, uint8_t out[3]) {
    if (hex[0] == '#') hex++;
    unsigned r, g, b;
    if (sscanf(hex, "%2x%2x%2x", &r, &g, &b) == 3) { out[0] = r; out[1] = g; out[2] = b; }
}

bool theme_load(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '=');
        if (!eq || line[0] == '#' || line[0] == ';') continue;
        *eq = 0;
        char *key = line, *val = eq + 1;
        while (*key == ' ') key++;
        size_t n = strlen(key); while (n && key[n-1] == ' ') key[--n] = 0;
        char *nl = strpbrk(val, "\r\n"); if (nl) *nl = 0;
        uint8_t *c = key_to_color(key);
        if (c) parse_hex(val, c);
    }
    fclose(f);
    return true;
}

const Palette *theme_get(void) { return &cur; }
uint32_t theme_rgb(const uint8_t c[3]) { return 0xFF000000u | (c[0]<<16) | (c[1]<<8) | c[2]; }
