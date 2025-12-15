#include "vofa.h"

VofaData_obj VofaData = { 0,0,0,0x7F800000};

void DEBUG_VofaInitDMA(void)
{
	LL_DMA_ClearFlag_HT7(DMA2);
	LL_DMA_ClearFlag_TC7(DMA2);
	LL_DMA_ClearFlag_FE7(DMA2);

	LL_DMA_DisableStream(DMA2, LL_DMA_STREAM_7);

	LL_DMA_SetMemoryAddress(DMA2, LL_DMA_STREAM_7, (uint32_t)&VofaData.ch1);
	LL_DMA_SetPeriphAddress(DMA2, LL_DMA_STREAM_7, (uint32_t)&USART1->DR);
	LL_DMA_SetDataLength(DMA2,LL_DMA_STREAM_7,16);

	/* 开启 DMA */
	LL_DMA_EnableStream(DMA2, LL_DMA_STREAM_7);

	/* 使能 USART 使用 DMA 发送 */
	LL_USART_EnableDMAReq_TX(USART1);

}


void UART_DMA_Send(uint8_t *buf, uint16_t len)
{
	LL_DMA_ClearFlag_HT7(DMA2);
	LL_DMA_ClearFlag_TC7(DMA2);

#if 1 
	if((LL_USART_IsActiveFlag_TXE(USART1)!=RESET) && (LL_USART_IsActiveFlag_TC(USART1)!=RESET))
	{
		/* 配置 DMA 地址和长度 */
		LL_DMA_DisableStream(DMA2, LL_DMA_STREAM_7);

		LL_DMA_SetMemoryAddress(DMA2, LL_DMA_STREAM_7, (uint32_t)buf);
		LL_DMA_SetPeriphAddress(DMA2, LL_DMA_STREAM_7, (uint32_t)&USART1->DR);
		LL_DMA_SetDataLength(DMA2,LL_DMA_STREAM_7,len);

		/* 开启 DMA */
		LL_DMA_EnableStream(DMA2, LL_DMA_STREAM_7);

		/* 使能 USART 使用 DMA 发送 */
		LL_USART_EnableDMAReq_TX(USART1);
	}

	

	

	

#else





		LL_DMA_ClearFlag_TC7(DMA2);
		LL_DMA_ClearFlag_HT7(DMA2);
		LL_DMA_ClearFlag_FE7(DMA2);

    for(uint16_t i = 0; i < len; i++)
    {
        /* 等待 TXE = 1：发送数据寄存器空 */
        while(!LL_USART_IsActiveFlag_TXE(USART1));

        LL_USART_TransmitData8(USART1, buf[i]);
    }

    /* 等待 TC = 1：最后一字节完全发送完成 */
    while(!LL_USART_IsActiveFlag_TC(USART1));

	#endif

}


void DEBUG_VofaSendData(float ch1,float ch2,float ch3)
{
	VofaData.ch1 = ch1;
	VofaData.ch2 = ch2;
	VofaData.ch3 = ch3;
	UART_DMA_Send((uint8_t*)&VofaData, sizeof(VofaData));
	//HAL_UART_Transmit_DMA(&huart1, (uint8_t*)&VofaData, sizeof(VofaData));
}
