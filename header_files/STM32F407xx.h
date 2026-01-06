#ifndef STM32F407XX_H
#define STM32F407XX_H

#include <stdint.h>

#define __vo volatile

/* ================= Processor specific ================= */
#define ENABLE          1
#define DISABLE         0
#define SET             ENABLE
#define RESET           DISABLE

/* ================= Base addresses ================= */
#define PERIPH_BASEADDR     0x40000000U
#define APB1_BASEADDR       PERIPH_BASEADDR
#define APB2_BASEADDR       0x40010000U
#define AHB1_BASEADDR       0x40020000U

#define GPIOA_BASEADDR      (AHB1_BASEADDR + 0x0000)
#define GPIOB_BASEADDR      (AHB1_BASEADDR + 0x0400)
#define GPIOC_BASEADDR      (AHB1_BASEADDR + 0x0800)

#define RCC_BASEADDR        (AHB1_BASEADDR + 0x3800)

#define I2C1_BASEADDR       (APB1_BASEADDR + 0x5400)
#define SPI1_BASEADDR       (APB2_BASEADDR + 0x3000)

/* ================= Register structures ================= */

typedef struct
{
    __vo uint32_t MODER;
    __vo uint32_t OTYPER;
    __vo uint32_t OSPEEDR;
    __vo uint32_t PUPDR;
    __vo uint32_t IDR;
    __vo uint32_t ODR;
    __vo uint32_t BSRR;
    __vo uint32_t LCKR;
    __vo uint32_t AFR[2];
}GPIO_RegDef_t;

typedef struct
{
    __vo uint32_t CR;
    __vo uint32_t PLLCFGR;
    __vo uint32_t CFGR;
    __vo uint32_t CIR;
    __vo uint32_t AHB1RSTR;
    __vo uint32_t AHB1ENR;
    __vo uint32_t APB1ENR;
    __vo uint32_t APB2ENR;
}RCC_RegDef_t;

typedef struct
{
    __vo uint32_t CR1;
    __vo uint32_t CR2;
    __vo uint32_t OAR1;
    __vo uint32_t OAR2;
    __vo uint32_t DR;
    __vo uint32_t SR1;
    __vo uint32_t SR2;
    __vo uint32_t CCR;
    __vo uint32_t TRISE;
}I2C_RegDef_t;

typedef struct
{
    __vo uint32_t CR1;
    __vo uint32_t CR2;
    __vo uint32_t SR;
    __vo uint32_t DR;
}SPI_RegDef_t;

/* ================= Peripheral definitions ================= */

#define GPIOA   ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB   ((GPIO_RegDef_t*)GPIOB_BASEADDR)

#define RCC     ((RCC_RegDef_t*)RCC_BASEADDR)

#define I2C1    ((I2C_RegDef_t*)I2C1_BASEADDR)
#define SPI1    ((SPI_RegDef_t*)SPI1_BASEADDR)

/* ================= Clock enable macros ================= */

#define GPIOA_PCLK_EN()     (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()     (RCC->AHB1ENR |= (1 << 1))
#define I2C1_PCLK_EN()      (RCC->APB1ENR |= (1 << 21))
#define SPI1_PCLK_EN()      (RCC->APB2ENR |= (1 << 12))

/* ================= Utility ================= */
uint32_t RCC_GetPCLK1Value(void);

#endif
