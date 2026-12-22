// Runs the sketch on a PC with fake time, buttons and LCD, and checks the screens.
#include <cstdio>
#include <cstdint>
#include <string>

#define A0 14
#define A1 15
#define A2 16
#define A3 17
#define A4 18
#define A5 19
#define OUTPUT 1
#define HIGH 1

static unsigned long now = 0;
static int pressed = -1;          // index of the pressed button (0..4), -1 = none
static int lm35Raw = 47;          // ~23 °C

unsigned long millis() { return now; }
void pinMode(int, int) {}
void digitalWrite(int, int) {}
int analogRead(int pin) {
  if (pin == A5) return lm35Raw;
  return (pin - A0 == pressed) ? 1023 : 0;
}

#include "../erloju_tenp/erloju_tenp.ino"

static int failures = 0;

static void run(unsigned long ms) { for (unsigned long i = 0; i < ms; i++) { loop(); now++; } }
static void press(int button) { pressed = button - 1; run(60); pressed = -1; run(60); }
static void expect(const char *what, const char *l1, const char *l2) {
  bool ok = lcd.line(0) == l1 && lcd.line(1) == l2;
  printf("%s %-34s |%s|%s|\n", ok ? "PASS" : "FAIL", what, lcd.line(0).c_str(), lcd.line(1).c_str());
  if (!ok) { printf("     expected                           |%s|%s|\n", l1, l2); failures++; }
}

int main() {
  setup();
  run(100);
  expect("cover on start-up", " ERLOJU - TENP  ", "Andrea eta Nahia");
  press(3);
  expect("button 3 opens the menu", "1- ERLOJUA      ", "2- TENPERATURA  ");
  run(2000); press(1); run(3500);
  expect("clock counts seconds", "KRONO   00:00:03", "1:doitu 5:atzera");
  press(5); run(10000); press(1); run(300);
  expect("clock does not jump after menu", "KRONO   00:00:03", "1:doitu 5:atzera");
  press(1);
  expect("button 1 opens adjust mode", "DOITU: 00:00:03 ", "1:+ 2:- 3:> 4:OK");
  run(400);
  expect("selected field blinks", "DOITU:   :00:03 ", "1:+ 2:- 3:> 4:OK");
  press(1); press(1); press(3); press(2); press(4); run(100);
  expect("+ + > - OK sets 02:59:03", "KRONO   02:59:03", "1:doitu 5:atzera");
  press(5); press(2); run(1100);
  expect("LM35 reading shown in C", "TENP  23.0*C    ", "5: ATZERA       ");
  press(5); press(5);
  expect("button 5 goes back", " ERLOJU - TENP  ", "Andrea eta Nahia");

  printf("\n%s\n", failures ? "SOME TESTS FAILED" : "All tests passed");
  return failures ? 1 : 0;
}
