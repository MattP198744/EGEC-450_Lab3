#include "ADC.h"
#include "main.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_adc.h"
#include <stdint.h>

extern ADC_HandleTypeDef hadc;

void ADC_Calibration(void) {
    HAL_ADCEx_Calibration_Start(&hadc);
}

uint16_t ADC_GetValue(void) {
    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    HAL_ADC_ConfigChannel(&hadc, &sConfig);

    HAL_ADC_Start(&hadc);
    HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY);
    uint16_t value = HAL_ADC_GetValue(&hadc);
    HAL_ADC_Stop(&hadc);

    return value;
}

uint32_t ADC_Filter(uint16_t sameple) {
    static uint32_t filtered_value = 0;
    
    if(filtered_value == 0) {
        filtered_value = sameple;
    } else {
        filtered_value = (filtered_value * 7U + sameple) / 8U;
    }
    
    return filtered_value;
}

uint32_t ADC_Convert(uint32_t filtered_sample) {

    return (filtered_sample * 100U) / 4095U;
}
