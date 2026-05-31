#include "stm32f10x.h"
#include "gpio.h"
#include <stdbool.h>

/* ===== 7-seg: PA0..PA7 ===== */
#define SEG_A  A0
#define SEG_B  A1
#define SEG_C  A2
#define SEG_D  A3
#define SEG_E  A4
#define SEG_F  A5
#define SEG_G  A6
#define SEG_DP A7

/* ===== 2 dugmeta na PORT A (slobodni pinovi) =====
   Promijeni ako ih staviš na druge pinove.
*/
#define BTN_8   A14   // klik -> krene od 8
#define BTN_5   A15   // klik -> krene od 5

/* Profesorov delay */
void delayMs(int ms);

/* Mapiranje cifara 0-9 na segmente (a b c d e f g).
   1 = segment upaljen (common cathode logika).
*/
int brojevi7seg[10] = {
    0b1111110, /*0*/
    0b0110000, /*1*/
    0b1101101, /*2*/
    0b1111001, /*3*/
    0b0110011, /*4*/
    0b1011011, /*5*/
    0b1011111, /*6*/
    0b1110000, /*7*/
    0b1111111, /*8*/
    0b1111011  /*9*/
};

void prikaziBroj(int n)
{
    int p;

    if(n < 0) n = 0;
    if(n > 9) n = 9;

    p = brojevi7seg[n];

    digitalWrite(SEG_A, (p & 0b1000000) ? HIGH : LOW);
    digitalWrite(SEG_B, (p & 0b0100000) ? HIGH : LOW);
    digitalWrite(SEG_C, (p & 0b0010000) ? HIGH : LOW);
    digitalWrite(SEG_D, (p & 0b0001000) ? HIGH : LOW);
    digitalWrite(SEG_E, (p & 0b0000100) ? HIGH : LOW);
    digitalWrite(SEG_F, (p & 0b0000010) ? HIGH : LOW);
    digitalWrite(SEG_G, (p & 0b0000001) ? HIGH : LOW);

    digitalWrite(SEG_DP, LOW); // tacka ugašena
}

int main(void)
{
    /* ===== setup segmenata ===== */
    pinMode(SEG_A, OUTPUT);
    pinMode(SEG_B, OUTPUT);
    pinMode(SEG_C, OUTPUT);
    pinMode(SEG_D, OUTPUT);
    pinMode(SEG_E, OUTPUT);
    pinMode(SEG_F, OUTPUT);
    pinMode(SEG_G, OUTPUT);
    pinMode(SEG_DP, OUTPUT);

    /* ===== setup dugmadi ===== */
    pinMode(BTN_8, INPUT);
    pinMode(BTN_5, INPUT);

    int sekunde = 0;
    bool running = false;

    /* edge varijable (kao tvoje stanje) */
    bool st8 = false;
    bool st5 = false;

    int v8, v5;

    prikaziBroj(sekunde);

    while(1)
    {
        /* citaj dugmad */
        v8 = digitalRead(BTN_8);
        v5 = digitalRead(BTN_5);

        /* BTN_8: klik -> postavi 8 i odmah start */
        if(v8 == true && st8 == false)
        {
            sekunde = 8;
            running = true;
            st8 = true;
            prikaziBroj(sekunde);
        }
        if(v8 == false) st8 = false;

        /* BTN_5: klik -> postavi 5 i odmah start */
        if(v5 == true && st5 == false)
        {
            sekunde = 5;
            running = true;
            st5 = true;
            prikaziBroj(sekunde);
        }
        if(v5 == false) st5 = false;

        /* odbrojavanje */
        if(running == true && sekunde > 0)
        {
            /* 1 sekunda = 100 x 10ms, i usput možemo reagovati na novi klik */
            for(int i = 0; i < 100; i++)
            {
                delayMs(10);

                /* ako neko pritisne dugme usred cekanja, neka odmah resetuje */
                v8 = digitalRead(BTN_8);
                v5 = digitalRead(BTN_5);

                if(v8 == true) { sekunde = 8; running = true; prikaziBroj(sekunde); break; }
                if(v5 == true) { sekunde = 5; running = true; prikaziBroj(sekunde); break; }
            }

            /* ako nije resetovano u petlji, nastavi normalno */
            if(sekunde > 0)
            {
                sekunde--;
                prikaziBroj(sekunde);

                if(sekunde == 0) running = false;
            }
        }
        else
        {
            delayMs(10);
        }
    }
}