#ifndef HARDWARE_TEST_H
#define HARDWARE_TEST_H
#include <stdint.h>
void hardware_test_init(void);
void hardware_test_update(uint8_t short_press);
void hardware_test_exit(void);
#endif
