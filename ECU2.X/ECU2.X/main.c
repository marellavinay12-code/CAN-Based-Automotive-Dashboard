
#include "header.h"

unsigned char rpm_str[5];

unsigned char ssd_value[10] =
{
    ZEROO, ONE, TWO, THREE, FOUR,
    FIVE, SIX, SEVEN, EIGHT, NINE
};

unsigned char ssd[4] = {ZEROO, ZEROO, ZEROO, ZEROO};

uint16_t msg_id;
uint8_t len;

uint8_t data[8];
uint8_t data_led[8];

uint8_t flag = '2';
uint8_t prev_flag = 5;

unsigned long int delay = 0;


void init_config(void)
{
    TRISB = TRISB & 0x0C;
    PORTB = 0x00;

    init_adc();
    init_dkp();
    init_ssd();
    init_can();
}


void read_rpm(void)
{
    int rpm = (read_ADC(0x04) / 10.23) * 60;

    rpm_str[0] = (rpm / 1000) + 48;
    rpm_str[1] = ((rpm / 100) % 10) + 48;
    rpm_str[2] = ((rpm / 10) % 10) + 48;
    rpm_str[3] = (rpm % 10) + 48;

    rpm_str[4] = '\0';

    can_transmit(RPM_MSG_ID, rpm_str, 4);

}


void get_IND(void)
{
    char key = read_dkp();
    
    if(key == SW1)
    {
        if(flag != '1')
        {
            PORTB = 0;
        }
        
        flag = '1';
    }
    else if(key == SW3)
    {
        if(flag != '3')
        {
            PORTB = 0;
        }
        
        flag = '3';
    }
    else if(key == SW2)
    {
        flag = '2';
    }
    
    if(flag != prev_flag)
    {
        prev_flag = flag;
        can_transmit(INDICATOR_MSG_ID, &flag, 1);
        
//        can_receive(&msg_id, data_led, &len);
        
        
    }
           
}


void main(void)
{
    init_config();

    while(1)
    {
        read_rpm();

        get_IND();
    }
}
