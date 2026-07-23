#pragma once

#ifdef __cplusplus
#include "tracking.h"

extern tracking track;
constexpr float middle = 3.5f;
extern volatile float pos;
extern volatile float err;

extern "C" {
#endif

void tracking_task_create(void);

#ifdef __cplusplus
}
#endif
