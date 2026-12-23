/*
LED connection: PC13
 * PORT: C
 * PIN: 13
Port C connected to APB2
*/
#include <stdint.h>

// Peripherals addresses
#define PERIPHERALS_BASE  (0x40000000UL)
#define PORT_C_OFFSET     (0x11000UL)
#define PORT_C_BASE       (PERIPHERALS_BASE + PORT_C_OFFSET)
#define RCC_OFFSET        (0x21000UL)
#define RCC_BASE          (PERIPHERALS_BASE + RCC_OFFSET)

// Registers addresses
// RCC (clocks): Bit 4 -> IOPCEN
#define RCC_APB2ENR_OFFSET    (0x18UL)
#define RCC_APB2ENR_ADDR      (RCC_BASE + RCC_APB2ENR_OFFSET)
#define RCC_APB2ENR           (*(volatile uint32_t*)RCC_APB2ENR_ADDR)
// GPIO mode and direction
// CNF and MODE at configuration register high
// Data at output data register
#define GPIOC_CRH_OFFSET      (0x04UL)
#define GPIOC_CRH_ADDR        (PORT_C_BASE + GPIOC_CRH_OFFSET)
#define GPIOC_CRH             (*(volatile uint32_t*)GPIOC_CRH_ADDR)
#define GPIOC_ODR_OFFSET      (0x0CUL)
#define GPIOC_ODR_ADDR        (PORT_C_BASE + GPIOC_ODR_OFFSET)
#define GPIOC_ODR             (*(volatile uint32_t*)GPIOC_ODR_ADDR)

// Configuration bits
// Enable clock to port C
#define IOPCEN            (1UL << 4)
// Open drain mode (CNF[1:0] = 01, MODE[1:0] = 10)
// CNF13 already at 01 from reset value, only need to change MODE13
#define OPEN_DRAIN_MODE   (1UL << 21)
#define PC13              (1UL << 13)
#define LED_PIN           (PC13)


int main(void)
{
  // Enable clock access to Port C
  RCC_APB2ENR |= IOPCEN;
  // Set PC13 to output in open drain mode
  GPIOC_CRH |= OPEN_DRAIN_MODE;

  while (1)
  {
    // Toggle LED pin
    // Writting a '0' to the ODR in open drain mode activates the NMOS pulling the line to ground
    // Writting a '1' doesnt activate the PMOS, it just leaves the pin in HiZ (disconnects it)
    GPIOC_ODR ^= LED_PIN;

    int dummy = 0;
    for (int i = 0; i < 1000000; i++)
    {
      dummy++;
    }
  }
}

