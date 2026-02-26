// Include the standard STM32 library for hardware control
#include "stm32f4xx.h"
// Lookup codes for seven-seg (common cathode)
uint8_t Display[] = {
0x3F, //0
0x06, //1
0x5B, //2
0x4F, //3
0x66, //4
0x6D, //5
0x7D, //6
0x07, //7
0x7F, //8
0x6F //9
};
// Variable Declaration
volatile uint8_t candA = 0;
volatile uint8_t candB = 0;
volatile uint8_t buttonpress0 = 0; // PA0 → RESET
volatile uint8_t buttonpress1 = 0; // PA1 → B
volatile uint8_t buttonpress2 = 0; // PA4 → A
// Function Declaration
void Pin_config();
void EXTI_Init(void);
void reset(void);
void inc_cand_A(void);
void inc_cand_B(void);
void display_cand_A(uint8_t numberA);
void display_cand_B(uint8_t numberB);
int main(void)
{
Pin_config();
EXTI_Init();
display_cand_A(0);
display_cand_B(0);
while (1)
{
// Candidate A (PA4)
if (buttonpress2)
{
inc_cand_A();
buttonpress2 = 0;
}
// Candidate B (PA1)
if (buttonpress1)
{
inc_cand_B();
buttonpress1 = 0;
}
// Reset votes (PA0)
if (buttonpress0)
{

reset();
buttonpress0 = 0;
}
}
}
// Pin Config
void Pin_config(void)
{
// Enable GPIOA, GPIOB and GPIOC clocks
RCC->AHB1ENR |= 0x07;
// PA0, PA1, PA4 as input
GPIOA->MODER &= ~((3U << 0) | (3U << 2) | (3U << 8));
// Clear PUPDR
GPIOA->PUPDR &= ~((3U << 0) | (3U << 2) | (3U << 8));
// Pull-down PA0, PA1, PA4
GPIOA->PUPDR |= ((2U << 0) | (2U << 2) | (2U << 8));
// PB all output (7-seg A)
GPIOB->MODER = 0x5555;
// PC all output (7-seg B)
GPIOC->MODER = 0x5555;
}
// EXTI Initialization for PA0, PA1, PA4
void EXTI_Init(void)
{
// Enable SYSCFG clock
RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
// Map PA0 → EXTI0
// Map PA1 → EXTI1
// Map PA4 → EXTI4
SYSCFG->EXTICR[0] &= ~(0xFFFF); // EXTI0–3 all PA
SYSCFG->EXTICR[1] &= ~(0x000F); // EXTI4 = PA4
// Unmask EXTI lines
EXTI->IMR |= (1 << 0) | (1 << 1) | (1 << 4);
// Rising-edge trigger
EXTI->RTSR |= (1 << 0) | (1 << 1) | (1 << 4);
// Enable NVIC interrupts
NVIC_EnableIRQ(EXTI0_IRQn); // PA0
NVIC_EnableIRQ(EXTI1_IRQn); // PA1
NVIC_EnableIRQ(EXTI4_IRQn); // PA4
// Set priority
NVIC_SetPriority(EXTI0_IRQn, 1);
NVIC_SetPriority(EXTI1_IRQn, 2);
NVIC_SetPriority(EXTI4_IRQn, 3);
}
// EXTI0 Interrupt Handler (PA0 → Reset)
void EXTI0_IRQHandler(void)
{
if (EXTI->PR & EXTI_PR_PR0)
{
EXTI->PR |= EXTI_PR_PR0;
buttonpress0 = 1;
}
}
// EXTI1 Interrupt Handler (PA1 → Candidate B)
void EXTI1_IRQHandler(void)

{
if (EXTI->PR & EXTI_PR_PR1)
{
EXTI->PR |= EXTI_PR_PR1;
buttonpress1 = 1;
}
}
// EXTI4 Interrupt Handler (PA4 → Candidate A)
void EXTI4_IRQHandler(void)
{
if (EXTI->PR & EXTI_PR_PR4)
{
EXTI->PR |= EXTI_PR_PR4;
buttonpress2 = 1;
}
}
void reset(void)
{
candA = 0;
candB = 0;
display_cand_A(candA);
display_cand_B(candB);
}
void inc_cand_A(void)
{
if (candA < 9) candA++;
display_cand_A(candA);
}
void inc_cand_B(void)
{
if (candB < 9) candB++;
display_cand_B(candB);
}
// Display Candidate A on PB
void display_cand_A(uint8_t numberA)
{
if (numberA <= 9)
GPIOB->ODR = Display[numberA];
else
GPIOB->ODR = Display[9];
}
// Display Candidate B on PC
void display_cand_B(uint8_t numberB)
{
if (numberB <= 9)
GPIOC->ODR = Display[numberB];
else
GPIOC->ODR = Display[9];
}
