#!/bin/bash
# Сборка MinUI (или форка) в контейнере
set -e
cd miyoo-dev/union-miyoomini-toolchain
make shell  # первый запуск поднимет контейнер
# Внутри контейнера:
#   cd ~/workspace && make -f makefile.miyoo
# Артефакты: build/miyoo/
