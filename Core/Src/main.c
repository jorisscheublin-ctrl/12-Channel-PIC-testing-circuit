/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usbd_cdc_if.h"
#include <stdint.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;
TIM_HandleTypeDef htim5;
TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim7;
TIM_HandleTypeDef htim9;
TIM_HandleTypeDef htim10;
TIM_HandleTypeDef htim11;
TIM_HandleTypeDef htim12;
TIM_HandleTypeDef htim13;
TIM_HandleTypeDef htim14;

/* USER CODE BEGIN PV */
const uint8_t InputErrorMessage[] = "Invalid input\r\n";
const uint8_t input_error_message_length = 15;

const uint8_t TriggerMessage[] = "Type in channel number to start\r\n";
const uint8_t trigger_message_length = 33;

const uint8_t ParameterInputMessage[] = "Paste parameter table and press Enter\r\n";
const uint8_t parameter_input_message_length = 38;

typedef struct {
  uint8_t timeline[10];

  uint32_t HF_period;
  uint8_t HF_cycles;
  uint8_t HF_V_Plus;
  uint8_t HF_V_Minus;

  uint32_t Shaking_period;
  uint8_t Shaking_cycles;
  uint8_t Shaking_V_Plus_Start;
  uint8_t Shaking_V_Plus_End;
  uint8_t Shaking_V_Minus_Start;
  uint8_t Shaking_V_Minus_End;

  uint32_t Reset_GND_duration_1;
  uint8_t Reset_V_Plus;
  uint32_t Reset_Plus_Duration;
  uint32_t Reset_GND_duration_2;
  uint8_t Reset_V_Minus;
  uint32_t Reset_Minus_Duration;
  uint32_t Reset_GND_duration_3;

  uint8_t Driving_voltage;
  uint32_t Driving_duration;


} ChannelConfig;

typedef struct {
  GPIO_TypeDef* port;
  uint16_t pin;
} PinMap;


PinMap CS_pins[] = {
  {CS_1_GPIO_Port, CS_1_Pin},
  {CS_2_GPIO_Port, CS_2_Pin},
  {CS_3_GPIO_Port, CS_3_Pin},
  {CS_4_GPIO_Port, CS_4_Pin},
  {CS_5_GPIO_Port, CS_5_Pin},
  {CS_6_GPIO_Port, CS_6_Pin},
  {CS_7_GPIO_Port, CS_7_Pin},
  {CS_8_GPIO_Port, CS_8_Pin},
  {CS_9_GPIO_Port, CS_9_Pin},
  {CS_10_GPIO_Port, CS_10_Pin},
  {CS_11_GPIO_Port, CS_11_Pin},
  {CS_12_GPIO_Port, CS_12_Pin}
};

PinMap SW_pins[] = {
  {SW_1_GPIO_Port, SW_1_Pin},
  {SW_2_GPIO_Port, SW_2_Pin},
  {SW_3_GPIO_Port, SW_3_Pin},
  {SW_4_GPIO_Port, SW_4_Pin},
  {SW_5_GPIO_Port, SW_5_Pin},
  {SW_6_GPIO_Port, SW_6_Pin},
  {SW_7_GPIO_Port, SW_7_Pin},
  {SW_8_GPIO_Port, SW_8_Pin},
  {SW_9_GPIO_Port, SW_9_Pin},
  {SW_10_GPIO_Port, SW_10_Pin},
  {SW_11_GPIO_Port, SW_11_Pin},
  {SW_12_GPIO_Port, SW_12_Pin}
};


uint8_t V_Plus_Variable = 0;
uint8_t V_Minus_Variable = 0;

uint8_t channel_idx = 0;
uint8_t Drive_polarity = 0;
uint8_t channel_running = 0;
uint8_t timer_busy = 0;
uint8_t delay_busy = 0;
uint8_t reset_busy = 0;
uint8_t drive_busy = 0;

uint8_t cycles = 0;

uint8_t timeline[10] = {0,0,0,0,0,0,0,0,0,0};
uint32_t timer_values[7] = {0,0,0,0,0,0,0};
uint8_t V_Plus_steps[255];
uint8_t V_Minus_steps[255];

ChannelConfig channel_configs[12];




/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM5_Init(void);
static void MX_TIM6_Init(void);
static void MX_TIM7_Init(void);
static void MX_TIM9_Init(void);
static void MX_TIM10_Init(void);
static void MX_TIM11_Init(void);
static void MX_TIM12_Init(void);
static void MX_TIM13_Init(void);
static void MX_TIM14_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */



void SPIConfig(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

    SPI1->CR1 = 0;
    SPI1->CR2 = 0;

    // SPI Mode 0
    SPI1->CR1 &= ~SPI_CR1_CPOL;
    SPI1->CR1 &= ~SPI_CR1_CPHA;

    // Master
    SPI1->CR1 |= SPI_CR1_MSTR;

    // Baud rate
    SPI1->CR1 |= SPI_CR1_BR_0;

    // Software NSS
    SPI1->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;

    // MSB first
    SPI1->CR1 &= ~SPI_CR1_LSBFIRST;

    // 16-bit mode (if supported)
    SPI1->CR1 |= SPI_CR1_DFF;

    SPI1->CR1 |= SPI_CR1_SPE;
}

void DAC_Write(uint8_t channel, uint8_t A_B, uint8_t value){
  uint16_t command = 0;


  command |= (A_B ? 1 : 0) << 15; //Bit 15 : DAC select | 1 = DAC B | 0 = DAC A

  command |= (1 << 14);     //Bit 14 : Buffer | 1 = Buffered

  command |= (0 << 13);     //Bit 13 : Gain | 1 = 1x | 0 = 2x

  command |= (1 << 12);     //Bit 12 : Shutdown | 1 = Active

  command |= (value << 4);  //Bits 11:4 = DAC data

  HAL_GPIO_WritePin(CS_pins[channel-1].port, CS_pins[channel-1].pin, GPIO_PIN_RESET);


  while(!(SPI1->SR & SPI_SR_TXE)) {/* wait for TXE */};

  *( (__IO uint16_t *) &SPI1->DR ) = command;

  while(!(SPI1->SR & SPI_SR_TXE)) {/* wait for TXE */};

  while(SPI1->SR & SPI_SR_BSY) {/* wait for BSY to reset */}

  HAL_GPIO_WritePin(CS_pins[channel-1].port, CS_pins[channel-1].pin, GPIO_PIN_SET);

}

void us_delay(uint8_t input){

  TIM6->CR1 &= ~TIM_CR1_CEN; // Ensure timer is stopped before configuring
  
  TIM6->CR1 |= TIM_CR1_URS; // Update generation to load new values immediately

  TIM6->CNT = 0;  // Reset the timer count to ensure it starts from 0

  TIM6->PSC = 89; // Set prescaler for shaking frequency
  
  TIM6->ARR = 65535; // Auto-reload value for shaking frequency
  
  TIM6->EGR = TIM_EGR_UG; // Generate an update event to load the new values
  
  TIM6->SR &= ~TIM_SR_UIF; // Clear update interrupt flag

  __HAL_TIM_SET_COUNTER(&htim6,0);  // set the counter value a 0
  HAL_TIM_Base_Start_IT(&htim6); // Start the timer with interrupt
  while (__HAL_TIM_GET_COUNTER(&htim6) < input);

  HAL_TIM_Base_Stop(&htim6); // Stop the timer after the delay
  
}

void start_timer_5(uint32_t ARR, uint32_t PSC){
  timer_busy = 1;

  TIM5->CR1 &= ~TIM_CR1_CEN; // Ensure timer is stopped before configuring
  
  TIM5->CR1 |= TIM_CR1_URS; // Update generation to load new values immediately

  TIM5->CNT = 0;  // Reset the timer count to ensure it starts from 0

  TIM5->PSC = PSC; // Set prescaler for shaking frequency
  
  TIM5->ARR = ARR; // Auto-reload value for shaking frequency
  
  TIM5->EGR = TIM_EGR_UG; // Generate an update event to load the new values
  
  TIM5->SR &= ~TIM_SR_UIF; // Clear update interrupt flag

  HAL_TIM_Base_Start_IT(&htim5); // Start the timer with interrupt
}

void generate_V_plus_steps(){
  
  int16_t stepsize = (channel_configs[channel_running-1].Shaking_V_Plus_End - channel_configs[channel_running-1].Shaking_V_Plus_Start) / (channel_configs[channel_running-1].Shaking_cycles);

  for(int i = 0; i < channel_configs[channel_running-1].Shaking_cycles; i++){
    V_Plus_steps[i] = channel_configs[channel_running-1].Shaking_V_Plus_Start + stepsize * i;
  }


}

void generate_V_minus_steps(){
  
  int16_t stepsize = (channel_configs[channel_running-1].Shaking_V_Minus_End - channel_configs[channel_running-1].Shaking_V_Minus_Start) / (channel_configs[channel_running-1].Shaking_cycles);

  for(int i = 0; i < channel_configs[channel_running-1].Shaking_cycles; i++){
    V_Minus_steps[i] = channel_configs[channel_running-1].Shaking_V_Minus_Start + stepsize * i;
  }

}

void generate_timer_values(){
  timer_values[0] = ((channel_configs[channel_running-1].Shaking_period * 90000) / 50000) - 1;
  timer_values[1] = ((channel_configs[channel_running-1].HF_period * 90000) / 50000) - 1;
  timer_values[2] = ((channel_configs[channel_running-1].Reset_GND_duration_1 * 90000) / 450000) - 1;
  timer_values[3] = ((channel_configs[channel_running-1].Reset_Plus_Duration * 90000) / 450000) - 1;
  timer_values[4] = ((channel_configs[channel_running-1].Reset_GND_duration_2 * 90000) / 450000) - 1;
  timer_values[5] = ((channel_configs[channel_running-1].Reset_Minus_Duration * 90000) / 450000) - 1;
  timer_values[6] = ((channel_configs[channel_running-1].Reset_GND_duration_3 * 90000) / 450000) - 1;
}

void shake_start(){

  uint8_t V_Plus_Start = channel_configs[channel_running-1].Shaking_V_Plus_Start;
  uint8_t V_Plus_End = channel_configs[channel_running-1].Shaking_V_Plus_End;
  uint8_t V_Minus_Start = channel_configs[channel_running-1].Shaking_V_Minus_Start;
  uint8_t V_Minus_End = channel_configs[channel_running-1].Shaking_V_Minus_End;

  cycles = 0;

  DAC_Write(channel_running, 0, V_Plus_Start); // Set channel A to initial V_Plus value
  //DAC_Write(channel_running, 1, V_Minus_Start);
  
  V_Plus_Variable = 0;
  V_Minus_Variable = 0;
  
  if(V_Plus_Start != V_Plus_End){
    V_Plus_Variable = 1;
  }
  if(V_Minus_Start != V_Minus_End){
    V_Minus_Variable = 1;
  }

  generate_V_plus_steps();
  generate_V_minus_steps();

  HAL_TIM_Base_Start_IT(&htim2);
  
  

}

void HF_start(){

  uint8_t HF_V_Plus = channel_configs[channel_running-1].HF_V_Plus;
  //uint8_t HF_V_Minus = channel_configs[channel_running-1].HF_V_Minus;


  cycles = 0;

  DAC_Write(channel_running, 0, HF_V_Plus); // Set channel A to initial V_Plus value
  // DAC_Write(channel_running, 1, HF_V_Minus);

  HAL_TIM_Base_Start_IT(&htim3);
}

void reset_start(uint8_t rst_parameter_set){
  reset_busy = 1;

  start_timer_5(timer_values[2], 449); // Start timer for Reset_Plus_Duration
  int a = 1;
  while(timer_busy){// Wait for the timer to finish
    if(a == 1){
      DAC_Write(channel_running, 0, channel_configs[channel_running-1].Reset_V_Plus); // Set channel A to V_Plus value
      a = 0;
    }
  }

  a = 1;
  start_timer_5(timer_values[3], 449); // Start timer for Reset_Minus_Duration
  a = 1;
  //DAC_Write(channel_running, 1, 0);
  while(timer_busy){// Wait for the timer to finish
    if(a == 1){
      HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_RESET); // Close the switch to start reset
    }
  }

  start_timer_5(timer_values[4], 449); // Start timer for Reset_GND_duration_2
  a = 1;
  while(timer_busy){// Wait for the timer to finish
    if(a == 1){
      HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_SET); // Open the switch to end reset
      DAC_Write(channel_running, 0, 0); // Set channel A back to 0V
      us_delay(20);
      while(delay_busy){
      }
      HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_RESET); // Close the switch to start reset
      DAC_Write(channel_running, 1, channel_configs[channel_running-1].Reset_V_Minus); // Set channel B to V_Minus value
      a = 0;
    }
  }

  a = 1;
  start_timer_5(timer_values[5], 449); // Start timer for Reset_GND_duration_2
  while(timer_busy){// Wait for the timer to finish
    if(a == 1){
      HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_SET); // Close the switch to start reset
    }
  }

  start_timer_5(timer_values[6], 449); // Start timer for Reset_GND_duration_3
  a = 1;
  while(timer_busy){// Wait for the timer to finish
    if(a == 1){
      HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_RESET); // Close the switch to start reset
      DAC_Write(channel_running, 1, 0); // Set channel B to V_Minus value
      us_delay(20);
      while(delay_busy){
      }
      HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_SET); // Close the switch to start reset
      a = 0;
    }
  }

  reset_busy = 0;
}

void driving_start(){
  drive_busy = 1;

  int arr = ((channel_configs[channel_running-1].Driving_duration * 90000) / 450000) - 1;
  
  if(!Drive_polarity){
    HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_RESET); // Close the switch to start driving
    DAC_Write(channel_running, 1, channel_configs[channel_running-1].Driving_voltage); // Set channel A to V_Plus value
    us_delay(20);
    HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_SET); // Close the switch to start driving
    
  }

  if(Drive_polarity){
    HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_SET); // Close the switch to start driving
    DAC_Write(channel_running, 0, channel_configs[channel_running-1].Driving_voltage); // Set channel A to V_Plus value
    us_delay(20);
    HAL_GPIO_WritePin(SW_pins[channel_running-1].port, SW_pins[channel_running-1].pin, GPIO_PIN_RESET);

  }

  start_timer_5(arr, 449);
}

void run_channel(){

  generate_timer_values();

  TIM2->CR1 &= ~TIM_CR1_CEN; // Ensure timer is stopped before configuring
  TIM3->CR1 &= ~TIM_CR1_CEN;
  TIM5->CR1 &= ~TIM_CR1_CEN;

  TIM2->CR1 |= TIM_CR1_URS; // Update generation to load new values immediately
  TIM3->CR1 |= TIM_CR1_URS;
  TIM5->CR1 |= TIM_CR1_URS;

  TIM2->CNT = 0;  // Reset the timer count to ensure it starts from 0
  TIM3->CNT = 0;
  TIM5->CNT = 0;

  TIM2->PSC = 49; // Set prescaler for shaking frequency
  TIM3->PSC = 49; // Set prescaler for HF frequency
  TIM5->PSC = 449; // Set prescaler for reset timing

  TIM2->ARR = timer_values[0]; // Auto-reload value for shaking frequency
  TIM3->ARR = timer_values[1]; // Auto-reload value for HF frequency
  TIM5->ARR = timer_values[2]; // first Auto-reload value for reset timing

  TIM2->EGR = TIM_EGR_UG; // Generate an update event to load the new values
  TIM3->EGR = TIM_EGR_UG;
  TIM5->EGR = TIM_EGR_UG;

  TIM2->SR &= ~TIM_SR_UIF; // Clear update interrupt flag
  TIM3->SR &= ~TIM_SR_UIF;
  TIM5->SR &= ~TIM_SR_UIF;

  for(int i = 0; i < 10; i++){

    switch(timeline[i]){
      case 0:
        break;
      case 1:
        timer_busy = 1;
        HF_start();
        while(timer_busy){// Wait for the timer to finish
        }
        break;
      case 2:
        timer_busy = 1;
        shake_start();
        while(timer_busy){// Wait for the timer to finish
        }
        break;
      case 3:
        timer_busy = 1;
        reset_start(1);
        while(timer_busy){// Wait for the timer to finish
        }
        break;
      case 4:
        timer_busy = 1;
        reset_start(2);
        while(timer_busy){// Wait for the timer to finish
        }
        break;
      case 5:
        timer_busy = 1;
        driving_start();
        while(timer_busy){// Wait for the timer to finish
        }
        break;        
    }
  }

  
}

void Shaking_update(uint8_t channel){

  if(((cycles % 2 ) == 0) && V_Minus_Variable){
    DAC_Write(channel, 1, V_Minus_steps[(cycles/2+1)]); // Update DAC with V_Minus value
  }
  else if(((cycles % 2 ) == 1) && V_Plus_Variable){
    DAC_Write(channel, 0, V_Plus_steps[(cycles/2+1)]); // Update DAC with V_Plus value
  }

  
  HAL_GPIO_TogglePin(SW_pins[channel-1].port, SW_pins[channel-1].pin);

  if(cycles == 0){
    DAC_Write(channel_running, 1, channel_configs[channel_running-1].Shaking_V_Minus_Start);
  }

  if(cycles == (channel_configs[channel-1].Shaking_cycles * 2 - 1)){
    DAC_Write(channel_running, 0, 0);
  }

  cycles ++;

  if(cycles == (channel_configs[channel_running-1].Shaking_cycles * 2)){
    cycles = 0;
    HAL_TIM_Base_Stop(&htim2);
    DAC_Write(channel_running, 1, 0); // Set channel B back to 0V
    us_delay(10); // Short delay to ensure the last toggle is registered before stopping the timer
    HAL_GPIO_WritePin(SW_pins[channel-1].port, SW_pins[channel-1].pin, GPIO_PIN_SET); // Ensure the switch is turned off after HF stimulation
    timer_busy = 0;
  }


}

void HF_update(uint8_t channel){
  HAL_GPIO_TogglePin(SW_pins[channel-1].port, SW_pins[channel-1].pin);

  if(cycles == 0){
    DAC_Write(channel_running, 1, channel_configs[channel_running-1].HF_V_Minus); // Set channel B to initial V_Minus value;
  }
  
  

  if(cycles == (channel_configs[channel-1].HF_cycles - 1)){
    DAC_Write(channel_running, 0, 0);
  }

  cycles ++;

  if(cycles == channel_configs[channel-1].HF_cycles+1){
    cycles = 0;
    HAL_TIM_Base_Stop(&htim3);
    DAC_Write(channel_running, 1, 0); // Set channel B back to 0V
    us_delay(10); // Short delay to ensure the last toggle is registered before stopping the timer
    HAL_GPIO_WritePin(SW_pins[channel-1].port, SW_pins[channel-1].pin, GPIO_PIN_SET); // Ensure the switch is turned off after HF stimulation
    timer_busy = 0;
    }
}

void reset_drive_update(uint8_t channel){
  if(drive_busy){
    if(!Drive_polarity){
      HAL_GPIO_WritePin(SW_pins[channel-1].port, SW_pins[channel-1].pin, GPIO_PIN_RESET); // Ensure the switch is turned off after driving
    } else{
      HAL_GPIO_WritePin(SW_pins[channel-1].port, SW_pins[channel-1].pin, GPIO_PIN_SET); // Ensure the switch is turned off after driving
    }
    DAC_Write(channel, 0, 0); // Set channel A back to 0V
    DAC_Write(channel, 1, 0); // Set channel B back to 0V
    drive_busy = 0;
    timer_busy = 0;
    HAL_TIM_Base_Stop(&htim5);
    return;
  } else{
    timer_busy = 0;
  }

  HAL_TIM_Base_Stop(&htim5);

}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){

  if(channel_running > 0 && htim == &htim2){
    Shaking_update(channel_running);
  }
  if(channel_running > 0 && htim == &htim3){
    HF_update(channel_running);
  }
  if(channel_running > 0 && htim == &htim5){
    reset_drive_update(channel_running);
  }
  if(htim == &htim6){
    HAL_TIM_Base_Stop(&htim6);
    delay_busy = 0;
  }
  
}

void parameter_input_process(){
  for(int i = 0; i < 12; i++){
    char* channel_ptr = strtok(new_parameters[i], "\t");
    int channel_current = atoi(channel_ptr);
    if(channel_current != (i+1)){
      CDC_Transmit_FS( (uint8_t*)"Channel number mismatch, retry data input\r\n", 25);
      return;
    }

    char* data_ptr = strtok(NULL, "\t");
    int32_t channel_data[25];
    int j = 0;

    while(data_ptr != NULL){
      channel_data[j] = atoi(data_ptr);
      data_ptr = strtok(NULL, "\t");
      j++;
    }

    channel_configs[i].timeline[0] = channel_data[0];
    channel_configs[i].timeline[1] = channel_data[1];
    channel_configs[i].timeline[2] = channel_data[2];
    channel_configs[i].timeline[3] = channel_data[3];
    channel_configs[i].timeline[4] = channel_data[4];
    channel_configs[i].timeline[5] = channel_data[5];
    
    channel_configs[i].HF_period = channel_data[6] / 2; // Divide by 2 to account for toggling in HF_update
    channel_configs[i].HF_cycles = channel_data[7] * 2; // Multiply by 2 to account for toggling in HF_update
    channel_configs[i].HF_V_Plus = channel_data[8];
    channel_configs[i].HF_V_Minus = channel_data[9];

    channel_configs[i].Shaking_period = channel_data[10] / 2; // Divide by 2 to account for toggling in Shaking_update
    channel_configs[i].Shaking_cycles = channel_data[11] * 2; // Multiply by 2 to account for toggling in Shaking_update
    channel_configs[i].Shaking_V_Plus_Start = channel_data[12];
    channel_configs[i].Shaking_V_Plus_End = channel_data[13];
    channel_configs[i].Shaking_V_Minus_Start = channel_data[14];
    channel_configs[i].Shaking_V_Minus_End = channel_data[15];

    channel_configs[i].Reset_GND_duration_1 = channel_data[16];
    channel_configs[i].Reset_V_Plus = channel_data[17];
    channel_configs[i].Reset_Plus_Duration = channel_data[18];
    channel_configs[i].Reset_GND_duration_2 = channel_data[19];
    channel_configs[i].Reset_V_Minus = channel_data[20];
    channel_configs[i].Reset_Minus_Duration = channel_data[21];
    channel_configs[i].Reset_GND_duration_3 = channel_data[22];

    channel_configs[i].Driving_voltage = channel_data[23];
    channel_configs[i].Driving_duration = channel_data[24];
    
  }

}


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void){

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_TIM2_Init();
  MX_USB_DEVICE_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM6_Init();
  MX_TIM7_Init();
  MX_TIM9_Init();
  MX_TIM10_Init();
  MX_TIM11_Init();
  MX_TIM12_Init();
  MX_TIM13_Init();
  MX_TIM14_Init();
  /* USER CODE BEGIN 2 */

  SPIConfig(); // Manually configure SPI1 for the DAC

  
  for(int i = 0; i < 12; i++){
    HAL_GPIO_WritePin(CS_pins[i].port, CS_pins[i].pin, GPIO_PIN_SET); // Set all NSS pins high to deselect all DAC channels
    HAL_GPIO_WritePin(SW_pins[i].port, SW_pins[i].pin, GPIO_PIN_SET); // Set all switch pins low to start with
    DAC_Write(i+1, 0, 0); // Initialize all channels to 0V on DAC A
    DAC_Write(i+1, 1, 0); // Initialize all channels to 0V on DAC B
  }
  
 


  
  //SPI_DAC_Transmit(&ALVL[3], size);
  //SPI_DAC_Transmit(3, 0);

  //DAC_Write(5, 0, 255); // Set channel A to maximum

  //channel_configs[1].timeline[1] = 1;
  channel_configs[1].timeline[2] = 1;
  channel_configs[1].HF_cycles = 80;
  channel_configs[1].HF_period = 10;
  channel_configs[1].HF_V_Plus = 255;
  channel_configs[1].HF_V_Minus = 255;

  channel_configs[1].timeline[3] = 2;
  channel_configs[1].Shaking_period = 50;
  channel_configs[1].Shaking_cycles = 40;
  channel_configs[1].Shaking_V_Plus_Start = 0;
  channel_configs[1].Shaking_V_Plus_End = 200;
  channel_configs[1].Shaking_V_Minus_Start = 170;
  channel_configs[1].Shaking_V_Minus_End = 170;

  channel_configs[1].timeline[4] = 3;
  channel_configs[1].Reset_GND_duration_1 = 230;
  channel_configs[1].Reset_V_Plus = 85;
  channel_configs[1].Reset_Plus_Duration = 500;
  channel_configs[1].Reset_GND_duration_2 = 230;
  channel_configs[1].Reset_V_Minus = 85;
  channel_configs[1].Reset_Minus_Duration = 500;
  channel_configs[1].Reset_GND_duration_3 = 230;

  channel_configs[1].timeline[5] = 5;
  channel_configs[1].Driving_voltage = 170;
  channel_configs[1].Driving_duration = 1000;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    if(usb_command_ready)
    {
      usb_command_ready = 0;

      if(channel_triggered){
        channel_idx = atoi((char*)&usb_command);
        //DAC_Write(channel_idx, 0, 255); // Set the selected channel to maximum
        CDC_Transmit_FS( (uint8_t*)"Drive High(1) or Low(0)?\r\n", 27);
        channel_triggered = 0;
        channel_chosen = 1;
      }
      else if(channel_chosen){
        channel_chosen = 0;
        Drive_polarity = usb_command[0] - '0'; // Convert ASCII character to integer (assuming input is '0' or '1')

        if(Drive_polarity != 1 && Drive_polarity != 0){
          channel_idx = 0; // Reset channel index if input is invalid
          CDC_Transmit_FS( (uint8_t*)InputErrorMessage, input_error_message_length);
        } else
        {
          channel_running = channel_idx; // Set the global variable to indicate which channel is running
          memcpy(timeline, channel_configs[channel_idx-1].timeline, sizeof(timeline)); // Copy the timeline for the selected channel
          channel_idx = 0;
          run_channel();
          CDC_Transmit_FS( (uint8_t*)"Done\r\n", 6);
        }
                
      }
      else if(parameter_input && new_parameters_ready)
      {
        parameter_input = 0;
        new_parameters_ready = 0;
        parameter_input_process();
      }
      else if(usb_command[0] == 't')
      {
          CDC_Transmit_FS( (uint8_t*)TriggerMessage, sizeof(TriggerMessage) - 1);
          channel_triggered = 1;
      }
      else if(usb_command[0] == 'p')
      {
          CDC_Transmit_FS( (uint8_t*)ParameterInputMessage, sizeof(ParameterInputMessage) - 1);
          parameter_input = 1;
      }
      else
      {
          CDC_Transmit_FS( (uint8_t*)InputErrorMessage, sizeof(InputErrorMessage) - 1);
      }

      CDC_ClearRxBuffer();

    }



  }
  /* USER CODE END WHILE */
  /* USER CODE BEGIN 3 */
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 6;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_16BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 4294967295;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 0;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 65535;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief TIM5 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM5_Init(void)
{

  /* USER CODE BEGIN TIM5_Init 0 */

  /* USER CODE END TIM5_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM5_Init 1 */

  /* USER CODE END TIM5_Init 1 */
  htim5.Instance = TIM5;
  htim5.Init.Prescaler = 0;
  htim5.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim5.Init.Period = 4294967295;
  htim5.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim5.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim5) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim5, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim5, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM5_Init 2 */

  /* USER CODE END TIM5_Init 2 */

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 0;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 65535;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief TIM7 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM7_Init(void)
{

  /* USER CODE BEGIN TIM7_Init 0 */

  /* USER CODE END TIM7_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM7_Init 1 */

  /* USER CODE END TIM7_Init 1 */
  htim7.Instance = TIM7;
  htim7.Init.Prescaler = 0;
  htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim7.Init.Period = 65535;
  htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM7_Init 2 */

  /* USER CODE END TIM7_Init 2 */

}

/**
  * @brief TIM9 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM9_Init(void)
{

  /* USER CODE BEGIN TIM9_Init 0 */

  /* USER CODE END TIM9_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};

  /* USER CODE BEGIN TIM9_Init 1 */

  /* USER CODE END TIM9_Init 1 */
  htim9.Instance = TIM9;
  htim9.Init.Prescaler = 0;
  htim9.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim9.Init.Period = 65535;
  htim9.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim9.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim9) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim9, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM9_Init 2 */

  /* USER CODE END TIM9_Init 2 */

}

/**
  * @brief TIM10 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM10_Init(void)
{

  /* USER CODE BEGIN TIM10_Init 0 */

  /* USER CODE END TIM10_Init 0 */

  /* USER CODE BEGIN TIM10_Init 1 */

  /* USER CODE END TIM10_Init 1 */
  htim10.Instance = TIM10;
  htim10.Init.Prescaler = 0;
  htim10.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim10.Init.Period = 65535;
  htim10.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim10.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim10) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM10_Init 2 */

  /* USER CODE END TIM10_Init 2 */

}

/**
  * @brief TIM11 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM11_Init(void)
{

  /* USER CODE BEGIN TIM11_Init 0 */

  /* USER CODE END TIM11_Init 0 */

  /* USER CODE BEGIN TIM11_Init 1 */

  /* USER CODE END TIM11_Init 1 */
  htim11.Instance = TIM11;
  htim11.Init.Prescaler = 0;
  htim11.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim11.Init.Period = 65535;
  htim11.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim11.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim11) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM11_Init 2 */

  /* USER CODE END TIM11_Init 2 */

}

/**
  * @brief TIM12 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM12_Init(void)
{

  /* USER CODE BEGIN TIM12_Init 0 */

  /* USER CODE END TIM12_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};

  /* USER CODE BEGIN TIM12_Init 1 */

  /* USER CODE END TIM12_Init 1 */
  htim12.Instance = TIM12;
  htim12.Init.Prescaler = 0;
  htim12.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim12.Init.Period = 65535;
  htim12.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim12.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim12) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim12, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM12_Init 2 */

  /* USER CODE END TIM12_Init 2 */

}

/**
  * @brief TIM13 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM13_Init(void)
{

  /* USER CODE BEGIN TIM13_Init 0 */

  /* USER CODE END TIM13_Init 0 */

  /* USER CODE BEGIN TIM13_Init 1 */

  /* USER CODE END TIM13_Init 1 */
  htim13.Instance = TIM13;
  htim13.Init.Prescaler = 0;
  htim13.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim13.Init.Period = 65535;
  htim13.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim13.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim13) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM13_Init 2 */

  /* USER CODE END TIM13_Init 2 */

}

/**
  * @brief TIM14 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM14_Init(void)
{

  /* USER CODE BEGIN TIM14_Init 0 */

  /* USER CODE END TIM14_Init 0 */

  /* USER CODE BEGIN TIM14_Init 1 */

  /* USER CODE END TIM14_Init 1 */
  htim14.Instance = TIM14;
  htim14.Init.Prescaler = 0;
  htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim14.Init.Period = 65535;
  htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM14_Init 2 */

  /* USER CODE END TIM14_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, CS_12_Pin|CS_11_Pin|CS_10_Pin|CS_9_Pin
                          |CS_8_Pin|CS_7_Pin|SW_2_Pin|SW_3_Pin
                          |SW_4_Pin|CS_4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, SW_9_Pin|SW_10_Pin|SW_11_Pin|SW_12_Pin
                          |CS_3_Pin|CS_2_Pin|CS_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, CS_6_Pin|CS_5_Pin|SW_5_Pin|SW_6_Pin
                          |SW_7_Pin|SW_8_Pin|SW_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : CS_12_Pin CS_11_Pin CS_10_Pin CS_9_Pin
                           CS_8_Pin CS_7_Pin SW_2_Pin SW_3_Pin
                           SW_4_Pin CS_4_Pin */
  GPIO_InitStruct.Pin = CS_12_Pin|CS_11_Pin|CS_10_Pin|CS_9_Pin
                          |CS_8_Pin|CS_7_Pin|SW_2_Pin|SW_3_Pin
                          |SW_4_Pin|CS_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : SW_9_Pin SW_10_Pin SW_11_Pin SW_12_Pin
                           CS_3_Pin CS_2_Pin CS_1_Pin */
  GPIO_InitStruct.Pin = SW_9_Pin|SW_10_Pin|SW_11_Pin|SW_12_Pin
                          |CS_3_Pin|CS_2_Pin|CS_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : CS_6_Pin CS_5_Pin SW_5_Pin SW_6_Pin
                           SW_7_Pin SW_8_Pin SW_1_Pin */
  GPIO_InitStruct.Pin = CS_6_Pin|CS_5_Pin|SW_5_Pin|SW_6_Pin
                          |SW_7_Pin|SW_8_Pin|SW_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
