#include "port_conf.h"
#include <stdio.h>
#include <string.h>

static void trim(char *s) {
    while (*s == ' ' || *s == '\t') s++;
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r' || s[n-1] == ' ')) s[--n] = 0;
}

bool port_conf_load(PortConf *c, const char *dir) {
    memset(c, 0, sizeof *c);
    strcpy(c->scale, "fit");
    char path[512];
    snprintf(path, sizeof path, "%s/port.conf", dir);
    FILE *f = fopen(path, "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = 0; char *key = line, *val = eq + 1;
        trim(key); trim(val);
        if      (!strcmp(key, "screen_w"))    c->screen_w = atoi(val);
        else if (!strcmp(key, "screen_h"))    c->screen_h = atoi(val);
        else if (!strcmp(key, "overscan_x"))  c->overscan_x = atoi(val);
        else if (!strcmp(key, "overscan_y"))  c->overscan_y = atoi(val);
        else if (!strcmp(key, "scale"))       strncpy(c->scale, val, 15);
        else if (!strcmp(key, "cpu_mhz"))     c->cpu_mhz = atoi(val);
        else if (!strcmp(key, "cpu_percent")) c->cpu_percent = atoi(val);
    }
    fclose(f);
    return true;
}

bool port_conf_save(const PortConf *c, const char *dir) {
    char path[512];
    snprintf(path, sizeof path, "%s/port.conf", dir);
    FILE *f = fopen(path, "w");
    if (!f) return false;
    fprintf(f, "screen_w=%d\nscreen_h=%d\noverscan_x=%d\noverscan_y=%d\n"
               "scale=%s\ncpu_mhz=%d\ncpu_percent=%d\n",
            c->screen_w, c->screen_h, c->overscan_x, c->overscan_y,
            c->scale, c->cpu_mhz, c->cpu_percent);
    fclose(f);
    return true;
}
