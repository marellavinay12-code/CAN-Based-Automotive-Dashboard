
#include "header.h"

#define     SPEED_MSG_ID            0x10
#define     GEAR_MSG_ID             0x20
#define     RPM_MSG_ID              0x30
#define     ENG_TEMP_MSG_ID         0x40
#define     INDICATOR_MSG_ID        0x50

static int i = 0;

uint16_t msg_id;

uint8_t data[8];

uint8_t len = 0;

uint8_t speed[3];

uint8_t gear_rec[3];

void init_config(void)
{
    init_adc();
    init_matrix_keypad();
    init_clcd();
    
    init_can();
    
//    clcd_print("SPEED", LINE1(0));
//    clcd_print("GEAR", LINE1(11));
}

void get_speed(void)
{
    int sp = (read_adc(CH4) * 99UL) / 1023;
    
    speed[0] = sp / 10 + '0';
    speed[1] = sp % 10 + '0';
    speed[2] = '\0';
    
    msg_id = RPM_MSG_ID;
    
//    data[2] = '\0';
    
    can_transmit(msg_id, speed, 2);
    
    __delay_ms(80);
    
//    can_receive(&msg_id, data, &len);
//    
////    if(msg_id == RPM_MSG_ID)
////    {
////        data[2] = '\0';
////        
////        clcd_print(data, LINE2(0));
////    }
//    
//        
//    clcd_print(data, LINE2(0));
}

const unsigned char gear_labels[9][3] = {"ON","GN","G1","G2","G3","G4","G5","GR","C_"};

void get_gear(void)
{
    unsigned char key = read_switches(STATE_CHANGE);

    if(key == MK_SW1)
    {
        if(i == 8)
        {
            i = 1;
        }
        else if(i < 7)
        {
            ++i;
        }
        
    }
    else if(key == MK_SW2)
    {
        if(i == 8)
        {
            i = 1;
        }
        else if(i > 1)
            i--;
    }
    else if(key == MK_SW3)
    {
        i = 8;
    }
    
//    gear_rec[len] = '\0';
    
    can_transmit(0x20, gear_labels[i], 2);
    
    __delay_ms(80);     
//    while(TXB0REQ);
    
//    can_receive(&msg_id, gear_rec, &len);
//    
//    gear_rec[len] = '\0';
//    clcd_print(gear_rec, LINE2(12));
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
