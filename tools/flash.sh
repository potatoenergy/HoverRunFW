#!/usr/bin/env bash
# Прошивка AT32F413 через патченный OpenOCD; аргумент unlock снимает защиту
set -euo pipefail
cd "$(dirname "$0")/.."

EXTRA=()
if [ "${1:-}" = "unlock" ]; then
  EXTRA=(-c "stm32f1x unlock 0")
  echo "Unlock: после команды обесточьте плату на 2 с и запустите flash.sh без аргументов"
fi

sudo "$(which openocd)" \
  -f interface/stlink.cfg \
  -c "set CPUTAPID 0x2ba01477" \
  -f target/stm32f1x.cfg \
  -c "init" -c "reset halt" \
  "${EXTRA[@]}" \
  -c "flash write_image erase build/hover.hex 0 ihex" \
  -c "reset run" -c "shutdown"