#include "STC89C5xRC.H"

void Delay500ms(void)	//@11.0592MHz
{
	unsigned char data i, j, k;

	_nop_();
	i = 4;
	j = 129;
	k = 119;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


void main(void) {
	unsigned char i;
	P34 = 1;
	P0=0xff;
	
	/**
	flow led
	*****************
	11111110
	11111101
	11111011
	11110111
	11101111
	11011111
	10111111
	01111111
	*****************
	10111111
	11011111
	11101111
	11110111
	11111011
	11111101

	**/
	while(1) {
		//P00=0;
		//Delay500ms();
		//P00=1;
		//Delay500ms();
		for (i=0;i<8;i++) {
			P0 = (0xff & ~(0x01 << i)); // 从低位到高位移动
			Delay500ms();
		}
		
		for (i=0;i<6;i++) {
			P0 = (0xff & ~(0x40 >> i)); // 从高位到低位移动
			Delay500ms();
		}
	}
}