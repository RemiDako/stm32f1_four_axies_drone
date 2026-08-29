#ifndef USER_UART_H
#define USER_UART_H

#include "usart.h"

void USARTSend(UART_HandleTypeDef *usart_handle, uint8_t *data, uint16_t size);
void USARTServiceInit(UART_HandleTypeDef *usart_handle, uint8_t *recv_buff, uint16_t recv_buff_size);
uint8_t USARTIsReady(UART_HandleTypeDef *usart_handle);




#endif