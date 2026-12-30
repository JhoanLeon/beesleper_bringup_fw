/**
  ******************************************************************************
  * @file    bsp.h
  * @author  Jhoan Leon
  * @brief   This file contains all the Hardware abstraction interface for app modules.
  ******************************************************************************
  */ 

/* Define to prevent recursive inclusion -------------------------------------*/

#ifndef BSP_H
#define BSP_H

/* Includes ------------------------------------------------------------------*/

#include <stdint.h>
#include <stdbool.h>

/* Exported types ------------------------------------------------------------*/

/* System timebase */
typedef uint32_t system_ticks_t;

/* BSP status */
typedef enum
{
    BSP_STATUS_OK = 0U,
    BSP_STATUS_BUSY,
    BSP_STATUS_PENDING,
    BSP_STATUS_ERROR,
    BSP_STATUS_TIMEOUT
} bsp_status_t;

/* Pump values */
typedef enum
{
    PUMP_OFF = 0U,
    PUMP_FORWARD,
    PUMP_REVERSE

} pump_direction_t;

/* User LED values */
typedef enum
{
    USER_LED_OFF = 0U,
    USER_LED_RED,
    USER_LED_GREEN,
    USER_LED_BLUE

} user_led_color_t;

/* Hardware configurations */
typedef struct
{
    uint32_t divider_top_resistance_ohms;
    uint32_t divider_bottom_resistance_ohms;

} bsp_battery_voltage_hw_config_t;

typedef struct
{
    /* NTC voltage divider */
    uint32_t series_resistance_ohms;
    const uint16_t *ntc_resistance_table_ohms;
    uint8_t ntc_resistance_table_size;

    /* ADC input voltage divider */
    uint32_t divider_top_resistance_ohms;
    uint32_t divider_bottom_resistance_ohms;

} bsp_battery_temperature_hw_config_t;

typedef struct
{
    uint16_t voltage_referece_mv;   
    uint32_t series_resistance_ohms;
    const uint16_t *ntc_resistance_table_ohms;
    uint8_t ntc_resistance_table_size;

} bsp_heater_temperature_hw_config_t;

typedef struct
{
    uint32_t current_sense_resistance_ohms;
    uint32_t current_sense_ratio;

} bsp_heater_current_hw_config_t;

/* Exported constants --------------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/* Init */
void bsp_init(void);

/* System time */
system_ticks_t bsp_get_system_ticks(void);

/* RGB indicator */
void bsp_set_user_led(user_led_color_t color);

/* Trigger */
bool bsp_get_trigger_state(void);

/* Heater */
void bsp_turn_on_heater(void);
void bsp_turn_off_heater(void);
void bsp_set_heater_duty_cycle(uint8_t duty_percent);

/* Pump */
void bsp_turn_off_pump(void);
void bsp_set_pump(pump_direction_t direction, uint8_t duty_percent);

/* Sensors */
/* Battery voltage sensor */
bsp_status_t bsp_request_battery_voltage_sensor_measurement(void);
bsp_status_t bsp_get_battery_voltage_sensor_measurement(uint16_t *voltage_mv);

/* Battery temperature sensor */
bsp_status_t bsp_request_battery_temperature_sensor_measurement(void);
bsp_status_t bsp_get_battery_temperature_sensor_measurement(uint16_t *voltage_mv);

/* Heater temperature sensor */
bsp_status_t bsp_request_heater_temperature_sensor_measurement(void);
bsp_status_t bsp_get_heater_temperature_sensor_measurement(uint16_t *voltage_mv);

/* Heater current sensor */
bsp_status_t bsp_request_heater_current_sensor_measurement(void);
bsp_status_t bsp_get_heater_current_sensor_measurement(uint16_t *voltage_mv);

/* Hardware configurations */
const bsp_battery_voltage_hw_config_t *bsp_get_battery_voltage_hw_config(void);

const bsp_battery_temperature_hw_config_t *bsp_get_battery_temperature_hw_config(void);

const bsp_heater_temperature_hw_config_t *bsp_get_heater_temperature_hw_config(void);

const bsp_heater_current_hw_config_t *bsp_get_heater_current_hw_config(void);

/* Private types -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

#endif /* BSP_H */