
#include "header.h"

void init_ssd(void)
{
    // Configure PORTD as output for SSD segments
    TRISD = 0x00;
    PORTD = 0x00;

    // Configure RA0-RA3 as output for SSD digit selection
    TRISA = TRISA & 0xF0;
    PORTA = PORTA & 0xF0;
}

 void display_ssd(unsigned char data[])
{
    int i, j;

    for(i = 0; i < 4; i++)
    {
       // PORTA = PORTA & 0xF0;

        PORTD = data[i];

        PORTA = (PORTA & 0xF0) | (1 << i);

        for(j = 300; j > 0; j--);
    }

 //   PORTA = PORTA & 0xF0;
}


void init_dkp(void)
{
    // Configure RC0-RC3 as input pins
    TRISC = TRISC | 0x0F;
}

unsigned char read_dkp(void)
{
    static int flag = 1;

    if(((PORTC & 0x0F) != 0x0F) && flag == 1)
    {
        flag = 0;
        return PORTC & 0x0F;
    }
    else if((PORTC & 0x0F) == 0x0F)
    {
        flag = 1;
    }

    return 0x0F;
}