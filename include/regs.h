#define RCC_BASE 0x40021000
#define GPIOC_BASE 0x40011000
#define GPIOA_BASE 0x40010800
#define TIM2_BASE 0x40000000
#define TIM6_BASE 0x40001000
#define AFIO_BASE 0x40010000
#define EXTI_BASE 0x40010400
#define FLASH_BASE 0x40022000
#define USB_BASE 0x40005c00
#define SPI1_BASE 0x40013000
#define USART1_BASE 0x40013800

#define ISER *((volatile unsigned int*)(0xE000E100))
#define ISER1 *((volatile unsigned int*)(0xE000E104))

#define ISER_TIM2 (0x1 << 28)

#define FLASH_ACR *((volatile unsigned int*)(FLASH_BASE))

#define RCC_CR *((volatile unsigned int*)(RCC_BASE))
#define HSE_ON (0x1 << 16)
#define HSE_RDY (0x1 << 17)
#define PLL_ON (0x1 << 24)
#define PLL_RDY (0x1 << 25)
#define RCC_CFGR *((volatile unsigned int*)(RCC_BASE+0x4))
#define PLL_MUL_9 (0x7 << 18)
#define PLL_MUL_Msk (0xF << 18)
#define PLL_XTPRE (0x1 << 17)
#define PLL_SRC_HSE (0x1 << 16)
#define PLL_HPRE_Msk (0xF << 4)
#define PLL_PPRE1_Msk (0x7 << 8)
#define PLL_PPRE1_Div2 (0x4 << 8)
#define PLL_PPRE2_Msk (0x7 << 11)
#define PLL_USBPRE (0x1 << 22)
#define PLL_SW_Msk (0x3)
#define PLL_SW_PLL (0x2)
#define RCC_APB2ENR *((volatile unsigned int*)(RCC_BASE+0x18))
#define AFIO_EN (0x1)
#define IOPA_EN (0x1 << 2)
#define IOPC_EN (0x1 << 4)
#define SPI1_EN (0x1 << 12)
#define USART1_EN (0x1 << 14)
#define RCC_APB1ENR *((volatile unsigned int*)(RCC_BASE+0x1C))
#define USB_EN (0x1 << 23)
#define TIM2_EN (0x1)
#define TIM6_EN (0x10)

#define GPIOA_CRL *((volatile unsigned int*)(GPIOA_BASE))
#define A0_Alt (0xA)
#define A1_Out (0x3 << 4)
#define A2_Out (0x3 << 8)
#define A4_Out (0x3 << 16)
#define A5_AltOut (0xB << 20)
#define A7_AltOut (0xB << 28)
#define GPIOA_CRH *((volatile unsigned int*)(GPIOA_BASE+0x4))
#define A9_AltOut (0xB << 4)
#define A10_AltIn (0x4 << 8)
#define GPIOA_ODR *((volatile unsigned int*)(GPIOA_BASE+0x0C))
#define A1_Val (0x1 << 1)
#define A2_Val (0x1 << 2)
#define A4_Val (0x1 << 4)

#define GPIOC_CRH *((volatile unsigned int*)(GPIOC_BASE+0x04))
#define C15_Out (0x2 << 28)
#define C13_Out (0x2 << 20)
#define C14_Out (0x2 << 24)
#define C14_In	(0x8 << 88)
#define C13_Msk	(0xF << 20)
#define C14_Msk	(0xF << 24)
#define GPIOC_IDR *((volatile unsigned int*)(GPIOC_BASE+0x08))
#define GPIOC_ODR *((volatile unsigned int*)(GPIOC_BASE+0x0C))
#define C15_Val (0x1 << 15)
#define C13_Val (0x1 << 13)
#define C14_Val (0x1 << 14)

#define AFIO_EXTICR4 *((volatile unsigned int*)(AFIO_BASE+0x14))
#define X14_EXTI (0xF << 8)
#define C14_EXTI (0x2 << 8)

#define EXTI_IMR *((volatile unsigned int*)(EXTI_BASE))
#define EXTI_EMR *((volatile unsigned int*)(EXTI_BASE+0x04))
#define EXTI_RTSR *((volatile unsigned int*)(EXTI_BASE+0x08))
#define EXTI_FTSR *((volatile unsigned int*)(EXTI_BASE+0x0C))
#define EXTI_PR *((volatile unsigned int*)(EXTI_BASE+0x014))

#define TIM2_CR1 *((volatile unsigned int*)(TIM2_BASE))
#define CEN 0x1
#define TIM2_DIER *((volatile unsigned int*)(TIM2_BASE+0xC))
#define UIE 0x1
#define TIM2_SR *((volatile unsigned int*)(TIM2_BASE+0x10))
#define UIF 0x1
#define TIM2_EGR *((volatile unsigned int*)(TIM2_BASE+0x14))
#define UG 0x1
#define TIM2_CCMR1 *((volatile unsigned int*)(TIM2_BASE+0x18))
#define PWM_MODE1 (0x6 << 4)
#define OC1PE (0b1 << 3)
#define TIM2_CCER *((volatile unsigned int*)(TIM2_BASE+0x20))
#define CC1E 0x1
#define TIM2_PSC *((volatile unsigned int*)(TIM2_BASE+0x28))
#define TIM2_ARR *((volatile unsigned int*)(TIM2_BASE+0x2C))
#define TIM2_CCR1 *((volatile unsigned int*)(TIM2_BASE+0x34))

#define TIM6_CR1 *((volatile unsigned int*)(TIM6_BASE))
#define TIM6_DIER *((volatile unsigned int*)(TIM6_BASE+0xC))
#define TIM6_SR *((volatile unsigned int*)(TIM6_BASE+0x10))
#define TIM6_EGR *((volatile unsigned int*)(TIM6_BASE+0x14))
#define TIM6_PSC *((volatile unsigned int*)(TIM6_BASE+0x28))
#define TIM6_ARR *((volatile unsigned int*)(TIM6_BASE+0x2C))

#define USB_CNTR *((volatile uint16_t*)(USB_BASE+0x40))
#define USB_FRES (0x1)
#define USB_PDWN (0x1 << 1)
#define USB_RESETM (0x1 << 10)
#define USB_ISTR *((volatile uint16_t*)(USB_BASE+0x44))
#define USB_ISTR_RESET (0x1 << 10)
#define USB_DADDR *((volatile uint16_t*)(USB_BASE+0x4c))
#define USB_EF (0x1 << 7)

#define SPI1_CR1 *((volatile uint16_t*)(SPI1_BASE+0x0))
#define SPI_MSTR (0x1 << 2)
#define SPI_SSI (0x1 << 8)
#define SPI_SSM (0x1 << 9)
#define SPI_SPE (0x1 << 6)
#define SPI1_SR *((volatile uint16_t*)(SPI1_BASE+0x8))
#define SPI_TXE (0x1 << 1)
#define SPI_BSY (0x1 << 7)
#define SPI1_DR *((volatile uint16_t*)(SPI1_BASE+0xC))

#define USART1_SR *((volatile uint16_t*)(USART1_BASE))
#define RXNE (0x1 << 5)
#define TXE (0x1 << 7)
#define USART1_DR *((volatile uint16_t*)(USART1_BASE + 0x4))
#define USART1_BRR *((volatile uint16_t*)(USART1_BASE + 0x8))
#define USART1_CR1 *((volatile uint16_t*)(USART1_BASE + 0xC))
#define RE (0x1 << 2)
#define TE (0x1 << 3)
#define UE (0x1 << 13)
