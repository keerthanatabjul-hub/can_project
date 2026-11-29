#include <LPC21xx.h>
#include "delay.h"

#define D (1 << 20)          /* DS18B20 DQ = P0.20 */


/*-------------------------------------------
  Reset DS18B20 and detect presence
-------------------------------------------*/
unsigned char ResetDS18b20(void)
{
    unsigned char presence;

    /* Drive bus LOW */
    IODIR0 |= D;
    IOCLR0 = D;

    delay_us(480);

    /* Release bus */
    IODIR0 &= ~D;

    delay_us(60);

    /* DS18B20 presence pulse = LOW */
    if((IOPIN0 & D) == 0)
        presence = 1;
    else
        presence = 0;

    delay_us(420);

    return presence;
}


/*-------------------------------------------
  Read one bit
-------------------------------------------*/
unsigned char ReadBit(void)
{
    unsigned char bit;

    /* Start read slot */
    IODIR0 |= D;
    IOCLR0 = D;

    delay_us(2);

    /* Release line */
    IODIR0 &= ~D;

    delay_us(10);

    /* Sample line */
    if(IOPIN0 & D)
        bit = 1;
    else
        bit = 0;

    delay_us(50);

    return bit;
}


/*-------------------------------------------
  Write one bit
-------------------------------------------*/
void WriteBit(unsigned char Dbit)
{
    IODIR0 |= D;
    IOCLR0 = D;

    if(Dbit)
    {
        /* Write 1 */
        delay_us(6);

        IODIR0 &= ~D;

        delay_us(64);
    }
    else
    {
        /* Write 0 */
        delay_us(60);

        IODIR0 &= ~D;

        delay_us(10);
    }
}


/*-------------------------------------------
  Read one byte
-------------------------------------------*/
unsigned char ReadByte(void)
{
    unsigned char i;
    unsigned char Din = 0;

    for(i=0; i<8; i++)
    {
        if(ReadBit())
        {
            Din |= (1 << i);
        }
    }

    return Din;
}


/*-------------------------------------------
  Write one byte
-------------------------------------------*/
void WriteByte(unsigned char Dout)
{
    unsigned char i;

    for(i=0; i<8; i++)
    {
        WriteBit(Dout & 0x01);

        Dout >>= 1;
    }
}


/*-------------------------------------------
  Read DS18B20 temperature
-------------------------------------------*/
int ReadTemp(void)
{
    unsigned char buff[2];
    int temp;

    if(!ResetDS18b20())
        return -1;

    WriteByte(0xCC);       /* Skip ROM */
    WriteByte(0x44);       /* Convert T */

    delay_ms(750);

    if(!ResetDS18b20())
        return -1;

    WriteByte(0xCC);       /* Skip ROM */
    WriteByte(0xBE);       /* Read Scratchpad */

    buff[0] = ReadByte();  /* Temperature LSB */
    buff[1] = ReadByte();  /* Temperature MSB */

    temp = ((int)buff[1] << 8) | buff[0];

    return temp;
}