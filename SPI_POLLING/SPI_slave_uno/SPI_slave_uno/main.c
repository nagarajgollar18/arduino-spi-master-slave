#include <avr/io.h>
#include <util/delay.h>
#define DDR_SPI		DDRB
#define DD_SCK		PB5
#define DD_MOSI		PB3
#define DD_MISO		PB4
#define DD_SS		PB2

void SPI_SlaveInit(void);
char SPI_SlaveReceive(void);

int main(void) {
	
	char data;
	DDRC = 1<<PC0;
	SPI_SlaveInit();
	
	while(1)
	{
		//PORTC = 1<<PC0;
		
		data=SPI_SlaveReceive();

		if(data==0xB0)
		{
			PORTC ^= 1<<PC0;
			//_delay_ms(1000);
			
		}
	}
	
}
void SPI_SlaveInit(void)
{
	
	//in case of slave make DD_SCK,DD_MOSI,DD_SS as input
	DDRB &= ~((1<<DD_SCK)|(1<<DD_MOSI)|(1<<DD_SS));
	/* Set MISO output */
	DDR_SPI |= (1<<DD_MISO);
	
	//DORD - sends msb bit sent first
	//MSTR - here selected as slave
	//MODE0 - CPOL and CPHA is 0
	SPCR&=~((1<<DORD)|(1<<MSTR)|(1<<CPOL)|(1<<CPHA));
	
	//SPI clock rate select i.e fosc/64 =16MHz/64 = 0.25MHz or 250KHz
	//SPI2X,SPR0,SPR1 is 1
	SPSR|=(1<<SPI2X);
	SPCR |= (1<<SPE)|(1<<SPR0)|(1<<SPR1);
	
}
char SPI_SlaveReceive(void)
{
	SPDR = 0xA0;
	/* Wait for reception complete */
	while(!(SPSR & (1<<SPIF)));

	return SPDR;
}