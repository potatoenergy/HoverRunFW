# HoverRunFW modular

Прошивка гироскутера **AT32F413RCT7** (платы YST-DXT-J20 V4 / V5.1) с прямым
управлением от пульта **HotRC DS600** через приёмник F-06A (PWM), без Arduino
и ESP32 между ними.

Модульная переработка [hwalli92/HoverRunFW](https://github.com/hwalli92/HoverRunFW)
и [zuzya3010/HoverRunFW](https://github.com/zuzya3010/HoverRunFW).

## Возможности

- Прямой приём PWM CH1/CH2 на PB10/PB11 (EXTI + DWT, точность ~1 мкс)
- Арминг по нейтрали, failsafe 150 мс, плавный рамп
- Альтернативный UART-режим (`CONTROL_UART`)
- Исправлены дефекты оригинала: рассинхрон `pwm_res` и «гейт скачков»
- Ревизии плат выбираются флагом `BOARD=...`

## Сборка

```bash
nix-shell
make clean
make BOARD=YST_DXT_J20_V51     # или YST_DXT_J20_V4
ls -lh build/hover.hex
```

## Прошивка

Удерживая кнопку питания на плате:

```bash
./tools/flash.sh
./tools/flash.sh unlock        # снять защиту, затем обесточить и повторить flash.sh
```

OpenOCD патчится в `shell.nix` под AT32F413 (id 0x240). Чтобы не нужен был
`sudo`: `services.udev.packages = [ pkgs.openocd ];` в `configuration.nix`
и `nixos-rebuild switch`.

## Подключение F-06A (4 провода)

![otter](https://github.com/hwalli92/HoverRunFW/raw/main/Docs/pinout.png)

| Провод приёмника | Куда на плате | Пин |
|---|---|---|
| CH1 S | Right Sensor Board, R_TX | PB10 |
| CH2 S | Right Sensor Board, R_RX | PB11 |
| +5V | **Left Hall Cable**, красный | — |
| GND | **Left Hall Cable**, чёрный | — |

Сигнальные провода — через резистор 1 кОм. Опционально 100 нФ сигнал–GND у
платы. EXT-V не подключать.

> На Right Sensor Board нет +5В: чёрный там VSW (~15 В), красный VBat (36–42 В).
> На Right Hall цвета инвертированы (+5В чёрный, GND красный). Питание
> приёмника берётся с Left Hall. Перед включением прозвонить GND на минус
> батареи и замерить 4.8–5.2 В между выбранными +5В и GND.

## Настройка DS600

- **Бинд:** питание приёмника → кнопка BIND → включить пульт; ровный зелёный
  = связь.
- **Микс выключить:** удержание кнопки 3 при включении; иконки mix на экране
  должны отсутствовать.
- **Реверс:** удержание кнопки 4, отклонить стик до упора.
- **Failsafe:** при связи стик в нейтрали, нажать BIND; мигает ~3 с, затем
  ровно.
- **Режим приёмника:** analog 50 Гц (синий индикатор погашен); долгое нажатие
  BIND 3 с переключает analog/digital.
- Автовыключение пульта через 15 мин простоя → failsafe-останов.

## Поведение

| Состояние | LED справа | Звук |
|---|---|---|
| Нет связи | мигает 2 Гц | тихо |
| Ждём нейтраль (арминг 0.6 с) | мигает 2 Гц | редкий писк |
| ARMED | горит ровно | короткий писк при входе |
| Потеря связи | мигает 2 Гц | быстрый писк, disarm |

При disarm выход к нулю идёт рампом ×4. Повторный арминг только с нейтрали.

## Конфигурация

Все параметры в `config/config.h`, карта пинов — в `config/boards/`.

Ключевое:

- `CONTROL_PWM` / `CONTROL_UART` — источник управления
- `RC_DEADBAND` — мёртвая зона, мкс (увеличить если ползёт в покое)
- `OUTPUT_RAMP` — плавность (меньше = плавнее, 10–15 для первых пусков)
- `RC_CH1_INVERT` / `RC_CH2_INVERT` / `RC_SWAP_CHANNELS`
- `RC_MAX_SPEED` / `RC_MAX_STEER` — потолок (500 для отладки на весу)
- `DC_CUR_LIMIT` — токовая отсечка, А
- `BAT_NUMBER_OF_CELLS` — число банок (10 для сборок 36 В)

## Калибровка

- **Батарея:** замерить напряжение мультиметром → `BAT_CALIB_REAL_VOLTAGE`,
  сырой ADC из `status` → `BAT_CALIB_ADC`.
- **Температура:** `TEMP_CAL_*` по двум точкам; предупреждения включать
  только после калибровки.

## UART-режим

Заменить `CONTROL_PWM` на `CONTROL_UART`. Скорость 115200, USART3 на
PB10/PB11 (приёмник к ним не подключать).

```
move <steer> <speed> <chksum>;   # chksum = steer + speed*1000
ping | test | start | stop | status | poweroff
```

`status` возвращает телеметрию: выходы колёс, команду, напряжение батареи,
сырой ADC.

## Структура

```
app/          точка входа
core/         тактирование, millis, poweroff
config/       config.h, карты пинов плат
drivers/      motor, rc, ui, diag
services/     drive, safety
vendor/       нетронутый код оригинала
tools/        скрипт прошивки
```

## Безопасность

Первый пуск только с поднятыми колёсами. Рамп и токовая отсечка не заменяют
механическую фиксацию. Не подавать VSW и VBat на приёмник — это 15 В и
36–42 В против допустимых 5 В. При прошивке удерживать кнопку питания, 3V3
программатора к плате не подключать.

## Лицензия

GPL-3.0-or-later, см. `LICENSE` и `COPYING`.

- Copyright (c) 2023–2026 Potato Energy / ponfertato — модульная переработка,
  RC-ввод, исправления, документация.
- Copyright (C) 2017–2018 Rene Hopf, Nico Stute, Niklas Fauth —
  hoverboard-firmware-hack.
- Copyright (C) 2019 Emanuel Feru — FOC-модель.
