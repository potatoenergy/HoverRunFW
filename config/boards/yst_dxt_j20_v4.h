// yst_dxt_j20_v4.h - карта пинов YST-DXT-J20 V4; отличия от V5.1 в токовых входах
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#pragma once

// V4 и V5.1 совпадают по назначению разъёмов; базовая карта общая
#include "yst_dxt_j20_v51.h"

// На V4 отдельные шунты LEFT_DC_CUR/RIGHT_DC_CUR могут отсутствовать;
// при плавающих токовых чтениях снизьте DC_CUR_LIMIT или откалибруйте offset.
// Точки изменения для будущих ревизий: пины Холла, OFF/BUTTON, RC-вход.