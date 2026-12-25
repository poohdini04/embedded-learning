#include "main.h"
#include <stdint.h>

/* PA9 drives the active-low LED3 on the board used by GPIO_test. */
#define BENCH_GPIO_PORT GPIOA
#define BENCH_GPIO_PIN GPIO_PIN_9
#define BENCH_PAIRS 1000U
#define BENCH_TRIALS 3U

volatile uint32_t g_data = 0x12345678U;
/* Arm Compiler 5 can group small zero-initialized objects with RW data. */
volatile uint32_t g_bss __attribute__((section(".bss"), zero_init));
const uint32_t g_const = 0x11223344U;
volatile uintptr_t addresses[4];

volatile uint32_t bench_ok;
volatile uint32_t bench_clock_hz;
volatile uint32_t cycles_hal[BENCH_TRIALS];
volatile uint32_t cycles_reg[BENCH_TRIALS];

static void BenchmarkGPIO_Init(void)
{
    GPIO_InitTypeDef pin = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    HAL_GPIO_WritePin(BENCH_GPIO_PORT, BENCH_GPIO_PIN, GPIO_PIN_SET);
    pin.Pin = BENCH_GPIO_PIN;
    pin.Mode = GPIO_MODE_OUTPUT_PP;
    pin.Pull = GPIO_NOPULL;
    pin.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BENCH_GPIO_PORT, &pin);
}

static uint32_t DWT_Init(void)
{
    uint32_t start;

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    if ((DWT->CTRL & DWT_CTRL_NOCYCCNT_Msk) != 0U)
    {
        return 0U;
    }

    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    __DSB();
    __ISB();
    start = DWT->CYCCNT;
    __NOP();
    __NOP();
    __NOP();
    return DWT->CYCCNT != start;
}

static uint32_t Measure_HAL(void)
{
    uint32_t i;
    uint32_t start;

    __DSB();
    __ISB();
    start = DWT->CYCCNT;
    for (i = 0U; i < BENCH_PAIRS; ++i)
    {
        HAL_GPIO_WritePin(BENCH_GPIO_PORT, BENCH_GPIO_PIN, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(BENCH_GPIO_PORT, BENCH_GPIO_PIN, GPIO_PIN_SET);
    }
    __DSB();
    return DWT->CYCCNT - start;
}

static uint32_t Measure_BSRR(void)
{
    uint32_t i;
    uint32_t start;

    __DSB();
    __ISB();
    start = DWT->CYCCNT;
    for (i = 0U; i < BENCH_PAIRS; ++i)
    {
        BENCH_GPIO_PORT->BSRR = (uint32_t)BENCH_GPIO_PIN << 16U;
        BENCH_GPIO_PORT->BSRR = (uint32_t)BENCH_GPIO_PIN;
    }
    __DSB();
    return DWT->CYCCNT - start;
}

int main(void)
{
    volatile uint32_t local_var = 100U;
    uint32_t trial;
    uint32_t saved_primask;

    /* Keep the reset-time HSI system clock for both build targets. */
    SystemCoreClockUpdate();
    if (HAL_Init() != HAL_OK)
    {
        Error_Handler();
    }
    BenchmarkGPIO_Init();

    addresses[0] = (uintptr_t)&g_data;
    addresses[1] = (uintptr_t)&g_bss;
    addresses[2] = (uintptr_t)&g_const;
    addresses[3] = (uintptr_t)&local_var;

    bench_clock_hz = SystemCoreClock;
    bench_ok = DWT_Init();
    if (bench_ok != 0U)
    {
        for (trial = 0U; trial < BENCH_TRIALS; ++trial)
        {
            saved_primask = __get_PRIMASK();
            __disable_irq();

            /* Alternate the order while keeping the workload identical. */
            if ((trial & 1U) == 0U)
            {
                cycles_hal[trial] = Measure_HAL();
                cycles_reg[trial] = Measure_BSRR();
            }
            else
            {
                cycles_reg[trial] = Measure_BSRR();
                cycles_hal[trial] = Measure_HAL();
            }

            __set_PRIMASK(saved_primask);
        }
    }

    /* Break here after the measurements and inspect Watch. */
    __NOP();
    while (1)
    {
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
