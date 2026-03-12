#include "debug.h"

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    RCC_APB2PeriphClockCmd(
        RCC_APB2Periph_AFIO |
        RCC_APB2Periph_GPIOC |
        RCC_APB2Periph_TIM1,
        ENABLE
    );

    /* TIM1 partial remap:
       CH1 -> PC6
       CH2 -> PC7
       CH3 -> PC0
    */
    AFIO->PCFR1 &= ~(3 << 6);   // clear TIM1_RM[1:0]
    AFIO->PCFR1 |=  (1 << 6);   // 01 = partial remap

    /* PC6, PC7, PC0 as alternate-function push-pull */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin =
        GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* Timer base
       If your chip is running at 24 MHz:
       24 MHz / 24 = 1 MHz
       1 MHz / 1000 = 1 kHz PWM
    */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 24 - 1;
    TIM_TimeBaseInitStructure.TIM_Period = 1000 - 1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);

    /* PWM common settings */
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

    /* CH1 = PC6 */
    TIM_OCInitStructure.TIM_Pulse = 200;   // 20%
    TIM_OC1Init(TIM1, &TIM_OCInitStructure);

    /* CH2 = PC7 */
    TIM_OCInitStructure.TIM_Pulse = 500;   // 50%
    TIM_OC2Init(TIM1, &TIM_OCInitStructure);

    /* CH3 = PC0 */
    TIM_OCInitStructure.TIM_Pulse = 800;   // 80%
    TIM_OC3Init(TIM1, &TIM_OCInitStructure);

    /* Immediate update is fine for slow changes */
    TIM_OC1PreloadConfig(TIM1, DISABLE);
    TIM_OC2PreloadConfig(TIM1, DISABLE);
    TIM_OC3PreloadConfig(TIM1, DISABLE);
    TIM_ARRPreloadConfig(TIM1, DISABLE);

    /* TIM1 is advanced timer -> MOE required */
    TIM_CtrlPWMOutputs(TIM1, ENABLE);

    TIM_Cmd(TIM1, ENABLE);

    while(1)
    {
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
