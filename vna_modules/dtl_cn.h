// SPDX-License-Identifier: GPL-3.0-or-later
// DipStick Lite community localization interface, added 2026-12-21.
#pragma once
#include <stdbool.h>
#include <stdint.h>

// Must match tools/make_cnfon.py
#define CN_HASH_OFF         0x00000010u   // 16
#define CN_HASH_N           1024u
#define CN_CP_OFF           0x00001010u   // 4112
#define CN_CP_N             0x10000u      // Unicode BMP
#define CN_TRANS_OFF        0x00021010u
#define CN_TRANS_SLOT       100u
#define CN_GLYPH_SMALL_OFF  0x0003A010u   // 12x12 for size 1
#define CN_GLYPH_BIG_OFF    0x00043010u   // 20x20 for size 2-4
#define CN_GLYPH_SMALL_BYTES 72u
#define CN_GLYPH_BIG_BYTES   200u
#define CN_FILE_SIZE         (CN_GLYPH_BIG_OFF + 512u * CN_GLYPH_BIG_BYTES)
#define CN_PATH              "DIPSTICK/CN.FON"
#define CN_BACKUP_PATH       "DIPSTICK/CN.BAK"
#define CN_STAGE_PATH        "DIPSTICK/CN.NEW"
void dtl_cn_close(void);

void dtl_cn_init(void);
// Returns a pointer to a static UTF-8 buffer, or NULL when not translated.
const char *dtl_cn_translate(const char *en);
// Loads one glyph into a static buffer; fills a 7-byte packed dt_glyph_t.
// big=false: 12x12, adv 12, yo 2; big=true: 20x20, adv 20, yo 3.
bool dtl_cn_glyph(uint32_t cp, bool big, void *glyph_out, const uint8_t **bits_out);
