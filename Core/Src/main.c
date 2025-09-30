#include "stm32f4xx.h"  // Adapte selon ton STM32

int main(void)
{
    // ========== Étape 1 : Activation des horloges ==========
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;  // Horloge GPIOA
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;  // Horloge GPIOC
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; // Horloge SYSCFG

    // ========== Étape 2 : Configuration GPIO ==========
    // PA0 en entrée (par défaut) avec pull-down
    GPIOA->MODER &= ~(3U << (0*2));       // Input mode
    GPIOA->PUPDR &= ~(3U << (0*2));
    GPIOA->PUPDR |= (2U << (0*2));        // Pull-down (2)
    // Note: Utilise pull-up (1) si bouton connecté à GND

    // PC13 en sortie (LED)
    GPIOC->MODER &= ~(3U << (13*2));      // Efface
    GPIOC->MODER |= (1U << (13*2));       // Output mode

    // ========== Étape 3 : Routage EXTI ==========
    SYSCFG->EXTICR[0] &= ~(0xF << 0);     // Efface EXTI0
    SYSCFG->EXTICR[0] |= (0 << 0);        // PA pour EXTI0

    // ========== Étape 4 : Configuration EXTI ==========
    EXTI->RTSR |= (1 << 0);               // Front montant
    EXTI->FTSR &= ~(1 << 0);              // Pas de front descendant
    EXTI->PR |= (1 << 0);                 // Efface pending
    EXTI->IMR |= (1 << 0);                // Démasque EXTI0

    // ========== Étape 5 : Configuration NVIC ==========
    NVIC_SetPriority(EXTI0_IRQn, 2);      // Priorité 2
    NVIC_EnableIRQ(EXTI0_IRQn);           // Active IRQ

    // ========== Étape 7 : Boucle principale ==========
    while(1)
    {
        __WFI();  // Wait For Interrupt (optionnel, économise l'énergie)

        // Ou simplement vide :
        // (rien ici, tout se passe dans l'ISR)
    }
}

// ========== Étape 6 : Handler ==========
void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & (1 << 0))              // Vérifie PR0
    {
        EXTI->PR |= (1 << 0);             // Efface PR0
        GPIOC->ODR ^= (1 << 13);          // Toggle LED
    }
}
