#define SEG_A PA0
#define SEG_B PA1
#define SEG_C PA2
#define SEG_D PA3
#define SEG_E PA4
#define SEG_F PA5
#define SEG_G PA6

#define DIG1 PB0
#define DIG2 PB1
#define DIG3 PB2

#define INPUT_1 PB3
#define INPUT_2 PA7

#include <stdbool.h>
#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

const char DIGITS[] = {DIG1, DIG2, DIG3};
const char SEGMENTS[] = {SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G};
int speed_variants[] = {0, 25, 50, 75, 100};
int stage = 0;
int is_waiting = 0;
int is_reverse = 0;
int current_speed = 0;

#define EMPTY 10
char segmented_speed[] = {EMPTY, EMPTY, 0};


void update_current_speed()
{
    current_speed = speed_variants[stage];
}

void set_speed(int n)
{
  for (uint32_t i = 0; i < 3; i++)
  {
    if (n != 0)
    {
      segmented_speed[2 - i] = n % 10;
      n /= 10;
    }
    else if (i == 0 && n == 0)
      segmented_speed[2 - i] = 0;
    else
      segmented_speed[2 - i] = EMPTY;
  }
}

void digits_off()
{
  for (uint32_t i = 0; i < 3; i++)
  {
    PORTB |= (1 << DIGITS[i]);
  }
}

void digit_on(uint32_t index)
{
  PORTB &= ~(1 << DIGITS[index]);
}

void segment_on(uint32_t index)
{
  PORTA |= (1 << SEGMENTS[index]);
}

void segments_on(uint32_t *needed_segments, uint32_t needed_size)
{
  for (uint32_t i = 0; i < needed_size; i++)
  {
    PORTA |= (1 << SEGMENTS[needed_segments[i]]);
  }
}

void segments_off()
{
  for (uint32_t i = 0; i < 7; i++)
    PORTA &= ~(1 << SEGMENTS[i]);
}

void show_number(char symb)
{
  segments_off();
  uint32_t *needed_segments;
  switch (symb)
  {
  case 0:
    needed_segments = (uint32_t[6]){0, 1, 2, 3, 4, 5};
    segments_on(needed_segments, 6);
    break;
  case 1:
    needed_segments = (uint32_t[2]){1, 2};
    segments_on(needed_segments, 2);
    break;
  case 2:
    needed_segments = (uint32_t[5]){0, 1, 6, 4, 3};
    segments_on(needed_segments, 5);
    break;
  case 5:
    needed_segments = (uint32_t[5]){0, 2, 3, 5, 6};
    segments_on(needed_segments, 5);
    break;
  case 7:
    needed_segments = (uint32_t[3]){0, 1, 2};
    segments_on(needed_segments, 3);
    break;
  case '-':
    needed_segments = (uint32_t[1]){6};
    segments_on(needed_segments, 1);
    break;
  case EMPTY:
    break;
  default:
    needed_segments = (uint32_t[1]){6};
    segments_on(needed_segments, 1);
    break;
  }
}

void display()
{
  for (uint32_t i = 0; i < 3; i++)
  {
    digits_off();
    digit_on(i);
    if (is_reverse && i == 0)  // минус только на первой цифре
        show_number('-');
    else
        show_number(segmented_speed[i]);
    _delay_ms(5);
  }
}

int main(void)
{
  for (uint32_t i = 0; i < 7; i++)
    DDRA |= (1 << SEGMENTS[i]);
  for (uint32_t i = 0; i < 3; i++)
    DDRB |= (1 << DIGITS[i]);
  digits_off();

  DDRB &= ~(1 << INPUT_1);
  PORTB |= (1 << INPUT_1);
  DDRA &= ~(1 << INPUT_2);
  PORTA |= (1 << INPUT_2);
  _delay_ms(5);
  set_speed(0);

  while (1)
  {
    display();
    if ((PINB & (1 << INPUT_1)) != 0 && (PINA & (1 << INPUT_2)) == 0)
    {
      
           
        if (stage < 4 && !is_waiting)
        {
            stage += 1;
            set_speed(speed_variants[stage]);  // обновляем цифры
            is_waiting = 1;
        }
    
    
    }
    else if ((PINB & (1 << INPUT_1)) == 0 && (PINA & (1 << INPUT_2)) != 0)
    {
      
         
        if (stage > 0 && !is_waiting)
        {
            stage -= 1;
            set_speed(speed_variants[stage]);  // обновляем цифры
            is_waiting = 1;
        }
    
    }
   else if ((PINB & (1 << INPUT_1)) == 0 && (PINA & (1 << INPUT_2)) == 0)
    {
        if (!is_waiting)
        {
            is_reverse = !is_reverse;  // toggle
            is_waiting = 1;
        }
    }
    else
    {
        is_waiting = 0;  // кнопки отпущены
    }

    _delay_ms(2);
  }
}