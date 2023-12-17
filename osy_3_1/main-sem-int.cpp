// **************************************************************************
//
//               FreeRTOS demo program for OSY labs
//
// Subject:      Operating Systems
// Author:       Petr Olivka, petr.olivka@vsb.cz, 02/2022
// Organization: Department of Computer Science, FEECS,
//               VSB-Technical University of Ostrava, CZ
//
// File:         Semaphore and interrupt.
//
// **************************************************************************
//
// All mapped LEDs and switches and their PINs and GPIOs:
// See schema in APPS syllabus.
//
// Switches:
// Name		PIN				GPIO
// PTC9		SW_PTC9_PIN		SW_PTC9_GPIO
// PTC10	SW_PTC10_PIN	SW_PTC10_GPIO
// PTC11	SW_PTC11_PIN	SW_PTC11_GPIO
// PTC12	SW_PTC12_PIN	SW_PTC12_GPIO
//
// LEDs:
// Name		PIN				GPIO
// PTA1		LED_PTA1_PIN   LED_PTA1_GPIO
// PTA2		LED_PTA2_PIN   LED_PTA2_GPIO
//
// PTC0		LED_PTC0_PIN   LED_PTC0_GPIO
// PTC1		LED_PTC1_PIN   LED_PTC1_GPIO
// PTC2		LED_PTC2_PIN   LED_PTC2_GPIO
// PTC3		LED_PTC3_PIN   LED_PTC3_GPIO
// PTC4		LED_PTC4_PIN   LED_PTC4_GPIO
// PTC5		LED_PTC5_PIN   LED_PTC5_GPIO
// PTC7		LED_PTC7_PIN   LED_PTC7_GPIO
// PTC8		LED_PTC8_PIN   LED_PTC8_GPIO

// RGB
// PTB2		LED_PTB2_PIN   LED_PTB2_GPIO
// PTB3		LED_PTB3_PIN   LED_PTB3_GPIO
// PTB9		LED_PTB9_PIN   LED_PTB9_GPIO

// PTB10	LED_PTB10_PIN  LED_PTB10_GPIO
// PTB11	LED_PTB11_PIN  LED_PTB11_GPIO
// PTB18	LED_PTB18_PIN  LED_PTB18_GPIO
// PTB19	LED_PTB19_PIN  LED_PTB19_GPIO
// PTB20	LED_PTB20_PIN  LED_PTB20_GPIO
// PTB23	LED_PTB23_PIN  LED_PTB23_GPIO


// FreeRTOS kernel includes.
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "timers.h"

// System includes.
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "MK64F12.h"
#include "fsl_debug_console.h"

// Application includes
#include "gpio_interrupts.h"

// Task priorities.
#define LOW_TASK_PRIORITY 		(configMAX_PRIORITIES - 2)
#define NORMAL_TASK_PRIORITY 	(configMAX_PRIORITIES - 1)
#define HIGH_TASK_PRIORITY 		(configMAX_PRIORITIES)

#define TASK_NAME_RED_LED		"red led"
#define TASK_NAME_LEFT_SWITCH	"left switch"
#define TASK_NAME_RIGHT_SWITCH	"right switch"

#define LED_PTA_NUM 	2
#define LED_PTC_NUM		8
#define LED_PTB_NUM		9

// pair of GPIO port and LED pin.
struct LED_Data
{
	uint32_t m_led_pin;
	GPIO_Type *m_led_gpio;
};



//#define FLASH1_NAME "f1 name"
//#define FLASH2_NAME "f2 name"
//
//void flash1( void *t_arg ) {
//	while (1) {
//		GPIO_PinWrite(LED_PTA1_GPIO, LED_PTA1_PIN, 1);
//		vTaskDelay(200);
//		GPIO_PinWrite(LED_PTA1_GPIO, LED_PTA1_PIN, 0);
//		vTaskDelay(200);
//	}
//}
//
//void flash2( void *t_arg ) {
//	while (1) {
//		GPIO_PinWrite(LED_PTA2_GPIO, LED_PTA2_PIN, 1);
//		vTaskDelay(100);
//		GPIO_PinWrite(LED_PTA2_GPIO, LED_PTA2_PIN, 0);
//		vTaskDelay(100);
//	}
//}
//
//
//
//void flash_control( void *t_arg ) {
//	Taskhandler_t f1_handler = xTaskGetHandle( FLASH1_NAME );
//	Taskhandler_t f2_handler = xTaskGetHandle( FLASH2_NAME );
//	bool f1_running = true;
//	bool f2_running = true;
//	while (1) {
//		if (GPIO_PinRead(SW_PTC9_GPIO, SW_PTC9_PIN) == 0 && f1_running) {
//			f1_running = false;
//			vTaskSuspend( f1_handler );
//		}
//		else if (GPIO_PinRead(SW_PTC9_GPIO, SW_PTC9_PIN) == 1 && !f1_running) {
//			f1_running = true;
//			vTaskResume( f1_handler );
//		}
//		if (GPIO_PinRead(SW_PTC10_GPIO, SW_PTC10_PIN) == 0 && f2_running) {
//			f2_running = false;
//			vTaskSuspend( f2_handler );
//		}
//		else if (GPIO_PinRead(SW_PTC10_GPIO, SW_PTC10_PIN) == 1 && !f2_running) {
//			f2_running = true;
//			vTaskResume( f2_handler );
//		}
//		vTaskDelay(50);
//	}
//}



// all PTCx LEDs in array
LED_Data g_led_ptc[ LED_PTC_NUM ] =
{
		{ LED_PTC0_PIN, LED_PTC0_GPIO },
		{ LED_PTC1_PIN, LED_PTC1_GPIO },
		{ LED_PTC2_PIN, LED_PTC2_GPIO },
		{ LED_PTC3_PIN, LED_PTC3_GPIO },
		{ LED_PTC4_PIN, LED_PTC4_GPIO },
		{ LED_PTC5_PIN, LED_PTC5_GPIO },
		{ LED_PTC7_PIN, LED_PTC7_GPIO },
		{ LED_PTC8_PIN, LED_PTC8_GPIO },
};

//// global variables
int32_t g_red_led_index = 0;



SemaphoreHandle_t g_sem_shared_switch;
SemaphoreHandle_t g_sem_left_switch;
SemaphoreHandle_t g_sem_right_switch;


#define TASK_NAME_EFFECT1	"first effect"
#define TASK_NAME_EFFECT2	"second effect"

void effect1( void *t_arg )
{
	while (1) {
		xSemaphoreTake( g_sem_left_switch, portMAX_DELAY );
		xSemaphoreTake( g_sem_shared_switch, portMAX_DELAY );
		for	(int i = 0; i < 2; ++i) {
			for	(int i = 0; i < 8; ++i) {
			    GPIO_PinWrite(g_led_ptc[ i ].m_led_gpio, g_led_ptc[ i ].m_led_pin, 1);
			    GPIO_PinWrite(g_led_ptc[ 7 - i ].m_led_gpio, g_led_ptc[ 7 - i ].m_led_pin, 1);
			    vTaskDelay(100);
			    GPIO_PinWrite(g_led_ptc[ i ].m_led_gpio, g_led_ptc[ i ].m_led_pin, 0);
			    GPIO_PinWrite(g_led_ptc[ 7 - i ].m_led_gpio, g_led_ptc[ 7 - i ].m_led_pin, 0);
			}
		}
		xSemaphoreGive( g_sem_shared_switch );
	}
}

void effect2( void *t_arg )
{
	while (1) {
		xSemaphoreTake( g_sem_right_switch, portMAX_DELAY );
		xSemaphoreTake( g_sem_shared_switch, portMAX_DELAY );
		for	(int i = 0; i < 4; ++i) {
		    GPIO_PinWrite(g_led_ptc[ i ].m_led_gpio, g_led_ptc[ i ].m_led_pin, 1);
		    vTaskDelay(100);
		    GPIO_PinWrite(g_led_ptc[ i ].m_led_gpio, g_led_ptc[ i ].m_led_pin, 0);
		    GPIO_PinWrite(g_led_ptc[ 7 - i ].m_led_gpio, g_led_ptc[ 7 - i ].m_led_pin, 1);
		    vTaskDelay(100);
		    GPIO_PinWrite(g_led_ptc[ 7 - i ].m_led_gpio, g_led_ptc[ 7 - i ].m_led_pin, 0);
		}
		xSemaphoreGive( g_sem_shared_switch );
	}
}



#define PWM_R_NAME	"pwmr"
#define PWM_G_NAME	"pwmg"
#define PWM_B_NAME	"pwmb"
#define PWM_CONTROL_NAME "pwnctrl"

int RED_strength = 100;
int RED_increment = -1;
bool RED_set = true;

int GREEN_strength = 100;
int GREEN_increment = -1;
bool GREEN_set = true;

int BLUE_strength = 100;
int BLUE_increment = -1;
bool BLUE_set = true;

void PWM_R( void *t_arg ) {
	while (1) {
		GPIO_PinWrite(LED_PTB2_GPIO, LED_PTB2_PIN, 1);
		vTaskDelay(RED_strength);
		GPIO_PinWrite(LED_PTB2_GPIO, LED_PTB2_PIN, 0);
		vTaskDelay(100 - RED_strength);
	}
}

void PWM_G( void *t_arg ) {
	while (1) {
		GPIO_PinWrite(LED_PTB3_GPIO, LED_PTB3_PIN, 1);
		vTaskDelay(GREEN_strength);
		GPIO_PinWrite(LED_PTB3_GPIO, LED_PTB3_PIN, 0);
		vTaskDelay(100 - GREEN_strength);
	}
}

void PWM_B( void *t_arg ) {
	while (1) {
		GPIO_PinWrite(LED_PTB9_GPIO, LED_PTB9_PIN, 1);
		vTaskDelay(BLUE_strength);
		GPIO_PinWrite(LED_PTB9_GPIO, LED_PTB9_PIN, 0);
		vTaskDelay(100 - BLUE_strength);
	}
}



void PWM_Control( void *t_arg ) {
	while (1) {
		if (GPIO_PinRead(SW_PTC9_GPIO, SW_PTC9_PIN) == 0) {
			RED_set = false;
			RED_strength += RED_increment;
			if (RED_strength > 100)
				RED_strength = 100;
			else if (RED_strength < 0)
				RED_strength = 0;
		}
		else if (!RED_set) {
			RED_set = true;
			RED_increment *= -1;
		}
		if (GPIO_PinRead(SW_PTC10_GPIO, SW_PTC10_PIN) == 0) {
			GREEN_set = false;
			GREEN_strength += GREEN_increment;
			if (GREEN_strength > 100)
				GREEN_strength = 100;
			else if (GREEN_strength < 0)
				GREEN_strength = 0;
		}
		else if (!GREEN_set) {
			GREEN_set = true;
			GREEN_increment *= -1;
		}
		if (GPIO_PinRead(SW_PTC11_GPIO, SW_PTC11_PIN) == 0) {
			BLUE_set = false;
			BLUE_strength += BLUE_increment;
			if (BLUE_strength > 100)
				BLUE_strength = 100;
			else if (BLUE_strength < 0)
				BLUE_strength = 0;
		}
		else if (!BLUE_set) {
			BLUE_set = true;
			BLUE_increment *= -1;
		}
		vTaskDelay(50);
	}
}



// Start application
int main( void ) {
    // Init board hardware.
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    BOARD_InitDebugConsole();
    // Initialize GPIO for interrupts
    InitGPIOInterrupts();

    // Create tasks:


//    if ( xTaskCreate(effect1, TASK_NAME_EFFECT1, configMINIMAL_STACK_SIZE + 100, NULL, NORMAL_TASK_PRIORITY, NULL) != pdPASS )
//    {
//        PRINTF( "Unable to create task '%s'!\r\n", TASK_NAME_EFFECT1 );
//    }
//
//    if ( xTaskCreate( effect2, TASK_NAME_EFFECT2, configMINIMAL_STACK_SIZE + 100, NULL, HIGH_TASK_PRIORITY, NULL) != pdPASS )
//    {
//        PRINTF( "Unable to create task '%s'!\r\n", TASK_NAME_EFFECT2 );
//    }

    if ( xTaskCreate( PWM_R, PWM_R_NAME, configMINIMAL_STACK_SIZE + 100, NULL, HIGH_TASK_PRIORITY, NULL) != pdPASS )
    {
        PRINTF( "Unable to create task '%s'!\r\n", PWM_R_NAME );
    }

    if ( xTaskCreate( PWM_G, PWM_G_NAME, configMINIMAL_STACK_SIZE + 100, NULL, HIGH_TASK_PRIORITY, NULL) != pdPASS )
    {
        PRINTF( "Unable to create task '%s'!\r\n", PWM_G_NAME );
    }

    if ( xTaskCreate( PWM_B, PWM_B_NAME, configMINIMAL_STACK_SIZE + 100, NULL, HIGH_TASK_PRIORITY, NULL) != pdPASS )
    {
        PRINTF( "Unable to create task '%s'!\r\n", PWM_B_NAME );
    }

    if ( xTaskCreate( PWM_Control, PWM_CONTROL_NAME, configMINIMAL_STACK_SIZE + 100, NULL, HIGH_TASK_PRIORITY, NULL) != pdPASS )
    {
        PRINTF( "Unable to create task '%s'!\r\n", PWM_CONTROL_NAME );
    }


    vTaskStartScheduler();
    while ( 1 );
    return 0 ;
}
