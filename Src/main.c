 /**
 ******************************************************************************
 * @file    main.c
 * @author  Equipo 5
 * @board   NUCLEO-F103RB (STM32F103RB)
 ******************************************************************************
 * @brief   Actividad M2.8 — PWM con STM32F103RB
 *
 * ─────────────────────────────────────────────────────────────────────────────
 *  PARTE I — Señal PWM a 1 kHz con 25% de duty cycle
 *
 *    • Generada automáticamente en PA0 (TIM2_CH1) desde el arranque.
 *    • Verificar con osciloscopio:
 *        Frecuencia : 1 000 Hz  (periodo = 1 ms)
 *        Duty cycle : 25 %      (250 µs en ALTO, 750 µs en BAJO)
 *
 * ─────────────────────────────────────────────────────────────────────────────
 *  PARTE II — Opción 3: Modulación de Intensidad de LED RGB
 *
 *    PA0 → TIM2_CH1 (PWM 1 kHz) → LED ROJO   (intensidad 0-100% en pasos 10%)
 *    PA6 → GPIO Output           → LED VERDE  (encendido/apagado)
 *    PA7 → GPIO Output           → LED AZUL   (encendido/apagado)
 *
 *    Control desde teclado matricial 4×4:
 *
 *      Tecla  Acción
 *      ─────  ─────────────────────────────────────────────────
 *        *    ROJO: bajar duty cycle 10%  (mínimo 0%)
 *        #    ROJO: subir duty cycle 10%  (máximo 100%)
 *        2    Toggle VERDE (ON ↔ OFF)
 *        3    Toggle AZUL  (ON ↔ OFF)
 *        0    Apagar todo  (ROJO=0%, VERDE=OFF, AZUL=OFF)
 *        D    Encender todo al máximo (ROJO=100%, VERDE=ON, AZUL=ON)
 *
 *    Cada cambio se reporta por UART (115200 bps) en el terminal (PuTTY).
 *
 * ─────────────────────────────────────────────────────────────────────────────
 *  Mapa de pines completo:
 *
 *    PA0  → TIM2_CH1  (AF Push-Pull 10 MHz) → LED ROJO del RGB
 *    PA5  → GPIO Out  (PP 2 MHz)            → LED verde de la placa (heartbeat)
 *    PA6  → GPIO Out  (PP 2 MHz)            → LED VERDE del RGB
 *    PA7  → GPIO Out  (PP 2 MHz)            → LED AZUL  del RGB
 *    PA9  → USART1 TX (AF PP 2 MHz)         → FTDI TX  → PC
 *    PA10 → USART1 RX (Input Floating)      → FTDI RX  → PC
 *    PC13 → Input Pull-up                   → Botón B1 (no usado aquí)
 *
 *    PB12 → GPIO Out (PP 2 MHz) → Fila 0 teclado
 *    PB13 → GPIO Out (PP 2 MHz) → Fila 1 teclado
 *    PB14 → GPIO Out (PP 2 MHz) → Fila 2 teclado
 *    PB15 → GPIO Out (PP 2 MHz) → Fila 3 teclado
 *    PB0  → Input Pull-up       → Columna 0 teclado
 *    PB1  → Input Pull-up       → Columna 1 teclado
 *    PB10 → Input Pull-up       → Columna 2 teclado
 *    PB11 → Input Pull-up       → Columna 3 teclado
 *
 * ─────────────────────────────────────────────────────────────────────────────
 *  Mapa del teclado matricial 4×4:
 *
 *      COL0(PB0)  COL1(PB1)  COL2(PB10)  COL3(PB11)
 *  F0(PB12)  [ 1 ]      [ 2 ]      [  3  ]      [ A ]
 *  F1(PB13)  [ 4 ]      [ 5 ]      [  6  ]      [ B ]
 *  F2(PB14)  [ 7 ]      [ 8 ]      [  9  ]      [ C ]
 *  F3(PB15)  [ * ]      [ 0 ]      [  #  ]      [ D ]
 ******************************************************************************
 */

#include <stdint.h>
#include <stdio.h>
#include "main.h"
#include "user_uart.h"
#include "user_timer.h"

/* ─────────────────────────────────────────────────────────────────────────
 *  Teclado matricial 4×4
 * ─────────────────────────────────────────────────────────────────────── */
#define KEY_ROWS  4U
#define KEY_COLS  4U

static const char keymap[KEY_ROWS][KEY_COLS] = {
    { '1', '2', '3', 'A' },
    { '4', '5', '6', 'B' },
    { '7', '8', '9', 'C' },
    { '*', '0', '#', 'D' }
};

/* Máscaras de bit para filas (salidas) y columnas (entradas) */
static const uint32_t row_pins[KEY_ROWS] = {
    (0x1UL << 12U),   /* PB12 — Fila 0 */
    (0x1UL << 13U),   /* PB13 — Fila 1 */
    (0x1UL << 14U),   /* PB14 — Fila 2 */
    (0x1UL << 15U)    /* PB15 — Fila 3 */
};

static const uint32_t col_pins[KEY_COLS] = {
    (0x1UL <<  0U),   /* PB0  — Columna 0 */
    (0x1UL <<  1U),   /* PB1  — Columna 1 */
    (0x1UL << 10U),   /* PB10 — Columna 2 */
    (0x1UL << 11U)    /* PB11 — Columna 3 */
};

/* ─────────────────────────────────────────────────────────────────────────
 *  Estado global del LED RGB
 * ─────────────────────────────────────────────────────────────────────── */
static uint8_t g_red_duty = 25U;   /* duty cycle inicial = 25% (Parte I) */
static uint8_t g_green_on = 0U;
static uint8_t g_blue_on  = 0U;

/* ─────────────────────────────────────────────────────────────────────────
 *  Prototipos locales
 * ─────────────────────────────────────────────────────────────────────── */
static void  Keypad_Init(void);
static char  Keypad_GetKey(void);
static void  delay_ms(uint32_t ms);
static void  RGB_SetGreen(uint8_t state);
static void  RGB_SetBlue(uint8_t state);
static void  print_status(void);
static void  print_menu(void);
static void  process_key(char key);

/* ══════════════════════════════════════════════════════════════════════════
 *  main
 * ══════════════════════════════════════════════════════════════════════ */
int main(void) {

    USER_SystemClock_Config();   /* SYSCLK = 64 MHz (PLL × 16 desde HSI/2) */
    USER_GPIO_Init();            /* Todos los pines del proyecto            */
    USER_USART1_Init();          /* UART1 a 115200 bps para printf()        */
    USER_Timer2_PWM_Init();      /* TIM2_CH1: 1 kHz, 25% duty en PA0       */
    Keypad_Init();               /* Teclado matricial en GPIOB              */

    /* Banner de bienvenida */
    printf("\r\n\r\n");
    printf("**************************************************\r\n");
    printf("*   Actividad M2.8 - PWM con STM32F103RB        *\r\n");
    printf("*   Equipo 5  -  NUCLEO-F103RB                  *\r\n");
    printf("**************************************************\r\n\r\n");
    printf("PARTE I activa: medir con osciloscopio en PA0.\r\n");
    printf("  Frecuencia esperada : 1 000 Hz  (periodo = 1 ms)\r\n");
    printf("  Duty cycle esperado : 25%%        (250 us en ALTO)\r\n\r\n");
    printf("PARTE II activa: LED RGB controlado por teclado.\r\n");

    print_menu();
    print_status();

    /* ── Superloop ── */
    for (;;) {

        char key = Keypad_GetKey();

        if (key != '\0') {
            printf("\r\nTecla presionada: [%c]\r\n", key);
            process_key(key);
        }

        /* Heartbeat: toggle LED de la placa (PA5) cada ~500 ms */
        static uint32_t tick = 0U;
        if (++tick >= 50000U) {
            tick = 0U;
            GPIOA->ODR ^= (0x1UL << 5U);
        }
    }
}

/* ══════════════════════════════════════════════════════════════════════════
 *  process_key — ejecuta la acción correspondiente a la tecla
 * ══════════════════════════════════════════════════════════════════════ */
static void process_key(char key) {
    switch (key) {

        case '*':   /* ROJO: bajar duty 10% */
            if (g_red_duty >= 10U) g_red_duty -= 10U;
            else                   g_red_duty  = 0U;
            USER_Timer2_SetDuty(g_red_duty);
            printf("[*] Duty ROJO reducido → %d%%\r\n", g_red_duty);
            print_status();
            break;

        case '#':   /* ROJO: subir duty 10% */
            if (g_red_duty <= 90U) g_red_duty += 10U;
            else                   g_red_duty  = 100U;
            USER_Timer2_SetDuty(g_red_duty);
            printf("[#] Duty ROJO aumentado → %d%%\r\n", g_red_duty);
            print_status();
            break;

        case '2':   /* Toggle VERDE */
            g_green_on ^= 1U;
            RGB_SetGreen(g_green_on);
            printf("[2] VERDE: %s\r\n", g_green_on ? "ON" : "OFF");
            print_status();
            break;

        case '3':   /* Toggle AZUL */
            g_blue_on ^= 1U;
            RGB_SetBlue(g_blue_on);
            printf("[3] AZUL: %s\r\n", g_blue_on ? "ON" : "OFF");
            print_status();
            break;

        case '0':   /* Apagar todo */
            g_red_duty = 0U;  g_green_on = 0U;  g_blue_on = 0U;
            USER_Timer2_SetDuty(0U);
            RGB_SetGreen(0U);
            RGB_SetBlue(0U);
            printf("[0] Todo apagado.\r\n");
            print_status();
            break;

        case 'D':   /* Encender todo al maximo */
            g_red_duty = 100U;  g_green_on = 1U;  g_blue_on = 1U;
            USER_Timer2_SetDuty(100U);
            RGB_SetGreen(1U);
            RGB_SetBlue(1U);
            printf("[D] Todo al MAXIMO.\r\n");
            print_status();
            break;

        default:
            /* Teclas sin función asignada — ignorar */
            break;
    }
}

/* ══════════════════════════════════════════════════════════════════════════
 *  RGB_SetGreen / RGB_SetBlue — control estático (GPIO) del LED RGB
 * ══════════════════════════════════════════════════════════════════════ */
static void RGB_SetGreen(uint8_t state) {
    if (state) GPIOA->ODR |=  (0x1UL << 6U);
    else       GPIOA->ODR &= ~(0x1UL << 6U);
}

static void RGB_SetBlue(uint8_t state) {
    if (state) GPIOA->ODR |=  (0x1UL << 7U);
    else       GPIOA->ODR &= ~(0x1UL << 7U);
}

/* ══════════════════════════════════════════════════════════════════════════
 *  print_status — muestra el estado actual del LED RGB
 * ══════════════════════════════════════════════════════════════════════ */
static void print_status(void) {
    printf("-----------------------------------\r\n");
    printf("  ESTADO ACTUAL LED RGB\r\n");
    printf("  ROJO  (PWM 1kHz) : %3d %%\r\n", g_red_duty);
    printf("  VERDE (GPIO)     : %s\r\n", g_green_on ? "ON " : "OFF");
    printf("  AZUL  (GPIO)     : %s\r\n", g_blue_on  ? "ON " : "OFF");
    printf("-----------------------------------\r\n");
}

/* ══════════════════════════════════════════════════════════════════════════
 *  print_menu — muestra el menú de control
 * ══════════════════════════════════════════════════════════════════════ */
static void print_menu(void) {
    printf("\r\n=== MENU DE CONTROL ===\r\n");
    printf("  [*]  ROJO: duty -10%%  (min 0%%)\r\n");
    printf("  [#]  ROJO: duty +10%%  (max 100%%)\r\n");
    printf("  [2]  Toggle VERDE (ON/OFF)\r\n");
    printf("  [3]  Toggle AZUL  (ON/OFF)\r\n");
    printf("  [0]  Apagar todo\r\n");
    printf("  [D]  Encender todo al maximo\r\n");
    printf("========================\r\n");
}

/* ══════════════════════════════════════════════════════════════════════════
 *  Keypad_Init — configura GPIOB para el teclado matricial 4×4
 *
 *  Filas PB12-PB15: GPIO Output Push-Pull 2 MHz
 *    CRH bits [31:16]: MODE=10 (2MHz), CNF=00 (GP PP) → nibble 0x2 por pin
 *
 *  Columnas PB0, PB1: Input Pull-up → CRL
 *    MODE=00 (input), CNF=10 (pull-up/down) → nibble 0x8
 *    ODR=1 activa el pull-up interno
 *
 *  Columnas PB10, PB11: Input Pull-up → CRH
 *    PB10 → bits [11:8],  PB11 → bits [15:12]
 * ══════════════════════════════════════════════════════════════════════ */
static void Keypad_Init(void) {

    /* Habilitar reloj GPIOB (APB2ENR bit 3 = IOPBEN) */
    RCC->APB2ENR |= (0x1UL << 3U);

    /* ── Filas PB12-PB15: Output PP 2 MHz ── */
    GPIOB->CRH &= ~(0xFFFFUL << 16U);   /* limpiar PB12-PB15 */
    GPIOB->CRH |=  (0x2222UL << 16U);   /* MODE=10, CNF=00   */
    GPIOB->ODR |=  (0xFUL    << 12U);   /* iniciar ALTO (inactivo) */

    /* ── Columnas PB0, PB1: Input Pull-up ── */
    GPIOB->CRL &= ~(0xFFUL << 0U);
    GPIOB->CRL |=  (0x88UL << 0U);      /* MODE=00, CNF=10 */
    GPIOB->ODR |=  (0x3UL  << 0U);      /* ODR=1 → pull-up */

    /* ── Columnas PB10, PB11: Input Pull-up ── */
    GPIOB->CRH &= ~(0xFFUL << 8U);
    GPIOB->CRH |=  (0x88UL << 8U);      /* MODE=00, CNF=10 */
    GPIOB->ODR |=  (0x3UL  << 10U);     /* ODR=1 → pull-up */
}

/* ══════════════════════════════════════════════════════════════════════════
 *  delay_ms — retardo por software (para debounce del teclado)
 *
 *  A 64 MHz, ~6400 NOPs ≈ 1 ms (suficiente para eliminar rebotes de 5-20 ms)
 * ══════════════════════════════════════════════════════════════════════ */
static void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < (ms * 6400U); i++) {
        __asm volatile ("nop");
    }
}

/* ══════════════════════════════════════════════════════════════════════════
 *  Keypad_GetKey — escaneo por filas del teclado matricial
 *
 *  Algoritmo:
 *   Para cada fila i:
 *     1. Poner fila i en BAJO (activa), resto en ALTO
 *     2. Esperar 2 ms
 *     3. Leer cada columna j
 *     4. Columna j = BAJO → tecla (i,j) presionada:
 *        a. Debounce 20 ms + confirmar
 *        b. Restaurar fila
 *        c. Esperar liberación + debounce de liberación
 *        d. Retornar keymap[i][j]
 *     5. Restaurar fila antes de continuar
 *
 *  @return  Carácter presionado, o '\0' si ninguna tecla activa.
 * ══════════════════════════════════════════════════════════════════════ */
static char Keypad_GetKey(void) {
    for (uint8_t row = 0; row < KEY_ROWS; row++) {

        /* Activar fila (poner en BAJO) */
        GPIOB->ODR &= ~row_pins[row];
        delay_ms(2U);

        for (uint8_t col = 0; col < KEY_COLS; col++) {

            if (!(GPIOB->IDR & col_pins[col])) {   /* columna en BAJO = pulsada */

                delay_ms(20U);   /* debounce */

                if (!(GPIOB->IDR & col_pins[col])) {   /* confirmar pulsación */

                    GPIOB->ODR |= row_pins[row];   /* restaurar fila */

                    /* Esperar que el usuario suelte la tecla */
                    while (!(GPIOB->IDR & col_pins[col]));
                    delay_ms(20U);   /* debounce de liberación */

                    return keymap[row][col];
                }
            }
        }

        /* Desactivar fila (volver a ALTO) */
        GPIOB->ODR |= row_pins[row];
    }
    return '\0';
}

/* ══════════════════════════════════════════════════════════════════════════
 *  USER_GPIO_Init — configura todos los pines del proyecto
 *
 *  Tabla de modos (nibble de 4 bits en CRL/CRH):
 *    Output PP  2 MHz → MODE=10, CNF=00 → 0x2
 *    Output PP 10 MHz → MODE=01, CNF=00 → 0x1
 *    AF PP      2 MHz → MODE=10, CNF=10 → 0xA
 *    AF PP     10 MHz → MODE=01, CNF=10 → 0x9   ← PA0 TIM2_CH1
 *    Input Floating   → MODE=00, CNF=01 → 0x4
 *    Input Pull-up    → MODE=00, CNF=10 → 0x8   (ODR=1)
 * ══════════════════════════════════════════════════════════════════════ */
void USER_GPIO_Init(void) {

    /* Habilitar relojes GPIOA y GPIOC */
    RCC->APB2ENR |= (0x1UL << 2U)    /* IOPAEN */
                 |  (0x1UL << 4U);   /* IOPCEN */

    /* PA0: AF PP 10 MHz → TIM2_CH1 (señal PWM)
       CRL bits [3:0]:  nibble = 0x9  */
    GPIOA->CRL &= ~(0xFUL << 0U);
    GPIOA->CRL |=  (0x9UL << 0U);

    /* PA5: GP Output PP 2 MHz → LED verde de la placa (heartbeat)
       CRL bits [23:20]: nibble = 0x2  */
    GPIOA->CRL &= ~(0xFUL << 20U);
    GPIOA->CRL |=  (0x2UL << 20U);
    GPIOA->ODR &= ~(0x1UL << 5U);    /* apagado al inicio */

    /* PA6: GP Output PP 2 MHz → LED VERDE del RGB
       CRL bits [27:24]: nibble = 0x2  */
    GPIOA->CRL &= ~(0xFUL << 24U);
    GPIOA->CRL |=  (0x2UL << 24U);
    GPIOA->ODR &= ~(0x1UL << 6U);    /* apagado al inicio */

    /* PA7: GP Output PP 2 MHz → LED AZUL del RGB
       CRL bits [31:28]: nibble = 0x2  */
    GPIOA->CRL &= ~(0xFUL << 28U);
    GPIOA->CRL |=  (0x2UL << 28U);
    GPIOA->ODR &= ~(0x1UL << 7U);    /* apagado al inicio */

    /* PA9: AF PP 2 MHz → USART1 TX
       CRH bits [7:4]: nibble = 0xA  */
    GPIOA->CRH &= ~(0xFUL << 4U);
    GPIOA->CRH |=  (0xAUL << 4U);

    /* PA10: Input Floating → USART1 RX
       CRH bits [11:8]: nibble = 0x4  */
    GPIOA->CRH &= ~(0xFUL << 8U);
    GPIOA->CRH |=  (0x4UL << 8U);

    /* PC13: Input Pull-up → Botón B1 (activo en LOW)
       CRH bits [23:20]: nibble = 0x8 + ODR=1  */
    GPIOC->CRH &= ~(0xFUL << 20U);
    GPIOC->CRH |=  (0x8UL << 20U);
    GPIOC->ODR |=  (0x1UL << 13U);
}

/* ══════════════════════════════════════════════════════════════════════════
 *  USER_SystemClock_Config — PLL → SYSCLK = 64 MHz
 *
 *  Fuente: HSI (8 MHz) / 2 = 4 MHz → PLL × 16 = 64 MHz
 *
 *  Secuencia (RM0008 §7.3):
 *   1. Flash: 2 wait states (requerido para SYSCLK > 48 MHz)
 *   2. Limpiar bits PLL en CFGR
 *   3. PLLSRC = 0 (HSI/2)  PLLMUL = 1111b (×16)
 *   4. APB1 dividido /2  (APB1 máx 36 MHz → 32 MHz OK)
 *   5. Encender PLL y esperar PLLRDY
 *   6. Seleccionar PLL como SYSCLK (SW=10b) y esperar SWS=10b
 * ══════════════════════════════════════════════════════════════════════ */
void USER_SystemClock_Config(void) {

    /* 1. Flash latency: 2 wait states */
    FLASH->ACR &= ~(0x7UL << 0U);
    FLASH->ACR |=  (0x2UL << 0U);

    /* 2. Limpiar fuente PLL, APB2, APB1, multiplicador */
    RCC->CFGR &= ~(0x1UL << 16U)   /* PLLSRC */
              &  ~(0x7UL << 11U)   /* PPRE2  */
              &  ~(0x7UL <<  8U)   /* PPRE1  */
              &  ~(0xFUL << 18U);  /* PLLMUL */

    /* 3. PLL × 16: PLLMUL = 1111b (bits [21:18]) */
    RCC->CFGR |= (0xFUL << 18U);

    /* 4. APB1 / 2: PPRE1 = 100b (bits [10:8]) */
    RCC->CFGR |= (0x4UL << 8U);

    /* 5. Encender PLL y esperar listo */
    RCC->CR |= (0x1UL << 24U);
    while (!(RCC->CR & (0x1UL << 25U)));

    /* 6. Seleccionar PLL como SYSCLK */
    RCC->CFGR &= ~(0x3UL << 0U);
    RCC->CFGR |=  (0x2UL << 0U);
    while ((RCC->CFGR & (0x3UL << 2U)) != (0x2UL << 2U));
}