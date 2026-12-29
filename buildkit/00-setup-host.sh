#!/bin/bash
# Подготовка хоста: Docker + тулчейн + клон MinUI
set -e
command -v docker >/dev/null || { echo "Установите Docker"; exit 1; }

mkdir -p miyoo-dev && cd miyoo-dev
[ -d union-miyoomini-toolchain ] || git clone \
  https://github.com/shauninman/union-miyoomini-toolchain.git
[ -d workspace ] || { git clone https://github.com/shauninman/MinUI.git workspace; }
echo "Готово: cd miyoo-dev && make -C union-miyoomini-toolchain shell"
