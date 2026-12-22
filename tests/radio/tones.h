#include <stdint.h>
// Simulate one real tone and a nearby value the SDK rounds to it.
static uint16_t TONE_FromCtcss(uint32_t tenths) {
    return tenths == 1000 || tenths == 1001 ? 1000 : 0;
}
