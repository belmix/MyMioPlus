#!/bin/sh
# Half-Life (Xash3D) — MinUI fork port pak
cd "$(dirname "$0")"
# Русская локализация: valve/resource/valve_english.txt + шрифты из hl_delta
exec ./xash3d -game valve -console 1
