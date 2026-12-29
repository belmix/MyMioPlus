#ifndef THEME_H
#define THEME_H
#include <stdint.h>

typedef struct {
    uint8_t bg[3], text[3], text_dim[3], accent[3],
            selection[3], selection_text[3], border[3];
} Palette;

/* Загрузка ini-темы с fallback на дефолт. path=".userdata/theme.ini" */
bool theme_load(const char *path);
const Palette *theme_get(void);
uint32_t theme_rgb(const uint8_t c[3]); /* -> 0x00RRGGBB для MinUI */

#endif
