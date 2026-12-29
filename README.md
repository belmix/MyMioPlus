# MinUI Fork — «Onion-like» лаунчер для Miyoo Mini Plus

Полный исходный набор проекта: модуляризованный MinUI + Wi-Fi, порты,
темы, конфиг, стаб libmmenu и buildkit для сборки.

## Структура

    workspace/            — исходники (клон MinUI, сюда ложим наше)
      common/             — общий код MinUI
        modules/          — наши модули (реестр, wifi, ports)
        themes/           — парсер тем
      skeleton/           — корень SD-карты (паки портов, стаб libmmenu)
    buildkit/             — скрипты сборки и подготовки карты
    docs/                 — архитектура, интеграция, чек-листы, грабли

## Порядок сборки

1. `bash buildkit/00-setup-host.sh`   — Docker, тулчейн, клон MinUI
2. `bash buildkit/10-build.sh`        — сборка в контейнере
3. `bash buildkit/20-sdcard.sh /mnt/sd` — сборка карты
4. Карта → Miyoo Mini Plus, загрузка, проверка по docs/CHECKLIST.md

## Порядок подключения модулей

1. Применить патчи: `minui.h.patch`, `main.c.patch`, `makefile.miyoo.patch`
   (docs/patches/).
2. Добавить модули в workspace/common/modules/.
3. Собрать libmmenu.so: `bash workspace/skeleton/libmmenu/build.sh`.
4. Прогнать чек-лист фазы 1: docs/CHECKLIST.md.
