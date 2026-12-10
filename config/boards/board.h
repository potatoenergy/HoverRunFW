// board.h - выбор карты пинов по ревизии платы (make BOARD=...)
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#pragma once

#if defined(BOARD_YST_DXT_J20_V4)
#include "yst_dxt_j20_v4.h"
#elif defined(BOARD_YST_DXT_J20_V51)
#include "yst_dxt_j20_v51.h"
#else
// По умолчанию V5.1; неизвестное имя BOARD - ошибка сборки
#error "Unknown BOARD: use YST_DXT_J20_V4 or YST_DXT_J20_V51"
#endif