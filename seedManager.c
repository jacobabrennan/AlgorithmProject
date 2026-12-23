

//== Seed Manager: Linear Congruential Generator ===============================

//-- Dependencies --------------------------------
#include <stdint.h>
#include <time.h>

//-- Constants -----------------------------------
#define LCG_MULTIPLIER 1664525u
#define LCG_INCREMENT  1013904223u
// See https://lee-mac.com/random.html

//-- Data ----------------------------------------
static uint32_t seedState;

//-- Public Interface ----------------------------
void randomSeed(uint32_t seed) {
    seedState = seed;
}
void randomSeedTime() {
    randomSeed((uint32_t) time(NULL));
}
uint32_t randomNext() {
    seedState = seedState * LCG_MULTIPLIER + LCG_INCREMENT;
        // Modulus by 2^32 provided by uint32_t variable type
    return seedState;
}
