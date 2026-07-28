/*
 * Minimal deterministic benchmark harness for ds_prime_num().
 * Calls ds_prime_num() repeatedly across a fixed, representative range of
 * capacities (mirroring realistic hash table growth sizes) and times only
 * the calls themselves with a monotonic clock. Prints exactly one line:
 *   PERF_TIME_SEC=<float seconds>
 */
#include <stdio.h>
#include <stdint.h>
#include <time.h>

#include "include/ds/util.h"

int main(void) {
  const int32_t N = 200000;
  const int REPEAT = 5;
  volatile int64_t checksum = 0;

  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);

  for (int r = 0; r < REPEAT; ++r) {
    for (int32_t n = 1; n < N; ++n) {
      checksum += ds_prime_num(n);
    }
  }

  clock_gettime(CLOCK_MONOTONIC, &end);

  double elapsed = (end.tv_sec - start.tv_sec) +
                   (end.tv_nsec - start.tv_nsec) / 1e9;

  fprintf(stderr, "checksum=%lld\n", (long long)checksum);
  printf("PERF_TIME_SEC=%.6f\n", elapsed);
  return 0;
}
