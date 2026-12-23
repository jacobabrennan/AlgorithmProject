

//== Seed Manager ==============================================================

/*-- Notes ---------------------------------------
Manages the state of the psuedo random number generator, allowing the world
generation system to generate consistent worlds.
*/

//-- Dependencies --------------------------------
#include <stdint.h>

//-- Public Interface ----------------------------
void randomSeed(uint32_t seed);
void randomSeedTime();
uint32_t randomNext();
