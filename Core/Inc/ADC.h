#ifndef ADC_H
#define ADC_H

#include "main.h"
#include <stdint.h>

void ADC_Calibration(void);
uint16_t ADC_GetValue(void);
uint32_t ADC_Filter(uint16_t sample);
uint32_t ADC_Convert(uint32_t filtered_sample);

#endif 
