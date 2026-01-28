#ifndef RPM_H
#define RPM_H

#include <stdint.h>

void rpm_init();
float rpm_get_value();
uint32_t rpm_get_pulses();

#endif
