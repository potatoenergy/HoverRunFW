#!/usr/bin/env bash
# Наполнение vendor/ нетронутыми файлами оригинального репозитория HoverRunFW
set -euo pipefail
cd "$(dirname "$0")"

if [ -d vendor ] && [ "${1:-}" != "--force" ]; then
  echo "vendor/ уже существует. Пересоздание: ./setup_project.sh --force"
  exit 0
fi

rm -rf .upstream vendor
git clone --depth 1 https://github.com/hwalli92/HoverRunFW .upstream

mkdir -p vendor
cp -r .upstream/Drivers vendor/Drivers
cp -r .upstream/Inc vendor/Inc
cp -r .upstream/Src vendor/Src
cp .upstream/startup_at32f413rx_hd.s vendor/
cp .upstream/AT32F413xC_FLASH.ld vendor/

# Удаляем из vendor файлы, заменённые нашими модулями, чтобы не было дублей символов
rm -f vendor/Src/main.c vendor/Src/bldc.c vendor/Src/comms.c vendor/Src/at32f4xx_it.c
rm -f vendor/Inc/config.h vendor/Inc/defines.h vendor/Inc/setup.h vendor/Inc/at32f4xx_it.h

rm -rf .upstream
echo "vendor/ готов. Сборка: nix-shell --run 'make BOARD=YST_DXT_J20_V51'"
