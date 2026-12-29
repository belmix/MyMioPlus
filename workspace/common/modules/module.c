#include "module.h"
#include <stdio.h>
#include <string.h>

extern const Module __start_minui_modules[] __attribute__((weak));
extern const Module __stop_minui_modules[]  __attribute__((weak));

#define MOD_BEGIN() const Module *m = __start_minui_modules
#define MOD_END()   m < __stop_minui_modules
#define MOD_NEXT()  ++m
#define MOD_OK(m)   ((m) && (m)->name)

static bool inited = false;

void module_init_all(void) {
    if (inited) return;
    inited = true;
    if (!__start_minui_modules) return;
    /* инициализация по возрастанию priority (вставками) */
    for (const Module *m = __start_minui_modules; MOD_END(); MOD_NEXT()) {
        if (!MOD_OK(m)) continue;
        bool first = true;
        for (const Module *n = __start_minui_modules; n < m; n++) {
            if (MOD_OK(n) && n->priority <= m->priority) { first = false; break; }
        }
        if (first && m->init && !m->init())
            fprintf(stderr, "MOD: %s init FAILED\n", m->name);
    }
}

void module_poll_all(void) {
    if (!inited) return;
    for (const Module *m = __start_minui_modules; MOD_END(); MOD_NEXT())
        if (MOD_OK(m) && m->poll) m->poll();
}

void module_frame_all(void) {
    if (!inited) return;
    for (const Module *m = __start_minui_modules; MOD_END(); MOD_NEXT())
        if (MOD_OK(m) && m->frame) m->frame();
}

bool module_key_all(int code, bool pressed) {
    if (!inited) return false;
    for (const Module *m = __start_minui_modules; MOD_END(); MOD_NEXT())
        if (MOD_OK(m) && m->key && m->key(code, pressed)) return true;
    return false;
}

void module_deinit_all(void) {
    if (!inited) return;
    inited = false;
    for (const Module *m = __stop_minui_modules - 1; m >= __start_minui_modules; m--)
        if (MOD_OK(m) && m->deinit) m->deinit();
}

const Module *module_get(const char *name) {
    for (const Module *m = __start_minui_modules; MOD_END(); MOD_NEXT())
        if (MOD_OK(m) && strcmp(m->name, name) == 0) return m;
    return NULL;
}
