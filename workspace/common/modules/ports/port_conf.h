#ifndef PORT_CONF_H
#define PORT_CONF_H
#include <stdbool.h>

typedef struct {
    int  screen_w, screen_h;    /* 0 = дефолт устройства */
    int  overscan_x, overscan_y;
    char scale[16];             /* "integer" | "fit" | "fill" */
    int  cpu_mhz;               /* 0 = не менять */
    int  cpu_percent;           /* 0 = 100% */
} PortConf;

bool port_conf_load(PortConf *c, const char *port_dir);
bool port_conf_save(const PortConf *c, const char *port_dir);

#endif
