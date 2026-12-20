#include "utils/delay.h"
#include "pico.h"

// Fixed counts for the Release presets.
#if defined(RASPBERRYPI_PICO_W)
#define ITERATIONS_PER_MS 5944  // Supplied Pico W count at 125 MHz
#elif defined(RASPBERRYPI_PICO2_W)
#define ITERATIONS_PER_MS 9999  // Pico 2 W at 150 MHz
#else
#error "No busyDelay count for this board"
#endif

#define VECTORSIZE 16
unsigned int v[VECTORSIZE] = {1};
// function that keeps the task busy for `time_in_ms`
void busyDelay(int time_in_ms) {
    for (int i = 0; i < time_in_ms; i++) {
        int j = 0;
        int k = 0;
        while (j < ITERATIONS_PER_MS) {
            k = v[j % VECTORSIZE] * v[(k + j) % VECTORSIZE];
            v[j % VECTORSIZE] = k;
            j++;
        }
    }
}
