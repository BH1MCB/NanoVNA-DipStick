// SPDX-License-Identifier: GPL-3.0-or-later
// DipStick Lite community localization module, added 2026-12-21.
// Compile with -DDTL_CN_STUB for the PC simulator (no SD card there).
#include "dtl_cn.h"
#include <stddef.h>

#if !defined(DTL_CN_STUB) && !defined(DTL_CN_HOST)
#include "../nanovna.h"
#endif

#if (defined(__USE_SD_CARD__) || defined(DTL_CN_HOST)) && !defined(DTL_CN_STUB)
#include "dtl_fonts.h"
#include <string.h>

#define FNV_BASIS 2166136261u
#define FNV_PRIME 16777619u

static bool cn_ok;
static char cn_buf[96];
static uint8_t cn_bits[CN_GLYPH_BIG_BYTES];

static uint32_t fnv1a(const char *s) {
  uint32_t h = FNV_BASIS;
  for (; *s; s++) {
    h ^= (uint8_t)*s;
    h *= FNV_PRIME;
  }
  return h;
}

void dtl_cn_close(void) {
  if (cn_ok) f_close(fs_file);
  cn_ok = false;
}

void dtl_cn_init(void) {
  UINT br;
  uint8_t hdr[16];
  dtl_cn_close();
  if (f_mount(fs_volume, "", 1) != FR_OK) return;
  FRESULT res = f_open(fs_file, CN_PATH, FA_READ);
  if (res == FR_NO_FILE) res = f_open(fs_file, CN_BACKUP_PATH, FA_READ);
  if (res != FR_OK) return;
  f_lseek(fs_file, 0);
  if (f_read(fs_file, hdr, sizeof hdr, &br) != FR_OK || br != sizeof hdr ||
      memcmp(hdr, "CNF2", 4) != 0) {
    f_close(fs_file);
    return;
  }
  cn_ok = true;                 // keep the file open: one FIL is all the RAM allows
}

const char *dtl_cn_translate(const char *en) {
  if (!cn_ok || !en || !*en) return NULL;
  UINT br;
  uint32_t h = fnv1a(en);
  uint32_t slot = h & (CN_HASH_N - 1);
  for (unsigned i = 0; i < CN_HASH_N; i++, slot = (slot + 1) & (CN_HASH_N - 1)) {
    uint32_t off, rh;
    uint16_t len;
    if (f_lseek(fs_file, CN_HASH_OFF + slot * 4) != FR_OK ||
        f_read(fs_file, &off, 4, &br) != FR_OK || br != 4 || off == 0) return NULL;
    if (off != CN_TRANS_OFF + slot * CN_TRANS_SLOT || f_lseek(fs_file, off) != FR_OK ||
        f_read(fs_file, &rh, 4, &br) != FR_OK || br != 4) return NULL;
    if (rh != h) continue;
    if (f_read(fs_file, &len, 2, &br) != FR_OK || br != 2 || len == 0 || len > 94) return NULL;
    if (f_read(fs_file, cn_buf, len, &br) != FR_OK || br != len) return NULL;
    cn_buf[len] = 0;
    return cn_buf;
  }
  return NULL;
}

bool dtl_cn_glyph(uint32_t cp, bool big, void *glyph_out, const uint8_t **bits_out) {
  if (!cn_ok || cp >= CN_CP_N) return false;
  UINT br;
  uint16_t idx;
  if (f_lseek(fs_file, CN_CP_OFF + cp * 2) != FR_OK ||
      f_read(fs_file, &idx, 2, &br) != FR_OK || br != 2 || idx == 0 || idx > 512) return false;
  uint32_t base = big ? CN_GLYPH_BIG_OFF : CN_GLYPH_SMALL_OFF;
  uint16_t bytes = big ? CN_GLYPH_BIG_BYTES : CN_GLYPH_SMALL_BYTES;
  f_lseek(fs_file, base + (uint32_t)(idx - 1) * bytes);
  if (f_read(fs_file, cn_bits, bytes, &br) != FR_OK || br != bytes) return false;
  dt_glyph_t *g = (dt_glyph_t *)glyph_out;
  g->off = 0;
  g->w = big ? 20 : 12;
  g->h = big ? 20 : 12;
  g->xo = 0;
  g->yo = big ? 3 : 2;          // baselines for dt_font_big / dt_font_smallb
  g->adv = big ? 20 : 12;
  *bits_out = cn_bits;
  return true;
}

#else  // PC simulator or firmware without SD support

void dtl_cn_init(void) {}
void dtl_cn_close(void) {}
const char *dtl_cn_translate(const char *en) { (void)en; return NULL; }
bool dtl_cn_glyph(uint32_t cp, bool big, void *g, const uint8_t **b) {
  (void)cp; (void)big; (void)g; (void)b; return false;
}

#endif
