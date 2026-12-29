# Сборка

## libmmenu.so
    cd workspace/skeleton/libmmenu
    CC=arm-linux-gnueabihf-gcc ./build.sh
Результат: libmmenu.so → на карту рядом с бинарником MinUI или в
/mnt/.system/lib (пути могут отличаться — проверьте у вашей версии MinUI).

## Порты
1. Собрать Xash3D и OpenClaw тулчейном MinUI (тот же контейнер).
2. Положить бинарник и данные в Roms/Ports/<имя>/.
3. launch.sh уже в паке.
4. port.conf — опционально: разрешение, оверскан, cpu.

## Проверки
- `wpa_cli -i wlan0 status` — Wi-Fi живой?
- `/proc/cpuinfo` — частота CPU изменилась при запуске порта?
- Список портов появился в лаунчере — модуль проинициализирован.
