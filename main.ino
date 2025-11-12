#include "includes.h"
#include "Controler.h"
#include "LCD.h"
Controler controler;
LcdDisplay display(controler);

void setup() {
  // put your setup code here, to run once:

  display.init();
}


void loop() {
  // put your main code here, to run repeatedly:
  controler.controler_update();
  display.pokazStatus();
}