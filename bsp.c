/**
  ******************************************************************************
  * @file    bsp.c
  * @author  Jhoan Leon
  * @brief   BSP module.
  *          This is the hardware dependent layer of the application.
  *
  ******************************************************************************
  */ 

/* Includes ------------------------------------------------------------------*/

#include "bsp.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stddef.h>

/* Private typedef -----------------------------------------------------------*/

typedef enum
{
    ADC_CHANNEL_BATTERY_VOLTAGE = ADC_MUXPOS_AIN0_gc,
    ADC_CHANNEL_BATTERY_TEMPERATURE = ADC_MUXPOS_AIN1_gc,
    ADC_CHANNEL_HEATER_TEMPERATURE = ADC_MUXPOS_AIN2_gc,
    ADC_CHANNEL_HEATER_CURRENT = ADC_MUXPOS_AIN3_gc

} adc_channel_t;

/* Private define ------------------------------------------------------------*/

/* Main clock configuration */
#define BSP_CLK_PER_HZ           (20000000UL) // core clock = peripheral clock

/* GPIO definitions */
#define LEDR_PIN (PIN1_bm)
#define LEDG_PIN (PIN2_bm)
#define LEDB_PIN (PIN3_bm)

#define HEATER_PIN (PIN0_bm)

#define PUMP1_PIN (PIN1_bm)
#define PUMP2_PIN (PIN2_bm)

#define TRIGGER_PIN (PIN3_bm)

#define BATTERY_VOLTAGE_PIN (PIN4_bm)
#define BATTERY_TEMPERATURE_PIN (PIN5_bm)
#define HEATER_TEMPERATURE_PIN (PIN6_bm)
#define HEATER_CURRENT_PIN (PIN7_bm)

/* ADC configuration */
#define ADC_REFERENCE_VOLTAGE_MV    (5071U) // VDD power regulator theoretical value
#define ADC_MAX_RESULT              (1023U) // 10-bit resolution

/* PWM configuration */
#define TCA_PWM_FREQUENCY_HZ           (100UL)
#define TCA_PWM_PRESCALER              (64UL)

#define TCA_PWM_PERIOD_TICKS           \
    ((BSP_CLK_PER_HZ + ((TCA_PWM_FREQUENCY_HZ * TCA_PWM_PRESCALER) / 2UL)) \
    / (TCA_PWM_FREQUENCY_HZ * TCA_PWM_PRESCALER))

#define TCA_PWM_PERIOD_VALUE           (TCA_PWM_PERIOD_TICKS - 1UL)

#define TCA_PWM_MAX_DUTY_PERCENT       (100U)

/* Private macros ------------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

static const uint16_t ntc_resistance_table_ohms[41] = { // table from 0°C in steps of 5°C
    31770U, 24940U, 19680U, 15620U, 12470U,
    10000U, 8037U, 6506U, 5301U, 4348U, 3588U,
     2978U, 2486U, 2086U, 1760U, 1492U, 1270U,
     1087U,  934U,  805U,  698U,  606U,  529U,
      463U,  407U,  359U,  317U,  281U,  250U,
      223U,  200U,  179U,  161U,  145U,  131U,
      119U,  108U,   98U,   89U,   81U,   74U
};

static const uint16_t ntc_10k_3950K_resistance_table_ohms[41] = { // table from 0°C in steps of 5°C
    31770U, 24940U, 19680U, 15620U, 12470U,
    10000U, 8064U, 6538U, 5327U, 4363U, 3592U,
     2972U, 2472U, 2066U, 1735U, 1465U, 1243U,
     1059U,  908U,  782U,  674U,  586U,  508U,
      441U,  384U,  334U,  292U,  257U,  226U,
      199U,  177U,  158U,  141U,  127U,  114U,
      103U,  93U,   84U,   76U,   69U,   62U
};

/* Private variables ---------------------------------------------------------*/

static volatile system_ticks_t system_ticks = 0U;

static bsp_battery_voltage_hw_config_t battery_voltage_sensor =
{
    .divider_top_resistance_ohms = 10000U,
    .divider_bottom_resistance_ohms = 2400U
};

static bsp_battery_temperature_hw_config_t battery_temperature_sensor =
{
    .series_resistance_ohms = 10000U,
    .ntc_resistance_table_ohms = ntc_resistance_table_ohms,
    .ntc_resistance_table_size = 41U,

    .divider_top_resistance_ohms = 10000U,
    .divider_bottom_resistance_ohms = 2400u
};

static bsp_heater_temperature_hw_config_t heater_temperature_sensor =
{
    .voltage_referece_mv = ADC_REFERENCE_VOLTAGE_MV,
    .series_resistance_ohms = 10000U,
    .ntc_resistance_table_ohms = ntc_10k_3950K_resistance_table_ohms,
    .ntc_resistance_table_size = 41U
};

static bsp_heater_current_hw_config_t heater_current_sensor =
{
    .current_sense_resistance_ohms = 1000U,
    .current_sense_ratio = 10000U // according to BTS6133DAUMA1 datasheet
};

static bool adc_conversion_in_progress = false;

/* Private function prototypes -----------------------------------------------*/

/* Clock */
static void clock_init(void);

/* GPIO */
static void gpio_init(void);

/* ADC */
static void adc_init(void);
static bsp_status_t adc_start_conversion(adc_channel_t channel);
static bool adc_is_conversion_complete(void);
static uint16_t adc_get_conversion_result(void);
static uint16_t adc_convert_to_voltage_mv(uint16_t adc_result);

/* Timer */
static void timer_init(void);

/* RTC */
static void rtc_init(void);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  function description   
  * @retval return value
  */
static void clock_init(void)
{
    // Assuming default after reset clock config: FUSES.OSCCFG = FREQSEL_20MHZ_gc

    /* Select the internal 20/16 MHz oscillator */
    _PROTECTED_WRITE(CLKCTRL.MCLKCTRLA, CLKCTRL_CLKSEL_OSC20M_gc);

    /* Wait for the clock source switch to complete */
    while ((CLKCTRL.MCLKSTATUS & CLKCTRL_SOSC_bm) != 0U)
    {
    }

    /* Disable the main clock prescaler: CLK_CPU = CLK_PER = 20/16 MHz */
    _PROTECTED_WRITE(CLKCTRL.MCLKCTRLB, 0U);
}

static void gpio_init(void)
{
    // Configure User LED outputs
    PORTA.DIRSET = LEDR_PIN;
    PORTA.OUTCLR = LEDR_PIN; // start in off

    PORTA.DIRSET = LEDG_PIN;
    PORTA.OUTCLR = LEDG_PIN; // start in off

    PORTA.DIRSET = LEDB_PIN;
    PORTA.OUTCLR = LEDB_PIN; // start in off

    // Configure Heater output
    PORTB.DIRSET = HEATER_PIN;
    PORTB.OUTCLR = HEATER_PIN; // start in off

    // Configure Pump outputs
    PORTB.DIRSET = PUMP1_PIN;
    PORTB.OUTCLR = PUMP1_PIN; // start in off

    PORTB.DIRSET = PUMP2_PIN;
    PORTB.OUTCLR = PUMP2_PIN; // start in off

    // Configure trigger input
    PORTB.DIRCLR = PIN3_bm;

    // Configure analog inputs
    PORTA.DIRCLR = BATTERY_VOLTAGE_PIN; // AIN0
    PORTA.DIRCLR = BATTERY_TEMPERATURE_PIN; // AIN1
    PORTA.DIRCLR = HEATER_TEMPERATURE_PIN; // AIN2
    PORTA.DIRCLR = HEATER_CURRENT_PIN; // AIN3

    // Disable digital input buffers for analog operation
    PORTA.PIN4CTRL = PORT_ISC_INPUT_DISABLE_gc;
    PORTA.PIN5CTRL = PORT_ISC_INPUT_DISABLE_gc;
    PORTA.PIN6CTRL = PORT_ISC_INPUT_DISABLE_gc;
    PORTA.PIN7CTRL = PORT_ISC_INPUT_DISABLE_gc;

    return;
}

static void adc_init(void)
{
    /* Configure ADC clock, reference and sampling capacitance */
    ADC1.CTRLC = ADC_REFSEL_VDDREF_gc
               | ADC_PRESC_DIV16_gc // CLK_PER / 16 = 1.25MHz (if CLK_PER = 20MHz)
               | ADC_SAMPCAP_bm;

    /* Configure single-sample accumulation */
    ADC1.CTRLB = ADC_SAMPNUM_ACC1_gc;

    /* Configure initial input channel */
    ADC1.MUXPOS = ADC_CHANNEL_BATTERY_VOLTAGE;

    /* Enable ADC in 10-bit resolution mode */
    ADC1.CTRLA = ADC_ENABLE_bm;

    adc_conversion_in_progress = false;
}

static bsp_status_t adc_start_conversion(adc_channel_t channel)
{
    if (adc_conversion_in_progress)
    {
        return BSP_STATUS_BUSY;
    }

    /* Validate ADC channel */
    switch (channel)
    {
        case ADC_CHANNEL_BATTERY_VOLTAGE:
        case ADC_CHANNEL_BATTERY_TEMPERATURE:
        case ADC_CHANNEL_HEATER_TEMPERATURE:
        case ADC_CHANNEL_HEATER_CURRENT:
            break;

        default:
            return BSP_STATUS_ERROR;
    }

    /* Select input channel */
    ADC1.MUXPOS = (uint8_t)channel;

    /* Start single conversion */
    ADC1.COMMAND = ADC_STCONV_bm;

    adc_conversion_in_progress = true;

    return BSP_STATUS_OK;
}

static bool adc_is_conversion_complete(void)
{
    return ((ADC1.INTFLAGS & ADC_RESRDY_bm) != 0U); // the hardware sets RESRDY when the conversion finishes
}

static uint16_t adc_get_conversion_result(void)
{
    uint16_t result;

    /* Reading RES clears the RESRDY flag */
    result = ADC1.RES;

    adc_conversion_in_progress = false;

    return result;
}

static uint16_t adc_convert_to_voltage_mv(uint16_t adc_result)
{
    uint32_t voltage_mv;

    voltage_mv = ((uint32_t)adc_result * ADC_REFERENCE_VOLTAGE_MV) / ADC_MAX_RESULT;

    return (uint16_t)voltage_mv;
}

static void timer_init(void)
{
    /* Ensure timer is disabled during configuration */
    TCA0.SINGLE.CTRLA = 0U;

    /* Assuming HEATER and PUMP pins already configured as outputs */

    /* Configure timer TCA0 in single-slope PWM mode */
    TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_SINGLESLOPE_gc
                      | TCA_SINGLE_CMP0EN_bm
                      | TCA_SINGLE_CMP1EN_bm
                      | TCA_SINGLE_CMP2EN_bm;

    /* Configure PWM period */
    TCA0.SINGLE.PER = (uint16_t)TCA_PWM_PERIOD_VALUE;

    /* Initialize counter */
    TCA0.SINGLE.CNT = 0U;

    /* Initialize all compare channels to 0% duty cycle */
    TCA0.SINGLE.CMP0 = 0U;
    TCA0.SINGLE.CMP1 = 0U;
    TCA0.SINGLE.CMP2 = 0U;

    /* Disable all TCA interrupts */
    TCA0.SINGLE.INTCTRL = 0U;

    /* Start TCA0 with prescaler DIV64 */
    TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV64_gc // CLK_PER / 64
                      | TCA_SINGLE_ENABLE_bm;
}

static void rtc_init(void)
{
    /* Wait for any previous RTC synchronization to finish */
    while (RTC.STATUS != 0U)
    {
    }

    while (RTC.PITSTATUS != 0U)
    {
    }

    /* Disable RTC counter and PIT */
    RTC.CTRLA = 0U;
    RTC.PITINTCTRL = 0U;
    RTC.PITCTRLA = 0U;

    /* Wait for synchronization */
    while (RTC.STATUS != 0U)
    {
    }

    while (RTC.PITSTATUS != 0U)
    {
    }

    /* Select internal 32.768 kHz oscillator */
    RTC.CLKSEL = RTC_CLKSEL_INT32K_gc;

    /* Clear any pending PIT interrupt flag */
    RTC.PITINTFLAGS = RTC_PI_bm;

    /* Initialize system tick counter */
    system_ticks = 0U;

    /* Enable PIT interrupt */
    RTC.PITINTCTRL = RTC_PI_bm;

    /* Configure PIT for 32 RTC clock cycles and enable it */
    RTC.PITCTRLA = RTC_PERIOD_CYC32_gc | RTC_PITEN_bm;

    /* Wait for synchronization to finish */
    while (RTC.PITSTATUS != 0U)
    {
    }
}

ISR(RTC_PIT_vect)
{
    system_ticks++;

    /* Clear PIT interrupt flag */
    RTC.PITINTFLAGS = RTC_PI_bm;
}

void bsp_init(void)
{
    /* Disable global interrupts during initialization */
    cli();

    /* Initialize system tick counter */
    system_ticks = 0U;

    /* Configure MCU clock */
    clock_init();

    /* Initialize GPIO */
    gpio_init();

    /* Initialize ADC */
    adc_init();

    /* Initialize PWM timer */
    timer_init();

    /* Initialize system timebase */
    rtc_init();

    /* Enable global interrupts */
    sei();
}

system_ticks_t bsp_get_system_ticks(void)
{
    system_ticks_t ticks;
    uint8_t interrupt_state;

    /* Preserve current interrupt state */
    interrupt_state = SREG;

    /* Protect 32-bit read on 8-bit MCU */
    cli();

    ticks = system_ticks;

    /* Restore previous interrupt state */
    SREG = interrupt_state;

    return ticks;
}

void bsp_set_user_led(user_led_color_t color)
{
    if (color == USER_LED_RED)
    {
        PORTA.OUTCLR = LEDG_PIN;
        PORTA.OUTCLR = LEDB_PIN;
        PORTA.OUTSET = LEDR_PIN;
    }
    else if (color == USER_LED_GREEN)
    {
        PORTA.OUTCLR = LEDR_PIN;
        PORTA.OUTCLR = LEDB_PIN;
        PORTA.OUTSET = LEDG_PIN;
    }
    else if (color == USER_LED_BLUE)
    {
        PORTA.OUTCLR = LEDR_PIN;
        PORTA.OUTCLR = LEDG_PIN;
        PORTA.OUTSET = LEDB_PIN;
    }
    else // USER_LED_OFF
    {
        PORTA.OUTCLR = LEDR_PIN;
        PORTA.OUTCLR = LEDG_PIN;
        PORTA.OUTCLR = LEDB_PIN; 
    }
}

bool bsp_get_trigger_state(void)
{
    return (PORTB.IN & TRIGGER_PIN) != 0U;
}

void bsp_turn_on_heater(void)
{
    bsp_set_heater_duty_cycle(100U);
}

void bsp_turn_off_heater(void)
{
    bsp_set_heater_duty_cycle(0U);
}

void bsp_set_heater_duty_cycle(uint8_t duty_percent)
{
    uint32_t compare_value;

    /* Limit duty cycle to 100% */
    if (duty_percent > TCA_PWM_MAX_DUTY_PERCENT)
    {
        duty_percent = TCA_PWM_MAX_DUTY_PERCENT;
    }

    /* Calculate compare value */
    compare_value = (TCA_PWM_PERIOD_TICKS * duty_percent) / 100U;

    /* Update compare register buffer */
    TCA0.SINGLE.CMP0BUF = (uint16_t)compare_value;
}

void bsp_turn_off_pump(void)
{
    bsp_set_pump(PUMP_OFF, 0U);
}

void bsp_set_pump(pump_direction_t direction, uint8_t duty_percent)
{
    uint32_t compare_value;

    /* Limit duty cycle to 100% */
    if (duty_percent > TCA_PWM_MAX_DUTY_PERCENT)
    {
        duty_percent = TCA_PWM_MAX_DUTY_PERCENT;
    }

    /* Calculate compare value */
    compare_value = (TCA_PWM_PERIOD_TICKS * duty_percent) / 100U;

    switch (direction)
    {
        case PUMP_FORWARD:
        {
            TCA0.SINGLE.CMP1BUF = (uint16_t)compare_value;
            TCA0.SINGLE.CMP2BUF = 0U;
            break;
        }
        case PUMP_REVERSE:
        {
            TCA0.SINGLE.CMP1BUF = 0U;
            TCA0.SINGLE.CMP2BUF = (uint16_t)compare_value;
            break;
        }
        default:
        {
            TCA0.SINGLE.CMP1BUF = 0U;
            TCA0.SINGLE.CMP2BUF = 0U;
            break;
        }
    }
}

bsp_status_t bsp_request_battery_voltage_sensor_measurement(void)
{
    return adc_start_conversion(ADC_CHANNEL_BATTERY_VOLTAGE);
}

bsp_status_t bsp_get_battery_voltage_sensor_measurement(uint16_t *voltage_mv)
{
    uint16_t adc_result;

    if (voltage_mv == NULL)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_conversion_in_progress)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_is_conversion_complete())
    {
        return BSP_STATUS_PENDING;
    }

    adc_result = adc_get_conversion_result();

    *voltage_mv = adc_convert_to_voltage_mv(adc_result);

    return BSP_STATUS_OK;
}

bsp_status_t bsp_request_battery_temperature_sensor_measurement(void)
{
    return adc_start_conversion(ADC_CHANNEL_BATTERY_TEMPERATURE);
}

bsp_status_t bsp_get_battery_temperature_sensor_measurement(uint16_t *voltage_mv)
{
    uint16_t adc_result;

    if (voltage_mv == NULL)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_conversion_in_progress)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_is_conversion_complete())
    {
        return BSP_STATUS_PENDING;
    }

    adc_result = adc_get_conversion_result();

    *voltage_mv = adc_convert_to_voltage_mv(adc_result);

    return BSP_STATUS_OK;
}

bsp_status_t bsp_request_heater_temperature_sensor_measurement(void)
{
    return adc_start_conversion(ADC_CHANNEL_HEATER_TEMPERATURE);
}

bsp_status_t bsp_get_heater_temperature_sensor_measurement(uint16_t *voltage_mv)
{   
    uint16_t adc_result;

    if (voltage_mv == NULL)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_conversion_in_progress)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_is_conversion_complete())
    {
        return BSP_STATUS_PENDING;
    }

    adc_result = adc_get_conversion_result();

    *voltage_mv = adc_convert_to_voltage_mv(adc_result);

    return BSP_STATUS_OK;
}

bsp_status_t bsp_request_heater_current_sensor_measurement(void)
{
    return adc_start_conversion(ADC_CHANNEL_HEATER_CURRENT);
}

bsp_status_t bsp_get_heater_current_sensor_measurement(uint16_t *voltage_mv)
{
    uint16_t adc_result;

    if (voltage_mv == NULL)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_conversion_in_progress)
    {
        return BSP_STATUS_ERROR;
    }

    if (!adc_is_conversion_complete())
    {
        return BSP_STATUS_PENDING;
    }

    adc_result = adc_get_conversion_result();

    *voltage_mv = adc_convert_to_voltage_mv(adc_result);

    return BSP_STATUS_OK;
}

const bsp_battery_voltage_hw_config_t *bsp_get_battery_voltage_hw_config(void)
{
    return &battery_voltage_sensor;
}

const bsp_battery_temperature_hw_config_t *bsp_get_battery_temperature_hw_config(void)
{
    return &battery_temperature_sensor;
}

const bsp_heater_temperature_hw_config_t *bsp_get_heater_temperature_hw_config(void)
{
    return &heater_temperature_sensor;
}

const bsp_heater_current_hw_config_t *bsp_get_heater_current_hw_config(void)
{
    return &heater_current_sensor;
}