
#include "header.h"

void init_config(void)
{
    init_clcd();
    TRISB = TRISB & 0x3C;
    init_can();
}

uint16_t msg_id;

uint8_t len;

unsigned char data[8];

unsigned long int delay = 0;
unsigned char indicator_mode = 2;
unsigned char led_state = 0;


void main(void)
{
    init_config();

    clcd_print("RPM GR SP IND ", LINE1(0));

    while (1)
    {
        can_receive(&msg_id, data, &len);

        if (len < 8)
            data[len] = '\0';

        if (msg_id == SPEED_MSG_ID)
        {
            clcd_print(data, LINE2(0));
        }
        else if (msg_id == GEAR_MSG_ID)
        {
            clcd_print(data, LINE2(3));
        }
        else if (msg_id == RPM_MSG_ID)
        {
            clcd_print(data, LINE2(7));
        }
        else if (msg_id == INDICATOR_MSG_ID && len > 0)
        {
            if (data[0] == '1')
            {
                indicator_mode = 1;
                clcd_print("<--", LINE2(11));
            }
            else if (data[0] == '2')
            {
                indicator_mode = 2;
                clcd_print("OFF", LINE2(11));
            }
            else if (data[0] == '3')
            {
                indicator_mode = 3;
                clcd_print("-->", LINE2(11));
            }
        }

        /* LED blinking logic */

        if (indicator_mode == 1 || indicator_mode == 3)
        {
            if (delay++ < 10000)
            {
                // Maintain current LED state
            }
            else if (delay < 20000)
            {
                led_state = 0;
            }
            else
            {
                delay = 0;
                led_state = 1;
            }

            if (indicator_mode == 1)
            {
                RB0 = led_state;
                RB1 = led_state;

                RB6 = 0;
                RB7 = 0;
            }
            else if (indicator_mode == 3)
            {
                RB6 = led_state;
                RB7 = led_state;

                RB0 = 0;
                RB1 = 0;
            }
        }
        else
        {
            delay = 0;
            led_state = 0;

            RB0 = 0;
            RB1 = 0;
            RB6 = 0;
            RB7 = 0;
        }
    }
}
