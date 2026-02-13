#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int joystickX = A0;
const int flameSensor = A2;

int gradosSuavizados = 0;

void setup() {
  Serial.begin(9600);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while(true);
  }
}

void loop() {

  int valorX = analogRead(joystickX);
  int grados = map(valorX, 0, 1023, -90, 90);

  // Suavizado de movimiento
  gradosSuavizados = gradosSuavizados * 0.85 + grados * 0.15;

  int flameValue = analogRead(flameSensor);
  int temperatura = map(flameValue, 0, 1023, 20, 120);

  display.clearDisplay();

  // ========================
  // TITULO
  // ========================
  display.setTextSize(1);
  display.setCursor(30,0);
  display.print("DASHBOARD AUTO");

  // ========================
  // VOLANTE REALISTA
  // ========================
  int centroX = 40;
  int centroY = 35;
  int radio = 20;

  // Aro exterior
  display.drawCircle(centroX, centroY, radio, WHITE);
  display.drawCircle(centroX, centroY, radio-1, WHITE);

  float rad = gradosSuavizados * 3.1416 / 180.0;

  // Brazo 1
  int x1 = centroX + radio * sin(rad);
  int y1 = centroY - radio * cos(rad);
  display.drawLine(centroX, centroY, x1, y1, WHITE);

  // Brazo 2 (120°)
  float rad2 = rad + 2.094; 
  display.drawLine(centroX, centroY,
                   centroX + radio * sin(rad2),
                   centroY - radio * cos(rad2),
                   WHITE);

  // Brazo 3 (240°)
  float rad3 = rad + 4.188;
  display.drawLine(centroX, centroY,
                   centroX + radio * sin(rad3),
                   centroY - radio * cos(rad3),
                   WHITE);

  // Centro
  display.fillCircle(centroX, centroY, 4, WHITE);

  // ========================
  // TEMPERATURA DIGITAL
  // ========================
  display.setTextSize(1);
  display.setCursor(75,18);
  display.print("TEMP");

  display.setTextSize(2);
  display.setCursor(75,30);
  display.print(temperatura);
  display.print("C");

  // Barra temperatura
  int barra = map(temperatura, 20, 120, 0, 40);
  display.drawRect(75,55,40,6,WHITE);
  display.fillRect(75,55,barra,6,WHITE);

  // ========================
  // ALERTA
  // ========================
  if(temperatura > 95){
    display.setTextSize(1);
    display.setCursor(70,8);
    display.print("OVERHEAT!");
  }

  display.display();
  delay(30);
}