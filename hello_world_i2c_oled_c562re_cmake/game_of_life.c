/*
 * game_of_life.c
 *
 *  Created on: Jul 10, 2022
 *      Author: user
 *
 *  Based on https://github.com/tfx2001/the_game_of_life. Thank you, tfx2001!
 *
 */

#include "game_of_life.h"
#include "main.h"
#include "mx_rng.h"
#include "ssd1306_mx2.h"

uint8_t grid_data1[GRID_COUNT_X * GRID_COUNT_Y];
uint8_t grid_data2[GRID_COUNT_X * GRID_COUNT_Y];
uint8_t *grid_data = grid_data1;
uint8_t *grid_data_next = grid_data2;
uint32_t random_32_bit;

void grid_repaint_all(void) {
  ssd1306_Fill(Black);
  for (uint16_t i = 0; i < GRID_COUNT_Y; i++) {
    for (uint16_t j = 0; j < GRID_COUNT_X; j++) {
      if (grid_data[i * GRID_COUNT_X + j]) {
        ssd1306_DrawPixel(i, j, White);
      } else {
        ssd1306_DrawPixel(i, j, Black);
      }
    }
  }
  ssd1306_UpdateScreen();
}

void grid_repaint_the_difference(void) {
  for (uint16_t i = 0; i < GRID_COUNT_Y; i++) {
    for (uint16_t j = 0; j < GRID_COUNT_X; j++) {
      if (grid_data[i * GRID_COUNT_X + j] &&
          !grid_data_next[i * GRID_COUNT_X + j]) {
        ssd1306_DrawPixel(i, j, White);
      } else if (!grid_data[i * GRID_COUNT_X + j] &&
                 grid_data_next[i * GRID_COUNT_X + j]) {
        ssd1306_DrawPixel(i, j, Black);
      } else {
        __NOP();
      }
    }
  }
  ssd1306_UpdateScreen();
}

uint8_t grid_get_around_alive(uint16_t x, uint16_t y) {
  uint8_t cnt = 0, calc_x, calc_y;
  for (int16_t i = y - 1; i <= y + 1; i++) {
    for (int16_t j = x - 1; j <= x + 1; j++) {
      /* Cross-border processing */
      calc_y = i < 0 ? i + GRID_COUNT_Y : i % GRID_COUNT_Y;
      calc_x = j < 0 ? j + GRID_COUNT_X : j % GRID_COUNT_X;
      /* Count surviving cells */
      if (calc_x == x && calc_y == y)
        continue;
      cnt = grid_data[calc_y * GRID_COUNT_X + calc_x] ? cnt + 1 : cnt;
    }
  }
  return cnt;
}

void generate_random_population(void) {
  hal_rng_handle_t *hrng = mx_rng_gethandle();
  for (uint16_t i = 0; i < GRID_COUNT_Y; i++) {
    for (uint16_t j = 0; j < GRID_COUNT_X; j++) {
      HAL_RNG_GenerateRandomNumber(hrng, &random_32_bit, 1, 10);
      if (random_32_bit < (0xFFFFFFFF >> POPULATION_DENSITY)) {
        grid_data[i * GRID_COUNT_X + j] = 1;
      } else {
        grid_data[i * GRID_COUNT_X + j] = 0;
      }
    }
  }
  SoftTimerPopulation = HAL_GetTick();
}

void generate_next_population(void) {
  uint8_t temp_alive;

  for (uint16_t i = 0; i < GRID_COUNT_Y; i++) {
    for (uint16_t j = 0; j < GRID_COUNT_X; j++) {
      temp_alive = grid_get_around_alive(j, i);
      /* Alive */
      if (grid_data[i * GRID_COUNT_X + j]) {
        switch (temp_alive) {
        /* too few */
        case 0:
        case 1:
          grid_data_next[i * GRID_COUNT_X + j] = 0;
          break;
          /* suitable */
        case 2:
        case 3:
          grid_data_next[i * GRID_COUNT_X + j] = 1;
          break;
          /* too many */
        default:
          grid_data_next[i * GRID_COUNT_X + j] = 0;
        }
      }
      /* Dead */
      else {
        if (temp_alive == 3) {
          grid_data_next[i * GRID_COUNT_X + j] = 1;
        } else {
          grid_data_next[i * GRID_COUNT_X + j] = 0;
        }
      }
    }
  }

  /* Swap pointer */
  uint8_t *temp_pointer = grid_data;
  grid_data = grid_data_next;
  grid_data_next = temp_pointer;
}
