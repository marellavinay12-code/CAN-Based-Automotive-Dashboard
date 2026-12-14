
#include "header.h"

static int i = 0;

void init_config(void)
{
    init_adc();
    init_matrix_keypad();
    init_clcd();
    
    clcd_print("SPEED", LINE1(0));
    clcd_print("GEAR", LINE1(11));
}

void get_speed(void)
{
    int sp = (read_adc(CH4) * 99UL) / 1023;
    
    unsigned char speed[3];
    
    speed[0] = sp / 10 + 48;
    speed[1] = sp % 10 + 48;
    speed[2] = '\0';
    
    clcd_print(speed, LINE2(0));
    
}

const unsigned char gear[9][3] = {"ON","GN","G1","G2","G3","G4","G5","GR","C_"};

void get_gear(void)
{
    unsigned char key = read_switches(STATE_CHANGE);

    if(key == MK_SW1)
    {
        if(i < 7)
        {
            ++i;
        }
    }
    else if(key == MK_SW2)
    {
        if(i > 0 && i < 7)
        {
            --i;
        }
    }
    else if(key == MK_SW3)
    {
        i = 8;
    }

    clcd_print(gear[i], LINE2(12));
}

void main(void) {
    
    init_config();
    
    while(1)
    {
        get_speed();
        
        get_gear();
    }
    
    return;
}
