#include"hps_can.h"
#include"main.h"

extern CAN_HandleTypeDef hcan;

HAL_StatusTypeDef len ;

CAN_TxHeaderTypeDef tx_header;

void CAN_send_DAM(uint32_t MOTOR_ID,CAN_TxHeaderTypeDef *TX,uint8_t *tx_buf)
{
    uint32_t can_mailbox;
    TX->StdId=MOTOR_ID;
    TX->IDE=CAN_ID_STD ;
    TX->RTR=CAN_RTR_DATA ;
    TX->DLC=8;
    if(HAL_CAN_GetTxMailboxesFreeLevel (&hcan ) != 0)
    {
    len = HAL_CAN_AddTxMessage (&hcan ,TX,tx_buf ,&can_mailbox );
    }
}
