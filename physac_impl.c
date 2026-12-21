#include "raylib.h"
#include "raymath.h"

#ifdef PHYSAC_STATIC
#undef PHYSAC_STATIC
#endif

#define PHYSAC_IMPLEMENTATION
#include "physac.h"