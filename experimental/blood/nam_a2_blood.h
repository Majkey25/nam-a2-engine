#ifndef NAM_A2_BLOOD_H
#define NAM_A2_BLOOD_H

#include "../../engines/simd/a2full/nam_a2full.h"
#include "../../engines/simd/a2lite/nam_a2lite.h"
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The Blood exports borrow the existing capture and state. Reuse the
 * C engine's setup, reset, weight conversion and steady-state prewarm.
 * Only the streaming runner changes. */
#define A2_BLOOD_MODEL nam_a2full
#define A2_BLOOD_EXPORT blood_a2_full
#define A2_BLOOD_WEIGHTS 12146
#include "adapter.h"

#define A2_BLOOD_MODEL nam_a2lite
#define A2_BLOOD_EXPORT blood_a2_lite
#define A2_BLOOD_WEIGHTS 1871
#include "adapter.h"

#ifdef __cplusplus
}
#endif

#endif
