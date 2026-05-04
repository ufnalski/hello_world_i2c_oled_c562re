/**
 ******************************************************************************
 * file           : main.c
 * brief          : Main program body
 *                  Calls target system initialization then loop in main.
 ******************************************************************************
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32c5xx_hal_gpio.h"

#include "game_of_life.h" // based on https://github.com/tfx2001/the_game_of_life
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "ssd1306_mx2.h"
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint32_t SoftTimerPopulation;
/* Private functions prototype -----------------------------------------------*/

/**
 * brief:  The application entry point.
 * retval: none but we specify int to comply with C99 standard
 */
int main(void) {
  /** System Init: this code placed in targets folder initializes your system.
   * It calls the initialization (and sets the initial configuration) of the
   * peripherals. You can use STM32CubeMX to generate and call this code or not
   * in this project. It also contains the HAL initialization and the initial
   * clock configuration.
   */
  if (mx_system_init() != SYSTEM_OK) {
    return (-1);
  } else {
    /*
     * You can start your application code here
     */
    ssd1306_Init();

    ssd1306_Fill(Black);
    ssd1306_SetCursor(20, 8);
    ssd1306_WriteString("ufnalski.edu.pl", Font_6x8, White);
#ifdef SSD1306_USE_I2C
    ssd1306_SetCursor(20, 24);
    ssd1306_WriteString("Hello I2C world!", Font_6x8, White);
#else
    ssd1306_SetCursor(20, 24);
    ssd1306_WriteString("Hello SPI world!", Font_6x8, White);
#endif
    ssd1306_SetCursor(2, 42);
    ssd1306_WriteString("SSD1306 / SH1106 OLED", Font_6x8, White);
    ssd1306_SetCursor(5, 54);
    ssd1306_WriteString("STM32C5 / MX2 / HAL2", Font_6x8, White);
    ssd1306_UpdateScreen();

    HAL_Delay(2000);

    generate_random_population();
    grid_repaint_all();
    SoftTimerPopulation = HAL_GetTick();

    while (1) {

      if ((HAL_GetTick() - SoftTimerPopulation) > 200) {
        SoftTimerPopulation = HAL_GetTick();
        HAL_GPIO_TogglePin(LD1_PORT, LD1_PIN);
        generate_next_population();
        grid_repaint_the_difference();
      }
    }
  }
} /* end main */

void HAL_EXTI_TriggerCallback(hal_exti_handle_t *hexti,
                              hal_exti_trigger_t trigger) {
  if ((hexti->line == HAL_EXTI_LINE_13) &&
      (trigger == HAL_EXTI_TRIGGER_RISING)) {
    generate_random_population();
    grid_repaint_all();
  }
}
