/* --------------------------------------------------------------------- 
 *  Fatec Santo André
 *  Tecnologia em Eletrônica Automotiva
 *  Algoritmo de Monitoramento do Sistema de Arrefecimento
 *  Nome: Bruno Claudino dos Santos  RA: 0732011005
 *  Nome: Márcio Roberto Silva       RA: 0732111002
 *  Nome: Matheus Evaristo           RA: 0732111013
 *  --------------------------------------------------------------------- */

#include <U8glib.h> //Biblioteca para Display OLED 0.96'
#include <Adafruit_Sensor.h> // Biblioteca para Sensor de Temperatura
#include <Adafruit_BMP280.h> // Biblioteca para Sensor de Pressão

Adafruit_BMP280 bmp;
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);

/* ---------------------------------------------------------------------------------------------------------------------------------
/* Início do sistema de monitoramento de temperatura com sensor PT100 desenvolvido por
/* Chris e publicado no site stackoverflow.com em 11 de Fevereiro de 2016 às 19:28 */

float in[] = { 100.00, 100.39, 100.78, 101.17, 101.56, 101.95, 102.34, 102.73, 103.12, 103.51,
               103.90, 104.29, 104.68, 105.07, 105.46, 105.85, 106.24, 106.63, 107.02, 107.40,
               107.79, 108.18, 108.57, 108.96, 109.35, 109.73, 110.12, 110.51, 110.90, 111.29,
               111.67, 112.06, 112.45, 112.83, 113.22, 113.61, 114.00, 114.38, 114.77, 115.15,               
               115.54, 115.93, 116.31, 116.70, 117.08, 117.47, 117.86, 118.24, 118.63, 119.01,
               119.40, 119.78, 120.17, 120.55, 120.94, 121.32, 121.71, 122.09, 122.47, 122.86,
               123.24, 123.63, 124.01, 124.39, 124.78, 125.16, 125.54, 125.93, 126.31, 126.69,
               127.08, 127.46, 127.84, 128.22, 128.61, 128.99, 129.37, 129.75, 130.13, 130.52};

// known resistance in voltage divider
int R1 = 220;

float MultiMap(float val, float* _in, uint8_t size)
{
  // calculate if value is out of range 
  if (val < _in[0] ) return -99.99;
  if (val > _in[size-1] ) return 99.99;

  //  search for 'value' in _in array to get the position No.
  uint8_t pos = 0;
  while(val > _in[pos]) pos++;  

  // handles the 'rare' equality case
  if (val == _in[pos]) return pos;
  float r1 = _in[pos-1];
  float r2 = _in[pos];
  int c1 = pos-1;
  int c2 = pos;
 return c1 + (val - r1) / (r2-r1) * (c2-c1);
}

/* Fim do sistema de monitoramento de temperatura com sensor PT100 desenvolvido por
/* Chris e publicado no site stackoverflow.com em 11 de Fevereiro de 2016 às 19:28 
/* --------------------------------------------------------------------------------------------------------------------------------- */

int altura_texto_nivel = 14;
int altura_texto_pressao = 35;
int altura_texto_temp = 55;

#define LINE_MAX 30 
#define ROW_MAX 12

uint8_t screen[ROW_MAX][LINE_MAX];

int sensorValue = A0;
int sensor2Value = A1;
int LED_Amarelo = 5;
int LED_Laranja = 4;
int LED_Vermelho = 3;

float Vout = sensor2Value * (5.0 / 1023.0);
float R2 = R1 * 1/(5.0/Vout - 1);
float c = MultiMap (R2,in,80);
float b = c - 11;
int s = b;

void setup()
{
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(5, INPUT);
  pinMode(5, OUTPUT);
  pinMode(4, INPUT);
  pinMode(4, OUTPUT);
  pinMode(3, INPUT);
  pinMode(3, OUTPUT);
  Serial.begin(9600);
  if(!bmp.begin(0x76)) {
    Serial.println(F("Sensor BMP280 não foi identificado! Verifique as conexões."));
    while(1);
  }
  if ( u8g.getMode() == U8G_MODE_R3G3B2 ) {
    u8g.setColorIndex(255);     // white
  }
  else if ( u8g.getMode() == U8G_MODE_GRAY2BIT ) {
    u8g.setColorIndex(3);         // max intensity
  }
  else if ( u8g.getMode() == U8G_MODE_BW ) {
    u8g.setColorIndex(1);         // pixel on
  }
  else if ( u8g.getMode() == U8G_MODE_HICOLOR ) {
    u8g.setHiColorByRGB(255,255,255);
  }
}

void loop()

{
  
  LED_Amarelo = digitalRead(5);
  LED_Laranja = digitalRead(4);
  LED_Vermelho = digitalRead(3);
  
  u8g.firstPage();  
  do
  {

    if (LED_Amarelo == LOW && LED_Laranja == LOW && LED_Vermelho == LOW){
        sensor_ok();  
    }
  
  sensorValue = analogRead(A0);
  Serial.print(F("Nível: "));
  Serial.print(analogRead(A0));
  Serial.println(" Ohms");
  if (sensorValue < 310) {      // Definição dos parâmetros de nível,
    digitalWrite(5, HIGH);      // acionamento dos atuadores abaixo de 310 Ohms.
    falha_nivel();
    tone(2, 6040, 90);
  } else {
    digitalWrite(5, LOW);
    u8g.drawStr( 20, altura_texto_nivel, "               ");
    noTone(2);
  }
        
      Serial.print(F("Pressão: "));      // Definição dos parâmetros de pressão,
      Serial.print(bmp.readPressure());  // acionamento dos atuadores acima de 93kPa e abaixo de 90kPa.
      Serial.println(" Pa (Pascal)"); 
      if (bmp.readPressure() >= 95000) {
        digitalWrite(4, HIGH);
        falha_pressao_pos();
        tone(2, 6040, 90);
      } else if(bmp.readPressure() <= 90000) {
        digitalWrite(4, HIGH);
        falha_pressao_neg();
        tone(2, 6040, 90);
      }
      if (bmp.readPressure() > 90000 && bmp.readPressure() < 95000){
        u8g.drawStr( 20, altura_texto_pressao, "               ");
        digitalWrite(3, LOW);
        noTone(2);
      }
    
sensor2Value = analogRead(A1);
/* -------------------------------------------------------------------------------------------
/* Início do sistema de monitoramento de temperatura com sensor PT100 desenvolvido por */
/* Chris e publicado no site stackoverflow.com em 11 de Fevereiro de 2016 às 19:28 */

      float Vout = sensor2Value * (5.0 / 1023.0);
      float R2 = R1 * 1/(5.0/Vout - 1);
      float c = MultiMap (R2,in,80);
      float b = c - 11;
      int s = b;

/* Fim do sistema de monitoramento de temperatura com sensor PT100 desenvolvido por
/* Chris e publicado no site stackoverflow.com em 11 de Fevereiro de 2016 às 19:28 
/* ------------------------------------------------------------------------------------------- */
    
      Serial.print(F("Temperatura: "));
      Serial.print(float(b));
      Serial.println(" *C");
      if (b >= 15){                    // Definição do parâmetro de temperatura,
        digitalWrite(3, HIGH);         // acionamento dos atuadores em 85ºC.
        falha_temp();
        tone(2, 6040, 90);
      } else if (b <= 15){
        digitalWrite(3, LOW);
        u8g.drawStr( 20, altura_texto_temp, "               ");
        noTone(2);
      }
  }
        while(u8g.nextPage());
  } 
  
void sensor_ok() // Mensagem na Tela quando o Sistema está OK

{
   
    u8g.setFont(u8g_font_8x13B);
    u8g.drawRFrame(0, 16, 128, 48, 4);
    u8g.drawRFrame(0, 0, 128, 16, 4);
    u8g.drawStr(20, 13, "MONITORANDO");
  //Mostra a informação sobre o Nível
    u8g.drawStr(10, 31, "Nivel: OK");
  //Mostra a informação sobre a Pressão
    u8g.drawStr(10, 45, "Pres:  OK");
  //Mostra a informação sobre a Temperatura
    u8g.drawStr(10, 59, "Temp:  OK");

}

void clear_screen(void) // Comando para Limpar a Tela 

{
  uint8_t i, j;
  for( i = 0; i < ROW_MAX; i++ )
    for( j = 0; j < LINE_MAX; j++ )
      screen[i][j] = 0;  
}

void falha_nivel() // Mensagem na Tela quando o Sistema está com Falha de Nível

{
  
    u8g.setFont(u8g_font_8x13B);
    u8g.drawRFrame(0, 16, 128, 48, 4);
    u8g.drawRFrame(0, 0, 128, 16, 4);
    u8g.drawStr(40, 13, "FALHA");
    u8g.drawStr(10, 31, "Nivel: BAIXO");
    u8g.drawStr( 35, 57, "              ");

}

void falha_pressao_pos() // Mensagem na Tela quando o Sistema está com Falha de Pressão Alta

{
  
    u8g.setFont(u8g_font_8x13B);
    u8g.drawRFrame(0, 16, 128, 48, 4);
    u8g.drawRFrame(0, 0, 128, 16, 4);
    u8g.drawStr(40, 13, "FALHA");
    u8g.drawStr(10, 45, "Pres: ALTA");
    u8g.drawStr( 35, 57, "              ");
    
}

void falha_pressao_neg() // Mensagem na Tela quando o Sistema está com Falha de Pressão Baixa

{
  
    u8g.setFont(u8g_font_8x13B);
    u8g.drawRFrame(0, 16, 128, 48, 4);
    u8g.drawRFrame(0, 0, 128, 16, 4);
    u8g.drawStr(40, 13, "FALHA");
    u8g.drawStr(10, 45, "Pres: BAIXA");
    u8g.drawStr( 35, 57, "              ");
    
}

void falha_temp() // Mensagem na Tela quando o Sistema está com Falha de Temperatura

{
  
    u8g.setFont(u8g_font_8x13B);
    u8g.drawRFrame(0, 16, 128, 48, 4);
    u8g.drawRFrame(0, 0, 128, 16, 4);
    u8g.drawStr(40, 13, "FALHA");
    u8g.drawStr(10, 59, "Temp: ALTA");
    u8g.drawStr( 35, 57, "              ");

}
