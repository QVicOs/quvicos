/*-----------------------------------*/
/*----------------LIBS---------------*/
/*-----------------------------------*/
#include <U8g2lib.h>
#include <SPI.h>
#include <Wire.h>

//Pines para la pantalla oled SH1107 SPI
#define OLEDSPI_CS 9
#define OLEDSPI_DC 8
#define OLEDSPI_RST 7
#define OLEDSPI_CLK 5
#define OLEDSPI_MOSI 6

//Pines para la pantalla oled SH1107 I2C
#define OLEDI2C_SDA 3
#define OLEDI2C_SCL 2

#define SCREEN_WIDTH 128 // En pixeles
#define SCREEN_HEIGHT 128 // En pixeles

U8G2_SH1107_PIMORONI_128X128_F_4W_HW_SPI oledSPI (U8G2_R0, OLEDSPI_CS, OLEDSPI_DC, OLEDSPI_RST); //Pantalla SPI
U8G2_SH1107_PIMORONI_128X128_F_SW_I2C oledI2C (U8G2_R0, OLEDI2C_SCL, OLEDI2C_SDA, U8X8_PIN_NONE); //Pantalla I2C



//Variables
//Declaracion de arrays.
int starsX[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int starsY[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
//Centro de la pantalla.
int CenterX = SCREEN_WIDTH / 2;
int CenterY = SCREEN_HEIGHT / 2;

void setup() {
  /*-------------------------------------*/
  /*----------INICIAR PANTALLAS----------*/
  /*-------------------------------------*/
  //Configuración Pantalla SPI//
  SPI.begin(OLEDSPI_CLK, -1, OLEDSPI_MOSI, OLEDSPI_CS);
  oledSPI.begin();
  oledSPI.clearBuffer();
  oledSPI.setContrast(200);
  oledSPI.setFont(u8g2_font_tiny5_tf);
  oledSPI.drawUTF8(0, 8, "En StandBy");
  oledSPI.sendBuffer();

  //Configuración Pantalla Max//
  Wire.begin(OLEDI2C_SDA, OLEDI2C_SCL); // SDA, SCL
  oledI2C.setI2CAddress(0x3C * 2);
  oledI2C.begin();
  oledI2C.setContrast(200);
  oledI2C.setFont(u8g2_font_tiny5_tf);
  oledI2C.drawUTF8(0, 8, "En StandBy");
  oledI2C.sendBuffer();

  delay(500);
}

void loop() {

  EspacioEstelar();

  /*Manejo del Buffer de la SPI*/
  //oledSPI.sendBuffer();
  //oledSPI.clearBuffer();
  
  /*Manejo del Buffer de la I2C*/
  oledI2C.sendBuffer();
  oledI2C.clearBuffer();

  delay(50); //No lo quites o experimentarás lo que es la velocidad de la luz.
};


/*-----------------------------------*/
/*-------FUNCION DE ESTRELLAS--------*/
/*-----------------------------------*/

/*PARA SPI*/
void EspacioEstelar() {

  //Tamaño de Arrays. Primará las posX
  int arraLen = sizeof(starsX) / sizeof(starsX[0]);

  //Rellenar el Array con posiciones Random
  for (int i = 0; i < arraLen; i++) {

    if (starsX[i] == 0 and starsY[i] == 0) {
      starsX[i] = random(128);
      starsY[i] = random(128);
    };

  };

  //Mostrar Array de estrellas.
  for (int i = 0; i < arraLen; i++) {
    oledSPI.drawPixel(starsX[i], starsY[i]);
    oledI2C.drawPixel(starsX[i], starsY[i]);

    if (starsX[i] <= CenterX and starsY[i] <= CenterY) {
      starsX[i] = starsX[i] - 5;
      starsY[i] = starsY[i] - 5;
    };

    if (starsX[i] <= CenterX and starsY[i] >= CenterY) {
      starsX[i] = starsX[i] - 5;
      starsY[i] = starsY[i] + 5;
    };

    if (starsX[i] >= CenterX and starsY[i] <= CenterY) {
      starsX[i] = starsX[i] + 5;
      starsY[i] = starsY[i] - 5;
    };

    if (starsX[i] >= CenterX and starsY[i] >= CenterY) {
      starsX[i] = starsX[i] + 5;
      starsY[i] = starsY[i] + 5;
    };

    if (starsX[i] > 128 or starsY[i] > 128 or starsX[i] < 0 or starsY[i] < 0 ) {
      starsX[i] = 0;
      starsY[i] = 0;
    };

  };
};
