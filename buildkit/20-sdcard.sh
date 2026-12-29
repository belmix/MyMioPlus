#!/bin/bash
# Подготовка SD-карты: FAT32 + skeleton + артефакты
set -e
[ -z "$1" ] && { echo "Usage: $0 /mnt/sd"; exit 1; }
SD="$1"
# FAT32 для карт >32 ГБ — отдельной утилитой, не exFAT
[ -d "$SD/miyoo" ] || echo "Папки miyoo нет — скопируйте из workspace/skeleton/"
cp -r workspace/skeleton/* "$SD/" 2>/dev/null || true
cp -r build/miyoo/* "$SD/miyoo/" 2>/dev/null || true
mkdir -p "$SD/Roms/Ports" "$SD/Saves" "$SD/Bios"
echo "Карта готова: $SD"
