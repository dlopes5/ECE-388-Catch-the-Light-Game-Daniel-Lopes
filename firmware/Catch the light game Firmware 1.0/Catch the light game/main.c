/*
 * Catch the light game.c
 *
 * Created: 10/11/2020 7:14:26 PM
 * Author : Danny Lopes
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#define F_CPU 16000000
uint8_t score=0;
uint8_t score2=0;
uint8_t scorelight=0;
uint8_t scorelight2=0;

int main(void)
{

	DDRD=0b11111111;// set up all as outputs and one input
	DDRB=0b00111111;
	DDRC=0b00000011;
	DDRE=0<<PINE0;
	PORTE=1<<PINE0;// set up pull up resistor
	// set up interrupt for button checking
	TCCR0A=(0b00<<COM0A0)|(0b00<<COM0B0)|(0b00<<WGM00);
	TCCR0B=(0b0<<FOC0A)|(0b0<<FOC0B)|(0b0<<WGM00)|(0b101<<CS00);
	TCNT0=-65;
	TIMSK0=1<<TOIE0;
	sei();
    while (1) 
    {
		StrobeLights();			
    }
}

ISR(TIMER0_OVF_vect)
{
	TCNT0=-65;
	if(PINE==14&&PORTD & (1<<7))// if the player catches the right light
	{
		PORTD=0xFF;
		PORTB=0xFF;
		_delay_ms(10000);
		if(score>=6)
		{
			score2++;
			scorelight2+=1<<score2-1;
		}
		else
		{
			score++;
			scorelight+=1<<score-1;
		}
		if(score+score2==13)// if the player catches all the lights
		{
			for(int i=0;i<3;i++)
			{
				PORTD=0;
				PORTB=0;
				_delay_ms(10000);
				PORTD=0xFF;
				PORTB=0xFF;
				_delay_ms(10000);
			}
			score=0;// reset and start over
			score2=0;
			scorelight=0;
			scorelight2=0;
		}
	}
	if(PINE==14&&PORTD!=0b10000000)// if the player catches the wrong light
	{
		PORTB=0;// turn off lights
		PORTD=0;
		_delay_ms(10000);
		score=0;// reset scores
		scorelight=0;
		scorelight2=0;
		score2=0;
	}
}

void StrobeLights(void)
{
	if(score<=6)// if the score is above 6 don't bother doing this just light up all leds on portb
	{
		for(int i=score;i<6;i++)// will only strobe LED's minus score LED's
		{
			PORTB=1<<i|scorelight; // keep score LED's on always
			_delay_ms(1000);
		}
	}
		PORTB=scorelight;// keep the scoreLED's on always
		for(int i=score2;i<8;i++)// will only strobe LED's minus score LED's
		{
			PORTD=1<<i|scorelight2;// keep the score LED's on always
			_delay_ms(1000);
		}
		PORTD=scorelight2;
}

