#include "main.h"
#include "tim.h"
#include "gpio.h"
void SystemClock_Config(void);
int now=0;
void clear(){
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET);
}
void light(){
  now=(now+1)%4;
  clear();
  if(now==1){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
  }
  else if(now==2){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);
  }
  else if(now==3){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);
  }
}
int counter = 0;
int check(){
  if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13)==GPIO_PIN_SET){
    counter++;return 0;
  }
  if(counter&&(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13)==GPIO_PIN_RESET)){
    counter=0;return 1;
  }
  return 0;
}
extern TIM_HandleTypeDef htim3;
void set_pwm(uint16_t freq)
{
    if(freq == 0)
    {
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_1, 0); 
        return;
    }
    uint32_t arr = 1000000 / freq - 1;
    __HAL_TIM_SetAutoreload(&htim3, arr);
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_1, arr/2); // 50%
}
typedef struct {
    uint16_t freq;
    uint16_t time;
} Note;
int Hz[8] = {262, 294, 330, 349, 392, 440, 494, 523};
Note song_twinkle[] = {
    {0, 500},
    {262, 400}, {262, 400}, {392, 400}, {392, 400},
    {440, 400}, {440, 400}, {392, 800}, {349, 400},
    {349, 400}, {330, 400}, {330, 400}, {294, 400},
    {294, 400}, {262, 800}, {392, 400}, {392, 400},
    {349, 400}, {349, 400}, {330, 400}, {330, 400}, 
    {294, 800}, {392, 400}, {392, 400}, {349, 400}, 
    {349, 400}, {330, 400}, {330, 400}, {294, 800},
    {262, 400}, {262, 400}, {392, 400}, {392, 400},
    {440, 400}, {440, 400}, {392, 800}, {349, 400},
    {349, 400}, {330, 400}, {330, 400}, {294, 400}, 
    {294, 400}, {262, 800},
};
Note song_dadongbei[] = {
    {0, 500},
    {329, 469}, {329, 469}, {329, 234}, {329, 703},
    {329, 234}, {293, 469}, {494, 234}, {440, 938},
    {261, 234}, {440, 234}, {261, 469}, {440, 234}, 
    {261, 469}, {440, 234}, {392, 469}, {293, 234},
    {392, 234}, {329, 938}, {329, 234}, {440, 469}, 
    {392, 234}, {440, 234}, {440, 469}, {329, 234},
    {329, 469}, {261, 234}, {329, 234}, {293, 938},
    {392, 469}, {392, 234}, {329, 234}, {392, 234}, 
    {329, 469}, {392, 234}, {329, 469}, {293, 234}, 
    {494, 234}, {440, 938}
};
Note two_tigers[] = {
    {0, 500},
    {261,400}, {293,400}, {329,400}, {261,400},  // 1 2 3 1
    {261,400}, {293,400}, {329,400}, {261,400},  // 1 2 3 1
    {329,400}, {349,400}, {392,800},            // 3 4 5 -
    {329,400}, {349,400}, {392,800},            // 3 4 5 -
    {392,200}, {440,200}, {392,200}, {349,200},  // 5 6 5 4
    {329,400}, {261,400},                        // 3 1 -
    {392,200}, {440,200}, {392,200}, {349,200},  // 5 6 5 4
    {329,400}, {261,400},                        // 3 1 -
    {293,400}, {196,400}, {261,800},   // 2 5 1 -
    {293,400}, {196,400}, {261,800}   // 2 5 1 -
    
};
Note* song_list[] = {song_twinkle, song_dadongbei, two_tigers};

int len[3] = {sizeof(song_twinkle) / sizeof(song_twinkle[0]), 
  sizeof(song_dadongbei) / sizeof(song_dadongbei[0]), 
  sizeof(two_tigers) / sizeof(two_tigers[0])};
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM3_Init();
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  __HAL_TIM_SET_PRESCALER(&htim3, 71);
  int i=-1,j=1;
  int la=0;
  while (1)
  {
    if(check()){
      set_pwm(0);la=0;j=1;
      light(); i=-1;
    }
    if(now){
      if(la==0){
        j^=1;
        i=(i+1-j)%len[now-1];
        set_pwm(song_list[now-1][i].freq*(1-j));
        la=HAL_GetTick();
      }
      else{
        if(HAL_GetTick()-la>=song_list[now-1][i].time/2)la=0;
      }
    }
  }
}
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
