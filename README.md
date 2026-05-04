# I2C/SPI SSD1306/SH1106 OLED display driver ported to HAL2 [STM32C562RE]

![STM32/MX2/HAL2 SSD1306 project](/Assets/Images/ssd1306_mx2_project.JPG)

Just a quick exercice for my Students regarding porting libraries from HAL to HAL2.

![STM32/MX2/HAL2 SSD1306 in action](/Assets/Images/ssd1306_i2c_spi_in_action.jpg)

| HAL                              | HAL2                        |
|:--------------------------------:|:---------------------------:|
| &hi2c1                           | mx_i2c1_i2c_gethandle()[^1] |
| &hspi3                           | mx_spi3_gethandle()[^1]     |
| &hrng                            | mx_rng_gethandle()          |
| HAL_I2C_MemWrite()               | HAL_I2C_MASTER_MemWrite()   |
| HAL_GPIO_EXTI_Callback()         | HAL_EXTI_TriggerCallback()  |
| HAL_GPIO_EXTI_Rising_Callback()  | HAL_EXTI_TriggerCallback()  |
| HAL_GPIO_EXTI_Falling_Callback() | HAL_EXTI_TriggerCallback()  |

[^1]: Naming inconsistency?

# Missing files?
Don't worry. Just open the .ioc2 file in STM32CubeMX2 and hit the yellow button to generate the IDE project. Then open the project in STM32CubeIDE for Visual Studio Code and build it.

# Ported library
* [stm32-ssd1306](https://github.com/afiskon/stm32-ssd1306) (Aleksander Alekseev, afiskon)

# Code inspirations
* [the_game_of_life](https://github.com/tfx2001/the_game_of_life) (tfx2001)
* [Conway's Game of Life](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life) (Wikipedia)
* [Adventures in abstraction with Rust's embedded-hal](https://fdi.sk/posts/embedded-life/) (Simeon Miteff)
* [Conway's Game of Life in Verilog and C++](https://fdi.sk/posts/life/) (Simeon Miteff)

![STM32/MX2/HAL2 SSD1306 Geme of Life](/Assets/Images/ssd1306_game_of_life.jpg)

# Call to action
Create your own [home laboratory/workshop/garage](http://ufnalski.edu.pl/control_engineering_for_hobbyists/2025_dzien_popularyzacji_matematyki/Dzien_Popularyzacji_Matematyki_2025.pdf)! Get inspired by [ControllersTech](https://www.youtube.com/@ControllersTech), [DroneBot Workshop](https://www.youtube.com/@Dronebotworkshop), [Andreas Spiess](https://www.youtube.com/@AndreasSpiess), [GreatScott!](https://www.youtube.com/@greatscottlab), [bitluni's lab](https://www.youtube.com/@bitluni), [ElectroBOOM](https://www.youtube.com/@ElectroBOOM), [Phil's Lab](https://www.youtube.com/@PhilsLab), [atomic14](https://www.youtube.com/@atomic14), [That Project](https://www.youtube.com/@ThatProject), [Paul McWhorter](https://www.youtube.com/@paulmcwhorter), [Max Imagination](https://www.youtube.com/@MaxImagination), [Nikodem Bartnik](https://www.youtube.com/@nikodembartnik), [Stuff Made Here](https://www.youtube.com/@StuffMadeHere), [Mario's Ideas](https://www.youtube.com/@marios_ideas), [Aaed Musa](https://www.aaedmusa.com/), [Haase Industries](https://www.youtube.com/@h1tec), and many other professional hobbyists sharing their awesome projects and tutorials! Shout-out/kudos to all of them! Promote [README-driven learning](http://ufnalski.edu.pl/proceedings/sene2025/Ufnalski_PE_formatted_SENE_2025.pdf).

> [!WARNING]
> STM32C5 series - do try it at home :grey_exclamation:

220+ challenges to start from: [Control Engineering for Hobbyists at the Warsaw University of Technology](http://ufnalski.edu.pl/control_engineering_for_hobbyists/Control_Engineering_for_Hobbyists_list_of_challenges.pdf).

Stay tuned!

0xBU
