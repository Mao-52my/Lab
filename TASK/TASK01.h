#ifndef TASK01_H
#define TASK01_H


#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "CRCs.h"

extern volatile uint8_t mode_count;
extern volatile uint16_t raw_inter;
extern volatile float angle;
extern volatile uint8_t key_last;
extern volatile uint8_t key_now;
extern volatile uint8_t key_last_state;
extern volatile uint8_t key_time_count;
extern volatile uint16_t ccr;
extern volatile uint16_t angle_uart;


void Collect(void *argument);
void Control(void *argument);
void Usart(void *argument);
void LED(void *argument);

#endif

