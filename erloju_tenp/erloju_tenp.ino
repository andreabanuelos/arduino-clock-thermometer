/*##############################################################################
 ERLOJU - TENP: adjustable clock + thermometer for Arduino UNO
 Authors: Andrea Bañuelos and Nahia Hormaza (UPV/EHU)

 Hardware:
 * Arduino UNO
 * LCD Shield 16x2 (HD44780) with 5 buttons
 * LM35 temperature sensor on A5 (10 mV/°C)

 LCD -> ARDUINO: RS 7, Enable 6, D4 5, D5 4, D6 3, D7 2, R/W GND, backlight 9

 Buttons:
 * Real board: the 5 shield buttons share analog input A0 (resistor ladder)
 * Tinkercad:  one push button per analog input, A0..A4
 Comment out SIMULATOR below to run it on the real board.

 Pin mapping and LCD set-up based on the "LCD Shield for Arduino 16x2"
 test sketch by Mirko Prosseda (Microbot, 2018).
##############################################################################*/

#include <LiquidCrystal.h>

#define SIMULATOR   // Tinkercad: one button per input (A0..A4)

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const int ledPin  = 9;    // backlight
const int tenpPin = A5;   // LM35

#ifdef SIMULATOR
const int botoiPinak[5] = {A0, A1, A2, A3, A4};
#else
const int inputPin = A0;  // buttons array analog input
#endif

/* PANTAILAK */
enum { PORTADA = 0, MENUA = 1, ERLOJUA = 2, DOIKETA = 3, TENPERATURA = 4 };

/* ERLOJUKO ALDAGAIAK */
uint8_t hh = 0;
uint8_t mm = 0;
uint8_t ss = 0;
unsigned long aurrekoMillis = 0;

/* TENPERATURAKO ALDAGAIAK */
unsigned long aurrekoTenp = 0;
float         tenpC = 0.0;

uint8_t pantaila = PORTADA;
uint8_t elementua = 0;      // doitzeko elementua (0 = hh, 1 = mm, 2 = ss)
uint8_t aurrekoBotoia = 0;
uint8_t pultsatuta = 0;

/* DOIKETAKO KLISKA (400 ms) */
unsigned long aurrekoKliska = 0;
uint8_t       kliskOn = 1;  // 1 = ikusten da, 0 = ez da ikusten

/* Sakatuta dagoen botoia itzultzen du (1-5), edo 0 bat ere ez badago */
uint8_t irakurriBotoia()
{
#ifdef SIMULATOR
  for (uint8_t i = 0; i < 5; i++)
    if (analogRead(botoiPinak[i]) > 950)
      return i + 1;
  return 0;
#else
  uint16_t balioa = analogRead(inputPin);
  if (balioa < 100) return 1;
  if (balioa > 150 && balioa < 250) return 2;
  if (balioa > 370 && balioa < 470) return 3;
  if (balioa > 570 && balioa < 670) return 4;
  if (balioa > 770 && balioa < 870) return 5;
  return 0;
#endif
}

void irakurriTenperatura()
{
  int tentsioAnalogikoa = analogRead(tenpPin);
  float tentsioa = tentsioAnalogikoa * (5.0 / 1023.0);
  tenpC = tentsioa * 100.0;
}

/* Bi digitutan idazten du zenbakia (adib. 7 -> "07") */
void idatziBiDigitu(uint8_t zenbakia)
{
  if (zenbakia < 10)
    lcd.print('0');
  lcd.print(zenbakia);
}

/* Erlojura sartzean kontaketa orain hasten da (bestela jauzi egiten du) */
void joanErlojura()
{
  pantaila = ERLOJUA;
  aurrekoMillis = millis();
}

void hasiKliska()
{
  kliskOn = 1;
  aurrekoKliska = millis();
}

void setup()
{
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, HIGH);
  lcd.begin(16, 2);
  irakurriTenperatura();
  aurrekoTenp = millis();
}

void loop()
{
  /* BOTOIAK: botoia sakatzen den unean bakarrik erreakzionatu */
  uint8_t botoia = irakurriBotoia();
  pultsatuta = 0;
  if (botoia != 0 && aurrekoBotoia == 0)
    pultsatuta = botoia;
  aurrekoBotoia = botoia;

  /* KRONOAREN FUNTZIONAMENDUA */
  if (pantaila == ERLOJUA && millis() - aurrekoMillis >= 1000)
  {
    aurrekoMillis += 1000;
    ss++;
    if (ss >= 60) { ss = 0; mm++; }
    if (mm >= 60) { mm = 0; hh++; }
    if (hh >= 24) hh = 0;
  }

  /* TERMOMETROAREN FUNTZIONAMENDUA (segunduro) */
  if (millis() - aurrekoTenp >= 1000)
  {
    aurrekoTenp += 1000;
    irakurriTenperatura();
  }

  /* PANTAILARATU */
  switch (pantaila)
  {
    case PORTADA:
      lcd.setCursor(0, 0);
      lcd.print(" ERLOJU - TENP  ");
      lcd.setCursor(0, 1);
      lcd.print("Andrea eta Nahia");
      if (pultsatuta == 3)
        pantaila = MENUA;
      break;

    case MENUA:
      lcd.setCursor(0, 0);
      lcd.print("1- ERLOJUA      ");
      lcd.setCursor(0, 1);
      lcd.print("2- TENPERATURA  ");
      if (pultsatuta == 1)
        joanErlojura();
      else if (pultsatuta == 2)
        pantaila = TENPERATURA;
      else if (pultsatuta == 5)
        pantaila = PORTADA;
      break;

    case ERLOJUA:
      lcd.setCursor(0, 0);
      lcd.print("KRONO   ");
      idatziBiDigitu(hh);
      lcd.print(':');
      idatziBiDigitu(mm);
      lcd.print(':');
      idatziBiDigitu(ss);
      lcd.setCursor(0, 1);
      lcd.print("1:doitu 5:atzera");
      if (pultsatuta == 1)
      {
        pantaila = DOIKETA;
        elementua = 0;
        hasiKliska();
      }
      else if (pultsatuta == 5)
        pantaila = MENUA;
      break;

    case DOIKETA:
      /* doitzen ari garen eremuak klisk egiten du */
      if (millis() - aurrekoKliska >= 400)
      {
        aurrekoKliska = millis();
        kliskOn = !kliskOn;
      }
      lcd.setCursor(0, 0);
      lcd.print("DOITU: ");
      if (elementua == 0 && !kliskOn) lcd.print("  "); else idatziBiDigitu(hh);
      lcd.print(':');
      if (elementua == 1 && !kliskOn) lcd.print("  "); else idatziBiDigitu(mm);
      lcd.print(':');
      if (elementua == 2 && !kliskOn) lcd.print("  "); else idatziBiDigitu(ss);
      lcd.print(' ');
      lcd.setCursor(0, 1);
      lcd.print("1:+ 2:- 3:> 4:OK");

      switch (pultsatuta)
      {
        case 1:  // +
          if (elementua == 0)      hh = (hh + 1) % 24;
          else if (elementua == 1) mm = (mm + 1) % 60;
          else                     ss = (ss + 1) % 60;
          hasiKliska();
          break;

        case 2:  // -
          if (elementua == 0)      hh = (hh == 0) ? 23 : hh - 1;
          else if (elementua == 1) mm = (mm == 0) ? 59 : mm - 1;
          else                     ss = (ss == 0) ? 59 : ss - 1;
          hasiKliska();
          break;

        case 3:  // hurrengo eremua
          elementua = (elementua + 1) % 3;
          hasiKliska();
          break;

        case 4:  // OK (5 botoiak ez du atzera egiten hemen)
          hasiKliska();
          joanErlojura();
          break;

        default:
          break;
      }
      break;

    case TENPERATURA:
      lcd.setCursor(0, 0);
      lcd.print("TENP  ");
      lcd.print(tenpC, 1);
      lcd.print((char)223);  // ° ikurra
      lcd.print("C    ");
      lcd.setCursor(0, 1);
      lcd.print("5: ATZERA       ");
      if (pultsatuta == 5)
        pantaila = MENUA;
      break;
  }
}
