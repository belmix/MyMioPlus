# Архитектура форка

## Принцип
`common` не знает про железо и модули напрямую. Всё взаимодействие — через
контракты (minui.h) и реестр модулей (module.h).

## Жизненный цикл модуля

    module_init   — при старте лаунчера (ModuleRegistry, секция minui_modules)
    module_poll   — 1 раз/сек: фоновая работа (скан Wi-Fi, DHCP)
    module_frame  — каждый кадр рендера: неблокирующие обновления UI
    module_key    — перед навигацией: модуль может перехватить кнопку
    module_deinit — atexit

## Слои

    main.c (монолит MinUI, минимальные врезки)
      └── ModuleRegistry
            ├── wifi.c     — бэкенд wpa_supplicant/udhcpc (фон, без блокировок)
            ├── wifi_ui.c  — экраны: список сетей, клавиатура, статус
            ├── ports.c    — скан Roms/Ports, fork/exec, per-port конфиг
            ├── port_conf.c— ini-парсер настроек порта
            └── theme.c    — палитра/шрифты из ini-темы

## Правила

- Ни один модуль не блокирует кадр рендера: всё долгое — в poll, в фоне.
- UI-виджеты только через контракт ui.h (ui_list_begin, ui_prompt...).
- Конфиг пользователя: .userdata/<module>.conf, формат ini.
