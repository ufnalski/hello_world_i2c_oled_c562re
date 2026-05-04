/*
 * game_of_life.h
 *
 *  Created on: Jul 10, 2022
 *      Author: user
 *
 *  Based on https://github.com/tfx2001/the_game_of_life. Thank you, tfx2001!
 *
 */

#ifndef INC_GAME_OF_LIFE_H_
#define INC_GAME_OF_LIFE_H_

#define GRID_COUNT_X  64
#define GRID_COUNT_Y  128
#define POPULATION_DENSITY 3  // 1 -> 50%, 2 -> 25%, 3 -> 12.5%, 4 -> you probably know the drill by now :)

#include "main.h"

extern uint32_t SoftTimerPopulation;

void grid_repaint_all(void);
void grid_repaint_the_difference(void);
uint8_t grid_get_around_alive(uint16_t x, uint16_t y);
void generate_random_population(void);
void generate_next_population(void);

#endif /* INC_GAME_OF_LIFE_H_ */
