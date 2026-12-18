/*
 * Benchmark gráfico - ESP32-C3 SuperMini
 * Pantalla OLED SH1106 de 128 x 64 píxeles (I2C).
 * Librería externa: U8g2.
 * Conexiones: SDA = GPIO20, SCL = GPIO21.
 * Entradas de cursor: GPIO6 y GPIO7 (lecturas originales).
 *
 * Mide los FPS del bucle completo, incluida la transferencia a la OLED.
 * Por defecto se ejecuta la carretera retro. Para probar otro modo,
 * comentar el bloque de carretera y activar una de las llamadas en loop().
 * Se conserva la configuración y la lógica del benchmark original.
 */

#include <Wire.h>
#include <U8g2lib.h>
#include <math.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled64(U8G2_R0, U8X8_PIN_NONE); // Pantalla OLED

#define OLED64_SDA 20
#define OLED64_SCL 21

#define pinX 6
#define pinY 7

#define NUM_BOLAS 150

int valCursorX;
int valCursorY;

unsigned long lastTime = 0;
int frames = 0;
int ActualFrames = 0;
int modFrame = 0;

struct Bola {
  float x;
  float y;
  float vx;
  float vy;
};
Bola bolas[NUM_BOLAS];

struct Vec3 {
  float x, y, z;
};

Vec3 cube[8] = {
  { -1, -1, -1},
  { 1, -1, -1},
  { 1,  1, -1},
  { -1,  1, -1},
  { -1, -1,  1},
  { 1, -1,  1},
  { 1,  1,  1},
  { -1,  1,  1}
};

int edges[12][2] = {
  {0, 1}, {1, 2}, {2, 3}, {3, 0},
  {4, 5}, {5, 6}, {6, 7}, {7, 4},
  {0, 4}, {1, 5}, {2, 6}, {3, 7}
};

Vec3 pyramid[5] = {
  { -1, -1, -1}, // Base
  { 1, -1, -1},
  { 1,  1, -1},
  { -1,  1, -1},
  { 0,  0,  1}  // Punta
};

int edgesp[8][2] = {
  {0, 1},
  {1, 2},
  {2, 3},
  {3, 0},

  {0, 4},
  {1, 4},
  {2, 4},
  {3, 4}
};

float angle = 0;

float t = 0;

// ======================================================
// ESP32-C3: PRUEBA DE RENDIMIENTO
// ESFERA DE PARTÍCULAS 3D
// ======================================================

struct Point3D {
  float x;
  float y;
  float z;
};

#define POINT_COUNT 150

Point3D points[POINT_COUNT];

// ---------- CAMPO DE ESTRELLAS 3D ----------

struct Star {
  float x;
  float y;
  float z;
};

#define STAR_COUNT 512
Star stars[STAR_COUNT];

void setup() {
  // Configuración de la pantalla OLED
  Wire.begin(OLED64_SDA, OLED64_SCL); // SDA, SCL
  oled64.setI2CAddress(0x3C * 2);
  oled64.setBusClock(1000000);
  oled64.begin();
  oled64.clearBuffer();
  oled64.setContrast(200);
  oled64.setFont(u8g2_font_tiny5_tf);
  oled64.drawUTF8(0, 8, "Cargando...");
  oled64.sendBuffer();
  oled64.clearBuffer();

  for (int i = 0; i < NUM_BOLAS; i++) {

    bolas[i].x = random(0, 128);
    bolas[i].y = random(0, 64);

    bolas[i].vx = random(-10, 10) / 10.0;
    bolas[i].vy = random(-10, 10) / 10.0;

    if (bolas[i].vx == 0) bolas[i].vx = 0.5;
    if (bolas[i].vy == 0) bolas[i].vy = 0.5;
  }
  analogReadResolution(10);

  randomSeed(analogRead(0));

  initStars();
  generateSphere();
}

void loop() {

  fLecturas();

  // Modos alternativos (activar uno)  <<-- ACTIVAR MODOS!
  // fDibujaCirculos();
  // fDibujaLineas();
  // fDibujaBolas();
  // fDibujaCubo();
  // fDibujoStarLine();
  // fDibujoPiramide();
  // drawSphere();

  // Modo activo: carretera retro
  drawMountains();
  drawSun();
  oled64.setDrawColor(0);
  oled64.drawBox(0, 18, 128, 46);
  oled64.setDrawColor(1);
  drawRoad();

  frames++;

  if (modFrame < 4) {
    modFrame++;
  } else {
    modFrame = 0;
  }

  oled64.setDrawColor(0);
  oled64.drawBox(5, 3, 60, 10);
  oled64.setDrawColor(1);
  oled64.drawFrame(5, 3, 60, 10);
  oled64.setFont(u8g2_font_tiny5_tf);
  oled64.drawUTF8(8, 10, "ESP32 C3 Mini");

  oled64.setDrawColor(0);
  oled64.drawBox(88, 3, 32, 10);
  oled64.setDrawColor(1);
  oled64.drawFrame(88, 3, 32, 10);
  oled64.setFont(u8g2_font_tiny5_tf);
  oled64.drawUTF8(90, 10, "FPS:");
  oled64.drawUTF8(110, 10, String(ActualFrames).c_str());

  /*oled64.drawUTF8(20, 32, "X:");
    oled64.drawUTF8(30, 32, String(valCursorX).c_str());
    oled64.drawUTF8(64, 32, "Y:");
    oled64.drawUTF8(75, 32, String(valCursorY).c_str());*/

  // Actualizar el contador de FPS cada segundo
  if (millis() - lastTime >= 1000) {
    lastTime = millis();
    ActualFrames = frames;
    frames = 0;
  }

  oled64.sendBuffer();
  oled64.clearBuffer();

}

void fLecturas() {

  valCursorX = analogRead(pinX);
  valCursorY = analogRead(pinY);
}

// Líneas animadas (se conserva el nombre original).
void fDibujaCirculos() {
  for (int i = 0; i < 64; i += 4) {
    oled64.drawLine(0, 0, 127, i + modFrame);
    oled64.drawLine(127, 63, 0, i - modFrame);
  }
}

// Círculos concéntricos (se conserva el nombre original).
void fDibujaLineas() {
  for (int i = 0; i < 128; i += 4) {
    oled64.drawCircle(64, 32, i + modFrame);
  }
}

void fDibujaBolas() {
  for (int i = 0; i < NUM_BOLAS; i++) {

    bolas[i].x += bolas[i].vx;
    bolas[i].y += bolas[i].vy;

    if (bolas[i].x <= 0 || bolas[i].x >= 127)
      bolas[i].vx *= -1;

    if (bolas[i].y <= 0 || bolas[i].y >= 63)
      bolas[i].vy *= -1;

    oled64.drawDisc((int)bolas[i].x, (int)bolas[i].y, 2);
  }
}

void project(Vec3 p, int &x2d, int &y2d) {

  // Rotación Y
  float x = p.x * cos(angle) - p.z * sin(angle);
  float z = p.x * sin(angle) + p.z * cos(angle);

  // Rotación X
  float y = p.y * cos(angle * 0.7) - z * sin(angle * 0.7);
  z = p.y * sin(angle * 0.7) + z * cos(angle * 0.7);

  // Perspectiva
  float distance = 4;
  float scale = 60 / (z + distance);

  x2d = x * scale + 64;
  y2d = y * scale + 32;
}

void projectp(Vec3 p, int &x2d, int &y2d) {

  // Rotación Y
  float x = p.x * cos(angle) - p.z * sin(angle);
  float z = p.x * sin(angle) + p.z * cos(angle);

  // Rotación X
  float y = p.y * cos(angle * 0.7)
            - z * sin(angle * 0.7);

  z = p.y * sin(angle * 0.7)
      + z * cos(angle * 0.7);

  // Perspectiva
  float distance = 4;
  float scale = 70 / (z + distance);

  x2d = x * scale + 64;
  y2d = y * scale + 32;
}

void fDibujaCubo() {

  int px[8];
  int py[8];

  for (int i = 0; i < 8; i++) {
    project(cube[i], px[i], py[i]);
  }

  for (int i = 0; i < 12; i++) {
    oled64.drawLine(
      px[edges[i][0]],
      py[edges[i][0]],
      px[edges[i][1]],
      py[edges[i][1]]
    );
  }

  angle += 0.05;

}

void fDibujoPiramide() {

  int px[5];
  int py[5];

  for (int i = 0; i < 5; i++) {
    projectp(pyramid[i], px[i], py[i]);
  }

  for (int i = 0; i < 8; i++) {

    oled64.drawLine(
      px[edgesp[i][0]],
      py[edgesp[i][0]],
      px[edgesp[i][1]],
      py[edgesp[i][1]]
    );
  }
  angle += 0.05;
}

void resetStar(int i) {

  stars[i].x = random(-100, 100);
  stars[i].y = random(-100, 100);
  stars[i].z = random(20, 120);
}

void initStars() {

  for (int i = 0; i < STAR_COUNT; i++) {
    resetStar(i);
  }
}

void fDibujoStarLine() {

  for (int i = 0; i < STAR_COUNT; i++) {

    stars[i].z -= 1.2;

    if (stars[i].z <= 1) {
      resetStar(i);
    }

    // Proyección perspectiva
    float scale = 120.0 / stars[i].z;

    int sx = 64 + stars[i].x * scale;
    int sy = 32 + stars[i].y * scale;

    // Posición anterior para estela
    float prevZ = stars[i].z + 1.2;

    float prevScale = 120.0 / prevZ;

    int px = 64 + stars[i].x * prevScale;
    int py = 32 + stars[i].y * prevScale;

    // Dibujar solo si está visible
    if (sx >= 0 && sx < 128 &&
        sy >= 0 && sy < 64) {

      oled64.drawLine(px, py, sx, sy);
    }
  }
  t += 0.01;
}

// ======================================================
// GENERAR ESFERA
// ======================================================

void generateSphere() {

  for (int i = 0; i < POINT_COUNT; i++) {

    float a = random(0, 628) / 100.0;
    float b = random(0, 628) / 100.0;

    float r = 1.0;

    points[i].x = r * sin(a) * cos(b);
    points[i].y = r * sin(a) * sin(b);
    points[i].z = r * cos(a);
  }
}

// ======================================================
// DIBUJAR
// ======================================================

void drawSphere() {

  for (int i = 0; i < POINT_COUNT; i++) {

    Point3D p = points[i];

    // -------- ROTACIÓN Y --------

    float x1 =
      p.x * cos(t)
      - p.z * sin(t);

    float z1 =
      p.x * sin(t)
      + p.z * cos(t);

    // -------- ROTACIÓN X --------

    float y2 =
      p.y * cos(t * 0.7)
      - z1 * sin(t * 0.7);

    float z2 =
      p.y * sin(t * 0.7)
      + z1 * cos(t * 0.7);

    // -------- ROTACIÓN Z --------

    float x3 =
      x1 * cos(t * 0.3)
      - y2 * sin(t * 0.3);

    float y3 =
      x1 * sin(t * 0.3)
      + y2 * cos(t * 0.3);

    // -------- DISTORSIÓN --------

    float wave =
      sin((x3 * 4) + t * 3)
      * 0.15;

    z2 += wave;

    // -------- PERSPECTIVA --------

    float distance = 3.0;

    float scale =
      85.0 / (z2 + distance);

    int sx =
      64 + x3 * scale;

    int sy =
      32 + y3 * scale;

    // -------- PINTADO --------

    if (
      sx >= 0 &&
      sx < 128 &&
      sy >= 0 &&
      sy < 64
    ) {

      oled64.drawPixel(sx, sy);

      // Simulación de brillo
      if (z2 > 0.5) {
        oled64.drawPixel(sx + 1, sy);
      }
    }
  }
  t += 0.035;
}

// ============================================
// CARRETERA RETRO EN FALSO 3D
// ============================================

void drawRoad() {

  int horizon = 18;

  // Horizonte
  oled64.drawLine(0, horizon, 127, horizon);

  for (int y = horizon + 1; y < 64; y++) {

    // Perspectiva
    float p =
      (float)(y - horizon) / (64 - horizon);

    // Anchura carretera
    float roadW =
      p * 90;

    // Curvatura dinámica
    float curve =
      sin((p * 3.5) - t) * 26;

    int center =
      64 + curve;

    int left =
      center - roadW * 0.5;

    int right =
      center + roadW * 0.5;

    // Bordes carretera
    oled64.drawPixel(left, y);
    oled64.drawPixel(right, y);

    // Línea central animada
    if (((int)(p * 80 + t * 40)) % 12 < 6) {

      int middle =
        (left + right) / 2;

      oled64.drawPixel(middle, y);
    }

    // Rayas laterales retro
    if (y % 4 == 0) {

      oled64.drawPixel(left - 2, y);
      oled64.drawPixel(right + 2, y);
    }
  }
  t += 0.05;
}

// ============================================
// MONTAÑAS VECTORIALES
// ============================================

void drawMountains() {

  for (int x = 0; x < 127; x++) {

    float h =
      sin(x * 0.05 + t * 0.7) * 6 +
      sin(x * 0.11 + t * 0.3) * 4;

    int y =
      18 + h;

    oled64.drawLine(x, y, x, 18);
  }
}

// ============================================
// SOL SYNTHWAVE
// ============================================

void drawSun() {

  int cx = 96;
  int cy = 16;

  for (int r = 12; r > 0; r -= 3) {

    oled64.drawCircle(cx, cy, r);
  }
}
