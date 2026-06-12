#include "lcd.h"
#include "buzzer.h"
#include "golden.h"
#include "keyboardcat.h"
#include "alltoowell.h"
#include "harrypotter.h"
#include "states.h"

// Pinos do LCD conectados ao Arduino
const int pin_RS = 8;
const int pin_EN = 9;
const int pin_d4 = 4;
const int pin_d5 = 5;
const int pin_d6 = 6;
const int pin_d7 = 7;
const int pin_BL = 10;

// Pino do Buzzer
const int buzzerPin = 12;

// Pino do botão (conectado ao pino com suporte a interrupção INT1)
const int buttonPin = 3;

// Pino dos LEDs
int ledB1 = 14, ledG1 = 15, ledR1 = 16, ledB2 = 17, ledG2 = 18, ledR2 = 19;

// Instancia o LCD e o Buzzer de forma separada
LcdHardware lcdHardware(pin_RS, pin_EN, pin_d4, pin_d5, pin_d6, pin_d7);
BuzzerHardware buzzerHardware(buzzerPin, ledB1, ledG1, ledR1, ledB2, ledG2, ledR2);

// Instancia as músicas
Golden golden(lcdHardware, buzzerHardware);
KeyboardCat keyboardcat(lcdHardware, buzzerHardware);
AllTooWell allTooWell(lcdHardware, buzzerHardware);
HarryPotter harryPotter(lcdHardware, buzzerHardware);

// Instancia a máquina de estados
States machine;

// Implementação da flag global do botão e do controle de debounce
volatile bool nextStateRequested = false;
volatile unsigned long lastButtonPress = 0;

// Rotina de Serviço de Interrupção (ISR) para o botão com debounce via software
void buttonISR() {
  unsigned long now = millis();
  if (now - lastButtonPress > 250) { // Janela de debounce de 250ms
    nextStateRequested = true;
    lastButtonPress = now;
  }
}

void setup() {
  // Inicializa o hardware do LCD e do Buzzer
  lcdHardware.begin();
  buzzerHardware.begin();

  // Inicializa a máquina de estados com o hardware e as músicas
  machine.begin(State::STARTUP, lcdHardware, buzzerHardware, golden, keyboardcat, allTooWell, harryPotter);
  
  // Configura o pino do botão como entrada pull-up e anexa a interrupção no evento FALLING
  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);

  pinMode(ledB1, OUTPUT);
  pinMode(ledG1, OUTPUT);
  pinMode(ledR1, OUTPUT);
  pinMode(ledB2, OUTPUT);
  pinMode(ledG2, OUTPUT);
  pinMode(ledR2, OUTPUT);
}

void loop() {
  // Executa a lógica de reprodução do estado atual
  machine.play();

  // Atraso não-bloqueante entre repetições
  // Permite que o pressionamento do botão interrompa o delay imediatamente
  for (int i = 0; i < 243; i++) {
    if (nextStateRequested) {
      break;
    }
    delay(10);
  }
}
