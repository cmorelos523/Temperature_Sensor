/*
LED connection: PC13
 * PORT: C
 * PIN: 13
Port C connected to APB2
*/
#include <stdint.h>
// #include "main.h"

// Peripherals addresses
#define PERIPHERALS_BASE  (0x40000000UL)
#define PORT_C_OFFSET     (0x11000UL)
#define PORT_C_BASE       (PERIPHERALS_BASE + PORT_C_OFFSET)
#define RCC_OFFSET        (0x21000UL)
#define RCC_BASE          (PERIPHERALS_BASE + RCC_OFFSET)

// Configuration bits
// Enable clock to port C
#define IOPCEN            (1UL << 4)
// Open drain mode (CNF[1:0] = 01, MODE[1:0] = 10)
// CNF13 already at 01 from reset value, only need to change MODE13
#define OPEN_DRAIN_MODE   (1UL << 21)
#define PC13              (1UL << 13)
#define LED_PIN           (PC13)

typedef struct
{
  // Clock control register 
  volatile uint32_t CR;
  // Clock configuration register
  volatile uint32_t CFGR;
  // Clock interrupt register
  volatile uint32_t CIR;
  // APB2 peripheral reset
  volatile uint32_t APB2RSTR;
  // APB1 peripheral reset
  volatile uint32_t APB1RSTR;
  // AHB peripheral clock enable
  volatile uint32_t AHBENR;
  // APB2 peripheral clock enable
  volatile uint32_t APB2ENR;
  // APB1 peripheral clock enable
  volatile uint32_t APB1ENR;
  // Back up domain control
  volatile uint32_t BDCR;
  // Control/status
  volatile uint32_t CSR;
  // AHB peripheral clock reset
  volatile uint32_t AHBRSTR;
  // Clock configuration 2
  volatile uint32_t CFGR2;
} RCC_t;

typedef struct
{
  // Configuration registers, high->[1], low->[0] 
  volatile uint32_t CR[2];
  // Input data register
  volatile uint32_t IDR;
  // Output data register
  volatile uint32_t ODR;
  // Bit set/reset register
  volatile uint32_t BSRR;
  // Bit reset register
  volatile uint32_t BRR;
  // Configuraion lock register
  volatile uint32_t LCKR;
} GPIOC_t;

#define RCC   ((RCC_t*)RCC_BASE)
#define GPIOC ((GPIOC_t*)PORT_C_BASE)


int main(void)
{
  // Enable clock access to Port C
  RCC->APB2ENR |= IOPCEN;

  // Set PC13 to output in open drain mode
  GPIOC->CR[1] |= OPEN_DRAIN_MODE;
  int dummy = 0;

  while (1)
  {
    // Toggle LED pin using the BSRR register
    // Writting a '0' to the ODR in open drain mode activates the NMOS pulling the line to ground
    // Writting a '1' doesnt activate the PMOS, it just leaves the pin in HiZ (disconnects it)
    // Set the output bit
    GPIOC->BSRR = LED_PIN;

    for (int i = 0; i < 1000000; i++)
    {
      dummy++;
    }
    
    // Clear the output bit
    GPIOC->BSRR = (1UL << 29);
    dummy = 0;
    for (int i = 0; i < 1000000; i++)
    {
      dummy++;
    }
  }
}

