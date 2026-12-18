/*
 * Benchmark visual de rendimiento - ESP32-C3 Mini
 *
 * Ordena 24 valores y muestra el proceso y el tiempo en una OLED.
 * Pulsa el botón para iniciar. Reinicia la placa para repetir la prueba.
 *
 * Hardware: ESP32-C3, OLED SH1106 de 128 x 64 (I2C, 0x3C).
 * Librería necesaria: U8g2 (instalable desde Arduino IDE).
 * Conexiones: SDA = GPIO21, SCL = GPIO20, botón = GPIO0 a GND.
 *
 * Nota: el tiempo incluye el dibujo y la comunicación con la pantalla;
 * no es una medida aislada del rendimiento de cálculo del procesador.
 */

#include <Wire.h>
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled64(U8G2_R0, U8X8_PIN_NONE); // Pantalla OLED

// Configuración de hardware
#define OLED64_SDA 21
#define OLED64_SCL 20

#define ButtonPin 0

// Configuración de la prueba
#define numDatos 24
#define valSepara 5

#define valChip "ESP32 C3 Mini"

// Secuencia inicial de valores
int datos[numDatos] = {
  15, 3, 21, 8, 24, 1,
  12, 18, 5, 22, 10, 16,
  2, 20, 7, 14, 23, 4,
  17, 9, 13, 6, 19, 11
};
const unsigned char sprCursor[] = {
  // 'CursorLittle', 5x3px
  0x1f, 0x0e, 0x04
};
// Estado de la prueba y cronómetro
bool Iniciado = false;
bool Terminado = false;
unsigned long valInicio = 0;
unsigned long valActual = 0;
float valTime = 0.0;
int valTamMax = numDatos;

// Inicialización de la pantalla y del botón
void setup() {
  Wire.begin(OLED64_SDA, OLED64_SCL); // SDA, SCL
  Wire.setClock(400000);
  oled64.setI2CAddress(0x3C * 2);
  oled64.setBusClock(800000);
  oled64.begin();
  oled64.clearBuffer();
  oled64.setContrast(200);
  oled64.setFont(u8g2_font_tiny5_tf);
  oled64.drawUTF8(0, 8, "Cargando...");
  oled64.sendBuffer();
  oled64.clearBuffer();

  pinMode(ButtonPin, INPUT_PULLUP);
}

// Bucle principal
void loop() {

  if (digitalRead(ButtonPin) == 0 && Iniciado == false) {
    Iniciado = true;
    valInicio = millis();
  }
  if (Iniciado == true) {
    if (Terminado == false) {
      fOrdenarBarras();
    }
  }
  fPintadoBarras();
  fPintarRotulos();

  if (Terminado == true) {
    oled64.setDrawColor(0);
    oled64.drawBox(24, 12, 80, 40);
    oled64.setDrawColor(1);
    oled64.drawFrame(24, 12, 80, 40);
    oled64.setFont(u8g2_font_helvB08_tr);
    oled64.drawUTF8(46, 24, "¡Tiempo!");
    oled64.drawUTF8(50, 38, String(valTime).c_str());
  } else {
    if (Iniciado == true) {
      valActual = millis();
      valTime = (valActual - valInicio) / 1000.0;
    }
  }
  oled64.sendBuffer();
  oled64.clearBuffer();
}

// Ordenación de valores y animación del cursor
void fOrdenarBarras() {

  int valCorreccionCursorX = ((128 - (numDatos * valSepara)) / 2) - 2;
  Terminado = true;

  for (int i = 0; i < valTamMax; i++) {
    oled64.clearBuffer();
    fPintadoBarras();
    oled64.drawXBM((valSepara * i) + valCorreccionCursorX, 20, 5, 3, sprCursor);
    oled64.drawBox((valSepara * i) + valCorreccionCursorX, 32, 5, 32);
    oled64.drawBox((valSepara * i) + valCorreccionCursorX + 2, (64 - datos[i]), 3, datos[i]);
    fPintarRotulos();
    oled64.sendBuffer();

    int valAnt = 1;
    while (valAnt <= i && datos[i] < datos[i - valAnt]) {
      int valprov = datos[i - valAnt];
      datos[i - valAnt] = datos[i];
      datos[i] = valprov;

      oled64.clearBuffer();
      fPintadoBarras();
      oled64.drawXBM((valSepara * (i - valAnt)) + valCorreccionCursorX, 20, 5, 3, sprCursor);
      if (Iniciado == true && Terminado == false) {
        valActual = millis();
        valTime = (valActual - valInicio) / 1000.0;
      }
      fPintarRotulos();

      oled64.sendBuffer();
      valAnt++;
      Terminado = false;
    }
  }
  valTamMax = numDatos;
  for (int i = valTamMax; i > 1; i--) {
    if ((datos[i - 1]) == i) {
      valTamMax--;
    } else {
      break;
    }
  }
}
// Dibujo de barras: rellenas si están en su posición final
void fPintadoBarras() {

  int valCorreccionX = ((128 - (numDatos * valSepara)) / 2);

  for (int h = 0; h < numDatos; h++) {
    if ((datos[h] - 1) == h) {
      oled64.drawBox((valSepara * h) + valCorreccionX, (64 - datos[h]), 3, datos[h]);
    } else {
      oled64.drawFrame((valSepara * h) + valCorreccionX, (64 - datos[h]), 3, datos[h]);
    }

    if (Iniciado == true && Terminado == false) {
      valActual = millis();
      valTime = (valActual - valInicio) / 1000.0;
    }
  }
}
// Dibujo del nombre de la placa y del tiempo transcurrido
void fPintarRotulos() {
  oled64.setDrawColor(0);
  oled64.drawBox(6, 3, 56, 10);
  oled64.setDrawColor(1);
  oled64.drawFrame(6, 3, 56, 10);
  oled64.setFont(u8g2_font_tiny5_tf);
  oled64.drawUTF8(8, 10, String(valChip).c_str());

  oled64.setDrawColor(0);
  oled64.drawBox(85, 3, 40, 10);
  oled64.setDrawColor(1);
  oled64.drawFrame(85, 3, 40, 10);
  oled64.setFont(u8g2_font_tiny5_tf);
  oled64.drawUTF8(87, 10, "Time:");
  oled64.drawUTF8(107, 10, String(valTime).c_str());
}
