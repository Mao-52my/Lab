#ifndef __HPS_CAN_H
#define __HPS_CAN_H

#include"main.h"

extern CAN_TxHeaderTypeDef tx_header;

void CAN_send_DAM(uint32_t MOTOR_ID,CAN_TxHeaderTypeDef *TX,uint8_t *tx_buf);

#endif
