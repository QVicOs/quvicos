/*-----------------------------------*/
/*----------------LIBS---------------*/
/*-----------------------------------*/
#include <SoftwareSerial.h>   // Para la comunicación con elreproductor MP3
#define mp3Busy 0             // MP3 PIN Busy. Devuelve 0 si está reproduciendo y 1 si está libre
#define mp3RxPin 2           // Pin para enviar comandos  - NO SE USA ESTE
#define mp3TxPin 1           // Pin para recibir comandos
SoftwareSerial mp3(mp3RxPin, mp3TxPin);

void setup() {
  mp3.begin(9600);
  delay(2000); //Tiempo para inicializar.
  
  // Configuración de volumen del 0 - 30
  sendCommand(0x06, 0, 25);  //Comando,N/A,Valor volumen.
  delay(150);
  // Ecualizador  Normal = 0 / Pop = 1 / Rock = 2 / Jazz = 3 / Classic = 4 / Bass = 5
  sendCommand(0x07, 0, 0); //Comando,N/A, Valor de ecualización.
  delay(150);
  sendCommand(0x0F, 1, 1); //Comando, carpeta, canción.

};

void loop() {

};

/*-----------------------------------*/
/*--SEND COMMANDS A REPRODUCTO MP3---*/
/*-----------------------------------*/
void sendCommand(byte Command, byte Param1, byte Param2) {
  // Formato del comando incluyendo checksum 
  // Comunicación al Reproductor MP3
  const byte startByte = 0x7E;    // Inicio Command.
  const byte versionByte = 0xFF;  // Version info.
  const byte dataLength = 0x06;   // Tamaño fijado en 0x06 no incluye paridad.
  const byte infoReq = 0x00;      // Recibir info - 0x00 = no info, 0x01 = return info
  const bool isDebug = false;     // Debug mode - Off en este código.
  const byte endByte = 0xEF;      // Comando Fijado.

  // Cálculo del CheckSum.
  unsigned int checkSum = -(versionByte + dataLength + Command + infoReq + Param1 + Param2);

  // Construcción del comando.
  byte commandBuffer[10] = { startByte, versionByte, dataLength, Command, infoReq, Param1, Param2,
                             highByte(checkSum), lowByte(checkSum), endByte
                           };

  // Envíar al Reproductor.
  for (int cnt = 0; cnt < 10; cnt++) {
    mp3.write(commandBuffer[cnt]);
  }

  // Delay necesario para comandos masivos. Si no puede petar.
    delay(50);
}

/*-----------------------------------*/
/*------GUIA DE COMANDOS BÁSICO------*/
/*-----------------------------------*/
/*
0x01 Next
0x02 Previous
0x03 Specify tracking(NUM) 0-2999
0x04 Increase volume
0x05 Decrease volume
0x06 Specify volume 0-30
0x07 Specify EQ(0/1/2/3/4/5) Normal/Pop/Rock/Jazz/Classic/Base
0x08 Specify playback mode (0/1/2/3) Repeat/folder repeat/single repeat/ random
0x09 Specify playback source(0/1/2/3/4) U/TF/AUX/SLEEP/FLASH
0x0A Enter into standby – low power loss
0x0B Normal working
0x0C Reset module
0x0D Playback
0x0E Pause
0x0F Specify folder to playback 1~10(need to set by user)
0x10 Volume adjust set {DH＝1:Open volume adjust }{DL: set volume gain 0~31}
0x11 Repeat play {1:start repeat play}{0:stop play}
*/
