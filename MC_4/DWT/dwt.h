#ifndef __DWT_H__
#define __DWT_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"


void DWT_Init(void);

static inline void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000);

    while ((DWT->CYCCNT - start) < ticks);
}

static inline void delay_ms(uint32_t ms)
{
    delay_us(ms * 1000);
}

#ifdef __cplusplus
}
#endif

#endif /* __DWT_H__ */


