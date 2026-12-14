#include "header.h"

void init_adc()
{
    // Enabling the ADC bit
    ADON = 1;
    
    // Cleared all four PCFG pins as zero
    ADCON1 = 0;
    
    // Result in right justified
    ADFM = 1;
    
    //8 TAD
    ACQT2 = 0;
    ACQT1 = 1;
    ACQT0 = 0;
    
    //clock speed
    ADCS2 = 0;
    ADCS1 = 1;
    ADCS0 = 0;
}

unsigned short read_ADC(unsigned char channel)
{
    // selecting the ADC channel without changing the ADC enabling bit
    ADCON0 = (ADCON0 & 0xC3) | (channel << 2);
    
    // ADC conversion starts
    GO = 1;
    
    // waits until the conversion completes
    while(GO);
    
    unsigned short result = (ADRESH << 8) | ADRESL;
    
    return result;
}