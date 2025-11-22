#include "uart_drv.h"


static const UART_HandleTypeDef tamplate = {
  .Instance = NULL,
  .Init.BaudRate = 115200,
  .Init.WordLength = UART_WORDLENGTH_8B,
  .Init.StopBits = UART_STOPBITS_1,
  .Init.Parity = UART_PARITY_NONE,
  .Init.Mode = UART_MODE_TX_RX,
  .Init.HwFlowCtl = UART_HWCONTROL_NONE,
  .Init.OverSampling = UART_OVERSAMPLING_16,
  .Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE,
  .Init.ClockPrescaler = UART_PRESCALER_DIV1,
  .AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT
};

struct {
    UART_HandleTypeDef huart[9];
    void *uart_bases[9];
    IRQn_Type uart_irq[9];
    struct 
    {
        uint8_t rx [9] ,idle[9];
    } _int;
    
    struct 
    {
        void (*rx[9]) (uint8_t rx_data ,void *dev);
        void (*idle[9]) (void *dev);
    } _callback;
    
    void *owners[9];
} static static_uart_data = {
    .huart = {0} ,
    .uart_bases = {NULL, USART1, USART2, USART3, UART4, UART5, USART6, UART7, UART8} ,
    .uart_irq = {(IRQn_Type)NULL, USART1_IRQn, USART2_IRQn, USART3_IRQn, UART4_IRQn, UART5_IRQn, USART6_IRQn, UART7_IRQn, UART8_IRQn} ,
    ._int.rx = {0} ,
    ._int.idle = {0} ,
    ._callback.rx = {0} ,
    ._callback.idle = {0} ,
    .owners = {0}
};

/**
 * @brief  Uart 初始化
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Init(uart_drv_t *uart)
{
    if ( !uart)return UART_HAL_ARG_ERROR;
    if ( uart->init.ndrv < 1 ||  uart->init.ndrv > 8) return UART_HAL_ARG_ERROR;

    // 参数配置
    static_uart_data.huart[uart->init.ndrv] = tamplate;
    if (uart->init.ndrv >= 1 && uart->init.ndrv <= 8) {
        static_uart_data.huart[uart->init.ndrv].Instance = static_uart_data.uart_bases[uart->init.ndrv];
    }
    static_uart_data.huart[uart->init.ndrv].Init.BaudRate = uart->init.baud_rate;
    static_uart_data.huart[uart->init.ndrv].Init.StopBits = uart->init.stop_bit;
    static_uart_data.huart[uart->init.ndrv].Init.Parity = uart->init.parity;
    if (HAL_UART_Init(&static_uart_data.huart[uart->init.ndrv]) != HAL_OK) return -1;

    // 接收中断处理
    if ( uart->init.rx_int ) {
        __HAL_UART_ENABLE_IT(&static_uart_data.huart[uart->init.ndrv] ,UART_IT_RXNE);
        HAL_NVIC_EnableIRQ(static_uart_data.uart_irq[uart->init.ndrv]);
        HAL_NVIC_SetPriority(static_uart_data.uart_irq[uart->init.ndrv] ,uart->init.priority.rx[0] ,uart->init.priority.rx[1]);
        static_uart_data._int.rx[uart->init.ndrv] = 1;
        static_uart_data._callback.rx[uart->init.ndrv] = uart->init.callback.rx;
    }else {
        __HAL_UART_DISABLE_IT(&static_uart_data.huart[uart->init.ndrv] ,UART_IT_RXNE);
        static_uart_data._int.rx[uart->init.ndrv] = 0;
    }

    // 空闲中断处理
    if ( uart->init.idle_int ) {
        __HAL_UART_ENABLE_IT(&static_uart_data.huart[uart->init.ndrv] ,UART_IT_IDLE);
        HAL_NVIC_EnableIRQ(static_uart_data.uart_irq[uart->init.ndrv]);
        HAL_NVIC_SetPriority(static_uart_data.uart_irq[uart->init.ndrv] ,uart->init.priority.idle[0] ,uart->init.priority.idle[1]);
        static_uart_data._int.idle[uart->init.ndrv] = 1;
        static_uart_data._callback.idle[uart->init.ndrv] = uart->init.callback.idle;
    }else {
        __HAL_UART_DISABLE_IT(&static_uart_data.huart[uart->init.ndrv] ,UART_IT_IDLE);
        static_uart_data._int.idle[uart->init.ndrv] = 0;
    }

    // 自己
    static_uart_data.owners[uart->init.ndrv] = (void *)uart;

    // 配置寄存器地址
    uart->reg.rdr = (reg_t *)&((USART_TypeDef *)static_uart_data.uart_bases[uart->init.ndrv])->RDR;
    uart->reg.tdr = (reg_t *)&((USART_TypeDef *)static_uart_data.uart_bases[uart->init.ndrv])->TDR;
    return UART_HAL_NORMAL;
}

/**
 * @brief  Uart 发送一个字节
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Send_Byte(uart_drv_t *uart ,__user uint8_t data)
{
    if ( !uart || !data)return UART_HAL_ARG_ERROR;
    if ( uart->init.ndrv < 1 ||  uart->init.ndrv > 8) return UART_HAL_ARG_ERROR;
    
    if ( HAL_UART_Transmit(&static_uart_data.huart[uart->init.ndrv] ,&data ,1 ,HAL_MAX_DELAY) != HAL_OK){
        return UART_HAL_HAL_ERROR;
    }
    while ( true != __HAL_UART_GET_FLAG(&static_uart_data.huart[uart->init.ndrv] ,UART_FLAG_TC) );
    return UART_HAL_NORMAL;
}

/**
 * @brief  Uart 发送字节流
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Send_Stream(uart_drv_t *uart ,__user uint8_t *data ,uint32_t len)
{
    
    if ( !uart || !data) {
        printf( " uart or data arg error \r\n " );
        return UART_HAL_ARG_ERROR;
    }
    if ( uart->init.ndrv < 1 ||  uart->init.ndrv > 8) {
        printf( " ndrv arg error \r\n " );
        return UART_HAL_ARG_ERROR;
    }
    
    if ( HAL_UART_Transmit(&static_uart_data.huart[uart->init.ndrv] ,data ,len ,HAL_MAX_DELAY) != HAL_OK){
        return UART_HAL_HAL_ERROR;
    }
    while ( true != __HAL_UART_GET_FLAG(&static_uart_data.huart[uart->init.ndrv] ,UART_FLAG_TC) );  
    return UART_HAL_NORMAL;
}

/**
 * @brief  Uart 更改波特率
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Fix_Baud_Rate(uart_drv_t *uart ,uint32_t baud)
{
    if (!uart) return UART_HAL_ARG_ERROR;
    static_uart_data.huart[uart->init.ndrv].Init.BaudRate = baud;
    if (HAL_UART_Init(&static_uart_data.huart[uart->init.ndrv]) )
    {
        return UART_HAL_HAL_ERROR;
    }
    return UART_HAL_NORMAL;
}

/**
 * @brief  Uart 更改校验位
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Fix_Parity(uart_drv_t *uart ,uint32_t parity)
{
    if (!uart) return UART_HAL_ARG_ERROR;
    if ( parity != UART_HAL_PARITY_NO && parity != UART_HAL_PARITY_ODD && parity != UART_HAL_PARITY_EVE ){
        return UART_HAL_ARG_ERROR;
    }
    static_uart_data.huart[uart->init.ndrv].Init.Parity = parity;
    if (HAL_UART_Init(&static_uart_data.huart[uart->init.ndrv]) )
    {
        return UART_HAL_HAL_ERROR;
    }
    return UART_HAL_NORMAL;
}

/**
 * @brief  Uart 更改停止位
 * @param uart handle
 * @retval status.
 */
int Uart_Drv_Fix_Stop_Bit(uart_drv_t *uart ,uint32_t stop_bit)
{
    if ( stop_bit != UART_HAL_STOP_BIT_1 && stop_bit != UART_HAL_STOP_BIT_1_5 && stop_bit != UART_HAL_STOP_BIT_2 ){
        return UART_HAL_ARG_ERROR;
    }
    static_uart_data.huart[uart->init.ndrv].Init.Parity = stop_bit;
    if (HAL_UART_Init(&static_uart_data.huart[uart->init.ndrv]) )
    {
        return UART_HAL_HAL_ERROR;
    }
    return UART_HAL_NORMAL;
}

/**
 * @brief  Uart 中断处理生成器
 * @param uart handle
 * @retval status.
 */
#define __LINK(a,b) a##b
#define USART_IRQ_GENERATE(x)  do { \
                                if ( __LINK(USART,x)->ISR & UART_FLAG_RXNE ) { \
                                    __LINK(USART,x)->ICR = UART_FLAG_RXNE; \
                                    if (static_uart_data._int.rx[x] && static_uart_data._callback.rx[x]) { \
                                        static_uart_data._callback.rx[x]((uint8_t)__LINK(USART,x)->RDR ,static_uart_data.owners[x]) ; \
                                    } \
                                } \
                                if ( __LINK(USART,x)->ISR & UART_FLAG_IDLE ) { \
                                    __LINK(USART,x)->ICR = UART_CLEAR_IDLEF; \
                                    if (static_uart_data._int.idle[x] && static_uart_data._callback.idle[x]) { \
                                        static_uart_data._callback.idle[x](NULL) ; \
                                    } \
                                } \
                                __LINK(USART,x)->ICR =  UART_CLEAR_OREF; \
                            } while (0)

#define UART_IRQ_GENERATE(x)  do { \
                                if ( __LINK(UART,x)->ISR & UART_FLAG_RXNE ) { \
                                    __LINK(UART,x)->ICR = UART_FLAG_RXNE; \
                                    if (static_uart_data._int.rx[x] && static_uart_data._callback.rx[x]) { \
                                        static_uart_data._callback.rx[x]((uint8_t)__LINK(UART,x)->RDR ,static_uart_data.owners[x]) ; \
                                    } \
                                } \
                                if ( __LINK(UART,x)->ISR & UART_FLAG_IDLE ) { \
                                    __LINK(UART,x)->ICR = UART_CLEAR_IDLEF; \
                                    if (static_uart_data._int.idle[x] && static_uart_data._callback.idle[x]) { \
                                        static_uart_data._callback.idle[x](NULL) ; \
                                    } \
                                } \
                                __LINK(UART,x)->ICR =  UART_CLEAR_OREF; \
                            } while (0)
                            

void USART1_IRQHandler(void)
{
    USART_IRQ_GENERATE(1);
}

void USART2_IRQHandler(void)
{
    USART_IRQ_GENERATE(2);
}

void USART3_IRQHandler(void)
{
    USART_IRQ_GENERATE(3);
}

void UART4_IRQHandler(void)
{
    UART_IRQ_GENERATE(4);
}

void UART5_IRQHandler(void)
{
    UART_IRQ_GENERATE(5);
}

void USART6_IRQHandler(void)
{
    USART_IRQ_GENERATE(6);
}

void UART7_IRQHandler(void)
{
    UART_IRQ_GENERATE(7);
}

void UART8_IRQHandler(void)
{
    UART_IRQ_GENERATE(8);
}
