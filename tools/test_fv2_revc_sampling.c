// Host test of the NanoVNA-F V2 receiver sampling (NANOVNA_F_V2/rf.c), built for Rev.C by tools/host_tests.sh.
// The 150 kHz IF is sampled by ADC1; a reading correlates the samples with one cycle of cos and sin.
// Rev.C runs at 72 MHz (so USB can have 48 MHz): ADC 12 MHz, 20 clocks a sample = 600 kHz = 4 samples a cycle.
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#define RF_CONSTANTS_ONLY
#include "../NANOVNA_F_V2/rf.c"

// the sampler, as rf.c's adc_acc sees it: everything already in the buffer
static uint32_t adc_avail(void) { return NBUF; }

static int fails;
static void expect(const char *what, int ok) { printf("  %s %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }

static void test_cycle_is_quarter(void) {
  expect("4 samples a 150 kHz cycle", CYCLE == 4);
  expect("the buffer holds whole cycles", NBUF % CYCLE == 0);
  expect("ADC rate / CYCLE is the 150 kHz IF", RF_ADC_HZ / CYCLE == 150000u);
  expect("ADC rate is 12 MHz / 20 clocks", RF_ADC_HZ == 12000000u / 20u);
}

static void test_tables_orthogonal(void) {
  double cc = 0, ss = 0, cs = 0;
  for (unsigned i = 0; i < CYCLE; i++) { cc += (double)tab_cos[i] * tab_cos[i]; ss += (double)tab_sin[i] * tab_sin[i]; cs += (double)tab_cos[i] * tab_sin[i]; }
  expect("cos and sin carry the same weight", fabs(cc - ss) <= 0.01 * cc);
  expect("cos and sin are orthogonal", cs == 0);
}

static double demod_deg(double phase_deg) {
  double w = 2 * M_PI / CYCLE, p = phase_deg * M_PI / 180;
  for (unsigned i = 0; i < NBUF; i++) adc_buf[i] = (uint16_t)lround(2048 + 1000 * cos(w * i + p));
  rd = 0; adc_dead = 0;
  cf_t z; int lo, hi;
  adc_acc(360, &z, &lo, &hi);
  return atan2(z.im, z.re) * 180 / M_PI;
}

static void test_demod_phase(void) {
  double a0 = demod_deg(0), a90 = demod_deg(90), a180 = demod_deg(180);
  double d90 = fmod(a90 - a0 + 540, 360) - 180, d180 = fmod(a180 - a0 + 540, 360) - 180;
  expect("a 90 degree shift reads 90 degrees apart", fabs(fabs(d90) - 90) < 1);
  expect("a 180 degree shift reads 180 degrees apart", fabs(fabs(d180) - 180) < 1);
  expect("a tone at 0 degrees reads 0 degrees (the DC offset does not leak in)", fabs(a0) < 1);
}

static void test_time_per_reading(void) {
  expect("a sweep reading takes 0.6 ms", (uint64_t)RF_NSAMP_SWEEP * 1000000u / RF_ADC_HZ == 600);
  expect("a calibration reading takes 2 ms", (uint64_t)RF_NSAMP_CAL * 1000000u / RF_ADC_HZ == 2000);
  expect("readings are whole cycles", RF_NSAMP_SWEEP % CYCLE == 0 && RF_NSAMP_CAL % CYCLE == 0);
}

int main(void) {
  test_cycle_is_quarter();
  test_tables_orthogonal();
  test_demod_phase();
  test_time_per_reading();
  printf(fails ? "%d FAILED\n" : "ALL PASSED\n", fails);
  return fails != 0;
}
