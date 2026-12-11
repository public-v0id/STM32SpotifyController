#include <stdint.h>

#include "regs.h"

extern unsigned int _sidata;
extern unsigned int _sdata;
extern unsigned int _edata;

extern unsigned int _sbss;
extern unsigned int _ebss;

volatile uint32_t time = 0;

#define WIDTH 128
#define HEIGHT 160

uint8_t screenbuf[100][100];

const uint8_t chiikawa[20][63] = {
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, 0, 0, 0, 4, 4, 3, 3, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, 0, 0, 0, 4, 4, 3, 3, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, 0, 0, 0, 4, 4, 3, 3, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, 0, 0, 0, 4, 4, 3, 3, 0, 0, 0, 0},
{0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, 0, 0, 0, 4, 4, 3, 3, 0, 0, 0, 0},
{0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, 0, 0, 0, 4, 4, 3, 3, 0, 0, 0, 0},
{0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0},
{0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0},
{0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0},
{0, 0, 1, 1, 1, 0, 0, 2, 2, 2, 2, 2, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 2, 2, 2, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 0, 0, 4, 4, 4, 4, 4, 0, 0, 4, 4, 4, 4, 0},
{0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 2, 2, 0, 0, 0, 0, 0, 0, 4, 4, 4, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 4, 4, 4, 0},
{0, 2, 2, 2, 2, 2, 0, 0, 2, 2, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 0, 2, 2, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 4, 4, 4, 0, 4, 0, 0, 4, 4, 4, 0, 0, 4, 0, 4, 4, 4, 0},
{0, 2, 2, 2, 2, 2, 0, 0, 2, 2, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 0, 2, 2, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 0, 0, 4, 4, 4, 0, 0, 4, 4, 4, 4, 4, 0},
{0, 2, 2, 3, 3, 2, 2, 2, 2, 0, 2, 2, 2, 2, 3, 3, 2, 2, 0, 0, 0, 0, 0, 2, 2, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 2, 2, 0, 0, 0, 0, 0, 4, 4, 3, 3, 4, 4, 4, 4, 0, 4, 4, 4, 4, 3, 3, 4, 4, 0},
{0, 2, 2, 2, 2, 2, 0, 2, 2, 0, 2, 2, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 2, 2, 0, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 0, 4, 4, 0, 4, 4, 0, 4, 4, 4, 4, 4, 0},
{0, 0, 2, 2, 2, 2, 2, 0, 0, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 0, 2, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 0, 0, 4, 0, 0, 4, 4, 4, 4, 4, 0, 0},
{0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0},
{0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 0, 0, 4, 4, 4, 4, 4, 4, 0, 0, 0},
{0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0, 0}
};

const uint16_t color[5] = {0x0000, 0xF720, 0xFFFF, 0xF50F, 0x34D9};

void TIM2_init_1ms() {
	RCC_APB1ENR |= TIM2_EN;
	TIM2_CR1 = 0;
	TIM2_PSC = 799;
	TIM2_ARR = 9;
	TIM2_EGR = UG;
	TIM2_SR = ~(UIF);
	TIM2_DIER |= UIE;
	ISER |= ISER_TIM2;
	TIM2_CR1 |= CEN;
}

void SPI1_init() {
	SPI1_CR1 = 0;
	SPI1_CR1 |= SPI_MSTR;
	SPI1_CR1 |= SPI_SSM | SPI_SSI;
	SPI1_CR1 &= ~(0x7 << 3); // div 2
	SPI1_CR1 |= SPI_SPE;
}

void SPI1_send(uint8_t data) {
	while (!(SPI1_SR & SPI_TXE));
	SPI1_DR = data;
	while (!(SPI1_SR & SPI_TXE));
	while (SPI1_SR & SPI_BSY);
}

void dspl_cs_clr() {
	GPIOA_ODR &= ~(A4_Val);
}

void dspl_cs_set() {
	GPIOA_ODR |= A4_Val;
}

void dspl_dc_clr() {
	GPIOA_ODR &= ~(A2_Val);
}

void dspl_dc_set() {
	GPIOA_ODR |= A2_Val;
}

void dspl_rst_clr() {
	GPIOA_ODR &= ~(A1_Val);
}

void dspl_rst_set() {
	GPIOA_ODR |= A1_Val;
}

void dspl_cmd(uint8_t cmd) {
//	dspl_cs_clr();
	dspl_dc_clr();
	SPI1_send(cmd);
//	dspl_cs_set();
}

void dspl_data(uint8_t data) {
//	dspl_cs_clr();
	dspl_dc_set();
	SPI1_send(data);
//	dspl_cs_
}

void dspl_setaddrwindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
	dspl_cmd(0x2A);
	dspl_data(0x00);
	dspl_data(x0);
	dspl_data(0x00);
	dspl_data(x1);

	dspl_cmd(0x2B);
	dspl_data(0x00);
	dspl_data(y0);
	dspl_data(0x00);
	dspl_data(y1);

	dspl_cmd(0x2C);
}

void dspl_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
	uint8_t hi = color >> 8;
	uint8_t lo = color;

	if ((x >= WIDTH) || (y >= HEIGHT)) return;
	if ((x + w - 1) >= WIDTH) w = WIDTH - x;
	if ((y + h - 1) >= HEIGHT) h = HEIGHT - y;

	dspl_setaddrwindow(x, y, x+w-1, y+h-1);

	for (y = h; y > 0; y--) {
		for (x = w; x > 0; x--) {
			dspl_data(hi);
			dspl_data(lo);
		}
	}
}

void dspl_chiikawa(uint16_t x, uint16_t y) {
	if ((x >= WIDTH) || (y >= HEIGHT)) return;

	dspl_setaddrwindow(x, y, x+39, y+125);

	for (y = 126; y > 0; y--) {
		for (x = 40; x > 0; x--) {
			uint8_t hi = color[chiikawa[(x+1)/2-1][(y+1)/2-1]] >> 4;
			uint8_t lo = color[chiikawa[(x+1)/2-1][(y+1)/2-1]];
			dspl_data(hi);
			dspl_data(lo);
		}
	}
}

void delay(uint32_t ms) {
	uint32_t start_time = time;
	while (time-start_time < ms);
}

void main(void) {
	RCC_APB2ENR |= IOPC_EN;
	GPIOC_CRH |= C13_Out;
	GPIOC_ODR |= C13_Val;
	RCC_APB2ENR |= IOPA_EN;
	GPIOA_CRL = 0;
	GPIOA_CRL |= A5_AltOut | A7_AltOut | A1_Out | A2_Out | A4_Out;
	RCC_APB2ENR |= SPI1_EN;
	dspl_rst_set();
	SPI1_init();
	TIM2_init_1ms();
	dspl_rst_set();
	delay(10);
	dspl_rst_clr();
	delay(10);
	dspl_rst_set();
	delay(10);
	dspl_cs_clr();
	dspl_cmd(0x11);
	delay(10);
	dspl_cmd(0x3A);
	dspl_data(0x05);
	dspl_cmd(0x36);
	dspl_data(0x14);
	dspl_cmd(0x29);
	dspl_rect(0, 0, 120, 160, color[0]);
	dspl_chiikawa(40, 15);
	while (1) {
		delay(1000);
		GPIOC_ODR ^= C13_Val;
	}
}

void TIM2_Interrupt() {
	if (TIM2_SR & UIF) {
		++time;
		TIM2_SR &= ~(UIF);
	}
}

__attribute__((section(".isr_vector")))
 const unsigned int vector_table[] = {
 0x20005000,
 (unsigned int)main,
 0, //0x8
 0, //0xC
 0, //0x10
 0, //0x14
 0, //0x18
 0, //0x1C
 0, //0x20
 0, //0x24
 0, //0x28
 0, //0x2C
 0, //0x30
 0, //0x34
 0, //0x38
 0, //0x3C
 0, //0x40
 0, //0x44
 0, //0x48
 0, //0x4C
 0, //0x50
 0, //0x54
 0, //0x58
 0, //0x5C
 0, //0x60
 0, //0x64
 0, //0x68
 0, //0x6C
 0, //0x70
 0, //0x74
 0, //0x78
 0, //0x7C
 0, //0x80
 0, //0x84
 0, //0x88
 0, //0x8C
 0, //0x90
 0, //0x94
 0, //0x98
 0, //0x9C
 0, //0xA0
 0, //0xA4
 0, //0xA8
 0, //0xAC
 (unsigned int)TIM2_Interrupt, //0xB0
 0, //0xB4
 0, //0xB8
 0, //0xBC
 0, //0xC0
 0, //0xC4
 0, //0xC8
 0, //0xCC
 0, //0xD0
 0, //0xD4
 0, //0xD8
 0, //0xDC
 0, //0xE0
 0, //0xE4
 0, //0xE8
 0, //0xEC
 0, //0xF0
 0, //0xF4
 0, //0xF8
 0, //0xFC
 0, //0x100
 0, //0x104
 0, //0x108
 0, //0x10C
 0, //0x110
 0, //0x114
 0, //0x118
 0, //0x11C
 0, //0x120
 0, //0x124
 0, //0x128
 0, //0x12C
 0, //0x130
 0, //0x134
 0, //0x138
 0, //0x13C
};
