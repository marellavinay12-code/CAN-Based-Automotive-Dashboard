
#ifndef ECU_2
#define ECU_2

#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 200000UL

// ADC channels
#define CH4 0x04

// Seven segment display patterns
#define ZEROO   0xE7
#define ONE     0x21
#define TWO     0xCB
#define THREE   0x6B
#define FOUR    0x2D
#define FIVE    0x6E
#define SIX     0xEE
#define SEVEN   0x23
#define EIGHT   0xEF
#define NINE    0x6F

// Keypad switches
#define SW1     0x0E
#define SW2     0x0D
#define SW3     0x0B

// CAN message IDs
#define RPM_MSG_ID       0x30
#define INDICATOR_MSG_ID 0x50

#define CAN_SET_OPERATION_MODE_NO_WAIT(mode) \
{                                             \
    CANCON &= 0x1F;                           \
    CANCON |= mode;                           \
}

// Function declarations
void init_config(void);

void init_adc(void);
unsigned short read_ADC(unsigned char channel);

void init_dkp(void);
unsigned char read_dkp(void);

void init_ssd(void);
void display_ssd(unsigned char data[]);

void init_can(void);

void can_transmit(uint16_t msg_id, const uint8_t *data, uint8_t len);

void can_receive(uint16_t *msg_id, uint8_t *data, uint8_t *len);

void read_rpm(void);
void get_IND(void);

#endif