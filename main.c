/**
  ******************************************************************************
  * @file    main.c
  * @author  Jhoan Leon
  * @brief   Program orchestrator.
  *
  ******************************************************************************
  */ 

/* Includes ------------------------------------------------------------------*/

#include "bsp.h"

#include <stdint.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

#define HEATER_TEMPERATURE_SETPOINT 200U // setpoint °C

#define PROPORTIONAL_CONSTANT 50U // 0-100

/* Private macros ------------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

bool toggle = false;
uint8_t led = 1;

bsp_status_t adc_status;

uint16_t battery_voltage_voltage_mv;

uint16_t battery_temperature_voltage_mv;

static const bsp_heater_temperature_hw_config_t *sensor_config;

uint16_t heater_temperature_voltage_mv;
uint16_t heater_temperature_c;

uint8_t heater_duty_cycle;

uint16_t heater_temperature_setpoint_c = 180; // start in 180°C and go to 200°C

uint16_t heater_current_voltage_mv;

uint32_t current_system_ticks = 0;

/* Private function prototypes -----------------------------------------------*/

uint16_t voltage_to_temperature(const bsp_heater_temperature_hw_config_t *sensor_config, uint16_t ntc_voltage_mv);

uint8_t calculate_heater_duty_cycle(uint16_t current_temp, uint16_t setpoint, uint8_t kp);

void control_on_off(uint16_t current_temperature);

/* Private functions ---------------------------------------------------------*/

uint16_t voltage_to_temperature(const bsp_heater_temperature_hw_config_t *sensor_config, uint16_t ntc_voltage_mv)
{
    if (ntc_voltage_mv == 0U) // NTC unconnected
    {
        return 1000U;
    }

    // NTC voltage divider
    uint32_t ntc_resistor = sensor_config->series_resistance_ohms * (sensor_config->voltage_referece_mv - ntc_voltage_mv);
    ntc_resistor = ntc_resistor + ntc_voltage_mv / 2; // for round to nearest
    ntc_resistor = ntc_resistor / ntc_voltage_mv;

    // NTC resistor to temp
    uint16_t temperature = 0U;

    for (uint8_t i = 0; i < sensor_config->ntc_resistance_table_size - 1; i++)
    {
        if ((sensor_config->ntc_resistance_table_ohms[i] >= ntc_resistor) && ((ntc_resistor >= sensor_config->ntc_resistance_table_ohms[i + 1U]) || (i == sensor_config->ntc_resistance_table_size - 2U)))
        {
            uint16_t init_temperature = (uint16_t)(0U + 5U * i); // table starts from 0°C
            temperature = (sensor_config->ntc_resistance_table_ohms[i] - ntc_resistor) * 5U;
            temperature = temperature + (sensor_config->ntc_resistance_table_ohms[i] - sensor_config->ntc_resistance_table_ohms[i+1]) / 2U; // for round to nearest
            temperature = temperature / (sensor_config->ntc_resistance_table_ohms[i] - sensor_config->ntc_resistance_table_ohms[i+1]);
            temperature = init_temperature + temperature;
            break;
        }
    }

    // assign values
    return temperature;
}

// Returns PWM duty cycle from 0 to 100 (%)
// kp should be between 0-100
uint8_t calculate_heater_duty_cycle(uint16_t current_temp, uint16_t setpoint, uint8_t kp)
{
    // 0. If at or above setpoint, immediately return 0% duty cycle
    if (current_temp >= setpoint)
    {
        return 0;
    }

    // 1. Calculate how far we are below the target
    uint16_t error = setpoint - current_temp;

    // 2. Multiply error by proportional gain
    uint32_t duty_cycle = kp * error / 100;

    // 3. Clamp output strictly between 20% and 90%
    if (duty_cycle > 90U)
    {
        duty_cycle = 90U;
    }
    else if (duty_cycle < 20U)
    {
        duty_cycle = 20U;
    }
    else
    {
        // leave the calculated value
    }

    return duty_cycle;
}

void control_on_off(uint16_t current_temperature)
{
    if (current_temperature <= HEATER_TEMPERATURE_SETPOINT - 2U) // 2U hysteresis
    {
        bsp_turn_on_heater();
    }
    else if (current_temperature >= HEATER_TEMPERATURE_SETPOINT + 2U)
    {
        bsp_turn_off_heater();
    }
    else
    {
        // keep the last heater state
    }
}

int main(void)
{
    bsp_init();

    sensor_config = bsp_get_heater_temperature_hw_config();

    bsp_set_user_led(USER_LED_RED);
    for (volatile uint32_t i = 0U; i < 50000U; i++)
    {
        // Simple delay
    }
    bsp_set_user_led(USER_LED_GREEN);
    for (volatile uint32_t i = 0U; i < 50000U; i++)
    {
        // Simple delay
    }
    bsp_set_user_led(USER_LED_BLUE);
    for (volatile uint32_t i = 0U; i < 50000U; i++)
    {
        // Simple delay
    }
    bsp_set_user_led(USER_LED_OFF);

    while (1)
    {
        if (bsp_get_trigger_state())
        {
            if (led == 3)
            {
                led = 1;
            }
            else
            {
                led += 1;
            }

            if (heater_temperature_setpoint_c == 200)
            {
                heater_temperature_setpoint_c = 180;
            }
            else
            {
                heater_temperature_setpoint_c += 5;
            }
        }

        if (toggle)
        {
            bsp_set_user_led(led);
            toggle = false;
        }
        else
        {
            bsp_set_user_led(USER_LED_OFF);
            toggle = true;
        }

        adc_status = bsp_request_battery_voltage_sensor_measurement();

        if (adc_status == BSP_STATUS_OK)
        {
            do
            {
                adc_status = bsp_get_battery_voltage_sensor_measurement(&battery_voltage_voltage_mv);
            } while (adc_status != BSP_STATUS_OK);
        }

        adc_status = bsp_request_battery_temperature_sensor_measurement();

        if (adc_status == BSP_STATUS_OK)
        {
            do
            {
                adc_status = bsp_get_battery_temperature_sensor_measurement(&battery_temperature_voltage_mv);
            } while (adc_status != BSP_STATUS_OK);
        }

        adc_status = bsp_request_heater_temperature_sensor_measurement();

        if (adc_status == BSP_STATUS_OK)
        {
            do
            {
                adc_status = bsp_get_heater_temperature_sensor_measurement(&heater_temperature_voltage_mv);
            } while (adc_status != BSP_STATUS_OK);
        }

        adc_status = bsp_request_heater_current_sensor_measurement();

        if (adc_status == BSP_STATUS_OK)
        {
            do
            {
                adc_status = bsp_get_heater_current_sensor_measurement(&heater_current_voltage_mv);
            } while (adc_status != BSP_STATUS_OK);
        }

        heater_temperature_c = voltage_to_temperature(sensor_config, heater_temperature_voltage_mv);

        //control_on_off(heater_temperature_c);

        heater_duty_cycle = calculate_heater_duty_cycle(heater_temperature_c, heater_temperature_setpoint_c, PROPORTIONAL_CONSTANT);
        //bsp_set_heater_duty_cycle(heater_duty_cycle);
        bsp_set_heater_duty_cycle(50U);
        //bsp_turn_on_heater();

        bsp_set_pump(PUMP_FORWARD, 5U);

        current_system_ticks = bsp_get_system_ticks();

        for (volatile uint32_t i = 0U; i < 100000U; i++) // 1s
        {
            // Simple delay
        }
    }

    return 0;
}
