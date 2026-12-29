#!/bin/sh
# Сборка стаба libmmenu.so
set -e
${CC:-arm-linux-gnueabihf-gcc} -shared -fPIC -O2 mmenu.c -o libmmenu.so
echo "libmmenu.so готов. Скопируйте рядом с бинарником MinUI или в /mnt/.system/lib"
