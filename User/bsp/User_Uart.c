#include "User_Uart.h"

/**
 * @brief 启动串口服务,会在每个实例注册之后自动启用接收,当前实现为DMA接收,后续可能添加IT和BLOCKING接收
 *
 * @todo 串口服务会在每个实例注册之后自动启用接收,当前实现为DMA接收,后续可能添加IT和BLOCKING接收
 *       可能还要将此函数修改为extern,使得module可以控制串口的启停
 *
 * @param _instance instance owned by module,模块拥有的串口实例
 */
void USARTServiceInit(UART_HandleTypeDef *usart_handle, uint8_t *recv_buff, uint16_t recv_buff_size)
{
    HAL_UARTEx_ReceiveToIdle_DMA(usart_handle, recv_buff, recv_buff_size);
    // 关闭dma half transfer中断防止两次进入HAL_UARTEx_RxEventCallback()
    // 这是HAL库的一个设计失误,发生DMA传输完成/半完成以及串口IDLE中断都会触发HAL_UARTEx_RxEventCallback()
    // 我们只希望处理第一种和第三种情况,因此直接关闭DMA半传输中断
    __HAL_DMA_DISABLE_IT(usart_handle->hdmarx, DMA_IT_HT);
}

/* 串口发送时,gstate会被设为BUSY_TX */
/* 增加判断DMA是否接收完毕 */
uint8_t USARTIsReady(UART_HandleTypeDef *usart_handle)
{
    if (usart_handle->gState == HAL_UART_STATE_BUSY_TX)
        return 0;  // 串口发送未完成
    else if (usart_handle->hdmarx->State == HAL_DMA_STATE_BUSY)
        return 0;  // DMA接收未完成
    else
        return 1;
}

void USARTSend(UART_HandleTypeDef *usart_handle, uint8_t *data, uint16_t size)
{
    if (USARTIsReady(usart_handle))
        HAL_UART_Transmit_DMA(usart_handle, data, size);
}



/**
 * @brief 每次dma/idle中断发生时，都会调用此函数.对于每个uart实例会调用对应的回调进行进一步的处理
 * @param huart 发生中断的串口
 * @param Size 此次接收到的总数居量,暂时没用
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if(huart->Instance == USART1)
    {

    }
}

// void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
// {
//     if(huart->Instance == UART4)
//     {
//         IMUResolveData(7);
//     }
// }