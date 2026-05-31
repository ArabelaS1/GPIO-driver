#include "gpio.h"

//--------------FN---------------
void pinMode(int pin, int mode)
{
	if(pin<16)
	{
		RCC->APB2ENR|=RCC_APB2ENR_IOPAEN;
		// A=APB2ENR -32 bitnni regista
		// B=RCC_APB2ENR_IOPAEN -konstanta 4
		//A=A|B;
		/*
		0000 0000 0000 0000 0000 0000 0000 0000 
	| 0000 0000 0000 0000 0000 0000 0000 0100
--------------------------------------------
	  0000 0000 0000 0000 0000 0000 0000 0100	
	
		*/
		//ali ovo radi sldece na mjeto koje je odgovorno
		//za pin A0 ovom linijom cu upisati 
		//0000
		if(mode==INPUT){
	if(pin<8){//CRL za pinove 0-7
	  GPIOA->CRL&=~(15<<(pin*4));		//OCISTIMO prethodnu konfig pina,             
		GPIOA->CRL|=(4<<(pin*4)); //upisemo 0100 jer je to input config
}
}
 if(mode==OUTPUT){
		GPIOA->CRL&=~(15<<pin*4);
			//A=A|B;
		/*
		0000 0000 0000 0000 0000 0000 0000 0000  CRL 
	& 0000 0000 0000 0000 0000 0000 0000 0000
--------------------------------------------
	  0000 0000 0000 0000 0000 0000 0000 0000	
	 */
	 //sada mi treba linija koda koje ce 
	 //upisati sldece
	 //0011
	 GPIOA->CRL|=(3<<pin*4);
 }
	 			//A=A|B;
		/*
		0000 0000 0000 0000 0000 0000 0000 0000  CRL 
	| 0000 0000 0000 0000 0000 0000 0000 0011
--------------------------------------------
	  0000 0000 0000 0000 0000 0000 0000 0011	
	 */
	}


}
void digitalWrite(int pin, int value)
{
	//ako je value HIGH ukljic ako je VAlUe LOW isklju
	if(value==HIGH)
	{
		GPIOA->ODR|=(1<<(pin));
	}
	if(value==LOW)
	{
		GPIOA->ODR&=~(1<<(pin));
	}



}
bool digitalRead(int pin){
if(GPIOA->IDR & (1<<pin)){
	return true;
}
else{
	return false;
}
}

//----------END FN---------------
