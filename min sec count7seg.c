#include<lpc21xx.h>

#define seg_d 0xFF
#define seg_1 1<<8
#define seg_2 1<<9
#define seg_3 1<<10
#define seg_4 1<<11

unsigned char seg_lut[] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xf8,0x80,0x90};

void delay_ms(int ms)
{
	T0PR =15000-1;
	T0TCR=0X01;
	while(T0TC<ms);
	T0TCR=0X03;
	T0TCR=0X00;
}
void fourdigit_display(int,int);
int main()
{
	unsigned char min=0,sec=0;
	IODIR0 = seg_d|seg_1|seg_2|seg_3|seg_4;
	while(1)
	{
			fourdigit_display(sec++,min);
		  if(sec == 60)
			{
			sec = 0;
		  min++;
			}
	}
}
void fourdigit_display(int m,int s)
{
	int dly;
	for(dly=0;dly<40;dly++)
	{
	IOCLR0 = seg_d;
	IOSET0 = seg_lut[m/10];
	IOCLR0 = seg_1;
	delay_ms(5);
	IOSET0 = seg_1;
	
	IOCLR0 = seg_d;
	IOSET0 = seg_lut[m%10];
	IOCLR0 = seg_2;
	delay_ms(5);
	IOSET0 = seg_2;
	
	IOCLR0 = seg_d;
	IOSET0 = seg_lut[s/10];
	IOCLR0 = seg_3;
	delay_ms(5);
	IOSET0 = seg_3;
	
	IOCLR0 = seg_d;
	IOSET0 = seg_lut[s%10];
	IOCLR0 = seg_4;
	delay_ms(5);
	IOSET0 = seg_4;
}
}

