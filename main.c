
#define B_On PB0
#define B_Up PB1
#define B_Down PB3
#define B_Reverse PB2
#define Chain PA0
#define Speed1 PA1
#define Speed2 PA2
#define Speed3 PA3
#define Speed4 PA4
#define Reverse PA5
#define Logic_1 PA6
#define Logic_2 PA7
#define CMD_IDLE     1,1
#define CMD_UP       0,1
#define CMD_DOWN     1,0
#define CMD_REVERSE  0,0

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

int on_off_trigger = 0;
int count = 0;
int speed = 1;
int reverse = 0;



void On_func(int count)
{
  switch (count)
  {
  case 0:
    PORTA ^= (1<<Chain); // переключаем состояние прямой цепи
    break;
  case 1:
    PORTA ^= (1<<Chain); // переключаем состояние прямой цепи
    break;
  
  default:
    break;
  }
}

void Speed_up_func(int count)
{
  switch (count)
  {
  case 1:
    PORTA ^= (1<<Speed1); // переключаем состояние цепи первой скорости
    break;
  case 2:
    PORTA ^= (1<<Speed2);
    break;
  case 3:
    PORTA ^= (1<<Speed3);
    break;
  case 4: 
    PORTA ^= (1<<Speed4);;
    break;

  default:
    break;
  }
}

void Reverse_func(int count)
{
  switch (count)
  {
    case 0:
      PORTA ^= (1<<Chain);  // переключаем состояние прямой цепи, чтобы не замкнуть цепь
      PORTA ^= (1<<Reverse); // переключаем состояние обратной цепи
      break;
    case 1:
      PORTA ^= (1<<Reverse); // переключаем состояние обратной цепи, чтобы не замкнуть цепь
      PORTA ^= (1<<Chain); // переключаем состояние прямой цепи
      break;
    

    default:
    break;
  }
}

void Send_command(uint8_t l1, uint8_t l2)
{
  // установить команду
  if (l1)
    PORTA |= (1 << Logic_1);
  else
    PORTA &= ~(1 << Logic_1);

  if (l2)
    PORTA |= (1 << Logic_2);
  else
    PORTA &= ~(1 << Logic_2);

  _delay_ms(30);   // держим сигнал

  // вернуть в idle
  PORTA |= (1 << Logic_1); 
  PORTA |= (1 << Logic_2); 
}

ISR(PCINT1_vect)
{
   _delay_ms(50); // антидребезг
    if ( (PINB & (1<<B_On)) == 0) // если нажата кнопка on/off
    {
      if (count%2 == 0) 
      { 
        on_off_trigger=1;
        count++;
        On_func(on_off_trigger);
        Speed_up_func(speed);
        Send_command(CMD_UP);  
        while ( (PINB & (1<<B_On)) == 0 ) {} // ждём отпускания 
      }
      else 
      { if (reverse==1) 
        {
          Reverse_func(reverse);
          Send_command(CMD_REVERSE);
          _delay_ms(50);
        }
          // сброс табло
        for (int i = 0; i < 4; i++)   // максимум 4 шага вниз
         {
          Send_command(CMD_DOWN);
          _delay_ms(50);
          Send_command(CMD_IDLE);
          _delay_ms(50);
         }
        
        reverse = 0;
        on_off_trigger=0;
        count++;
        On_func(on_off_trigger);
        Speed_up_func(speed);
        speed=1;
        Send_command(CMD_IDLE);  

        while ( (PINB & (1<<B_On)) == 0 ) {} // ждём отпускания
      }
    }
    
    if ( (PINB & (1<<B_Up)) == 0) //  если нажата кнопка увеличения скорости
    { if (speed<4 && on_off_trigger==1)
      {
        Speed_up_func(speed);
        speed++;
        Speed_up_func(speed);
        Send_command(CMD_UP);   
        while ( (PINB & (1<<B_Up)) == 0 ) {} // ждём отпускания
      }
    }
    
    if ( (PINB & (1<<B_Down)) == 0) // если нажата кнопка уменьшения скорости
    {
      if (speed>1 && on_off_trigger==1)
      {
          Speed_up_func(speed);
          speed--;
          Speed_up_func(speed);
          Send_command(CMD_DOWN);  
         while ( (PINB & (1<<B_Down)) == 0 ) {} // ждём отпускания
        
      }
    }

    if ( (PINB & (1<<B_Reverse)) == 0) // если нажата кнопка реверса
    { if (on_off_trigger==1)
      { if (reverse==0)
          {
            Reverse_func(reverse);
            reverse = 1;
          }
        else 
          {
            Reverse_func(reverse);
            reverse =0 ;
          }
        Send_command(CMD_REVERSE);  
         while ( (PINB & (1<<B_Reverse)) == 0 ) {} // ждём отпускания 
      }
    }
    
    


}
int main(void)
{
  // пины кнопок
  DDRB &= ~((1 << B_On) | (1 << B_Up)| (1 << B_Down)| (1 << B_Reverse)); // входы

  PORTB |= (1 << B_On); // подтянуты
  PORTB |= (1 << B_Up);
  PORTB |= (1 << B_Down); // подтянуты
  PORTB |= (1 << B_Reverse);
   // пин выход
   DDRA |= (1<<Chain); // выход
   PORTA &= ~(1<<Chain); // выключен

   DDRA |= (1<<Speed1); // выход
   PORTA &= ~(1<<Speed1); // выключен

   DDRA |= (1<<Speed2); // выход
   PORTA &= ~(1<<Speed2); // выключен

   DDRA |= (1<<Speed3); // выход
   PORTA &= ~(1<<Speed3); // выключен

   DDRA |= (1<<Speed4); // выход
   PORTA &= ~(1<<Speed4); // выключен

   DDRA |= (1<<Reverse); // выход
   PORTA &= ~(1<<Reverse); // выключен

   DDRA |= (1<<PA6);      // выход
   PORTA &= ~(1<<PA6);    // выключен

   DDRA |= (1<<PA7);      // выход
   PORTA &= ~(1<<PA7);    // выключен


  GIMSK |= (1<<PCIE1); // разрешаем внешние прерывания.
  PCMSK1 |= (1<<B_On); 
  PCMSK1 |= (1<<B_Up);
  PCMSK1 |= (1<<B_Down);
  PCMSK1 |= (1<<B_Reverse);// разрешаем по маске прерывания на ногак кнопок
  sei(); // Разрешаем прерывания глобально: SREG |= (1<<SREG_I)
  // наяальное состояние (для второго чипа)
  Send_command(1,1);
  // настройка прерываний
  while (1)
  {
   
  }
}