#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>

typedef enum { MOD_PRIO_LOW = 100, MOD_PRIO_DEFAULT = 50, MOD_PRIO_TOP = 10 } ModulePriority;

typedef struct Module {
    const char *name;
    int priority;                 /* меньше = раньше рисуется */
    bool (*init)(void);           /* одноразовая инициализация */
    void (*poll)(void);           /* ~1 Гц */
    void (*frame)(void);          /* каждый кадр, может рисовать overlay */
    bool (*key)(int code, bool pressed); /* true = перехвачено */
    void (*deinit)(void);
    void *ctx;
} Module;

/* Регистрация через секцию линковщика: добавил .c — модуль появился сам. */
#define MODULE_REGISTER(sym, name_, prio_, init_, poll_, frame_, key_, deinit_) \
    __attribute__((used, section("minui_modules"))) \
    static Module sym = { name_, prio_, init_, poll_, frame_, key_, deinit_, NULL }

void module_init_all(void);
void module_poll_all(void);
void module_frame_all(void);
bool module_key_all(int code, bool pressed); /* true если кто-то перехватил */
void module_deinit_all(void);

const Module *module_get(const char *name);

#endif
