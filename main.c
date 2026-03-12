#include "debug.h"

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    /* Free PA1/PA2 from oscillator function if needed */
    AFIO->PCFR1 &= ~(1 << 15);

    RCC_APB2PeriphClockCmd(
        RCC_APB2Periph_AFIO |
        RCC_APB2Periph_GPIOD |
        RCC_APB2Periph_GPIOA |
        RCC_APB2Periph_GPIOC |
        RCC_APB2Periph_TIM1,
        ENABLE
    );

    /* TIM1 default remap: CH1=PD2, CH2=PA1, CH3=PC3 */
    AFIO->PCFR1 &= ~(3 << 6);   // TIM1_RM = 00

    GPIO_InitTypeDef GPIO_InitStructure;

    /* PD2 = TIM1_CH1 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /* PA1 = TIM1_CH2 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* PC3 = TIM1_CH3 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* Timer base: if your chip is 24 MHz, this gives 1 kHz PWM
       24 MHz / 24 = 1 MHz
       1 MHz / 1000 = 1 kHz
    */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 24 - 1;
    TIM_TimeBaseInitStructure.TIM_Period = 1000 - 1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);

    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

    /* CH1 = 20% */
    TIM_OCInitStructure.TIM_Pulse = 200;
    TIM_OC1Init(TIM1, &TIM_OCInitStructure);

    /* CH2 = 50% */
    TIM_OCInitStructure.TIM_Pulse = 500;
    TIM_OC2Init(TIM1, &TIM_OCInitStructure);

    /* CH3 = 80% */
    TIM_OCInitStructure.TIM_Pulse = 800;
    TIM_OC3Init(TIM1, &TIM_OCInitStructure);

    TIM_OC1PreloadConfig(TIM1, DISABLE);
    TIM_OC2PreloadConfig(TIM1, DISABLE);
    TIM_OC3PreloadConfig(TIM1, DISABLE);
    TIM_ARRPreloadConfig(TIM1, DISABLE);

    TIM_CtrlPWMOutputs(TIM1, ENABLE);
    TIM_Cmd(TIM1, ENABLE);

    while(1)
     {
    //     TIM_SetCompare1(TIM1, 100);
    //     TIM_SetCompare2(TIM1, 400);
    //     TIM_SetCompare3(TIM1, 900);
    //     Delay_Ms(1000);

        TIM_SetCompare1(TIM1, 0);
        TIM_SetCompare2(TIM1, 0);
        TIM_SetCompare3(TIM1, 0);
        Delay_Ms(1000);
    
        for (uint16_t i = 0; i<1000; i ++) {
          TIM_SetCompare1(TIM1,i); 
           Delay_Ms(2);
        }
       
         for (uint16_t i = 1000; i>0; i --) {
          TIM_SetCompare1(TIM1,i); 
           Delay_Ms(2);
        }
         for (uint16_t i = 0; i<1000; i ++) {
          TIM_SetCompare2(TIM1,i); 
           Delay_Ms(2);
        }
       
         for (uint16_t i = 1000; i>0; i --) {
          TIM_SetCompare2(TIM1,i); 
           Delay_Ms(2);
        }
          for (uint16_t i = 0; i<1000; i ++) {
          TIM_SetCompare3(TIM1,i); 
           Delay_Ms(2);
        }
       
         for (uint16_t i = 1000; i>0; i --) {
          TIM_SetCompare3(TIM1,i); 
           Delay_Ms(2);
        }



     }
     }
