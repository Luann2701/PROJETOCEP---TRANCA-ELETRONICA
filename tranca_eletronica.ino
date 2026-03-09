// ===== BIBLIOTECAS =====
#include <Keypad.h>
#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>


// ===== PINOS =====
#define pinbot 20
#define rele 10

#define RS 14
#define E 15
#define DB4 16
#define DB5 17
#define DB6 18
#define DB7 19

#define SS_PIN 9
#define RST_PIN 8


// ===== OBJETOS =====
LiquidCrystal myLCD(RS,E,DB4,DB5,DB6,DB7);
MFRC522 rfid(SS_PIN, RST_PIN);


// ===== SENHA =====
char* password = "123";
int position = 0;


// ===== TECLADO =====
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

byte colPins[COLS] = {7,6,5,4};
byte rowPins[ROWS] = {3,2,1,0};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


// ===== LEDS E CONTROLE =====
int ledVermelho = A1;
int ledVerde = A2;

int on = 0;
int estadobot = 0;


// ===== SETUP =====
void setup(){

myLCD.begin(16,2);

Wire.begin();
SPI.begin();
rfid.PCD_Init();

pinMode(ledVermelho, OUTPUT);
pinMode(ledVerde, OUTPUT);
pinMode(rele,OUTPUT);
pinMode(pinbot,INPUT);

digitalWrite(ledVerde, LOW);
digitalWrite(ledVermelho, LOW);

setLocked(true);
}


// ===== LOOP PRINCIPAL =====
void loop(){

estadobot = digitalRead(pinbot);

if (estadobot == HIGH){

if(on==1){ on=0; }
else{ on=1; }

if (on == 1){

digitalWrite(rele, HIGH);

myLCD.clear();
myLCD.setCursor(2,0);
myLCD.print("PORTA ABERTA");
myLCD.setCursor(0,1);
myLCD.print("A OU B P/FECHAR");
}

else{

digitalWrite(rele, LOW);

myLCD.clear();
myLCD.setCursor(3,0);
myLCD.print("PARA ABRIR");
myLCD.setCursor(0,1);
myLCD.print("SENHA OU CARTAO");
}
}

delay(100);

leituraRfid();

char key = keypad.getKey();

if (key == 'A' || key == 'B'){
position = 0;
setLocked(true);
}

if (key == password[position]){
position++;
}

if (position == 3){
setLocked(false);
}

delay(100);
}


// ===== CONTROLE DA PORTA =====
void setLocked(int locked){

if (locked){

digitalWrite(ledVermelho, HIGH);
digitalWrite(rele,LOW);

myLCD.clear();
myLCD.setCursor(3,0);
myLCD.print("PARA ABRIR");
myLCD.setCursor(0,1);
myLCD.print("SENHA OU CARTAO");

delay(3000);
digitalWrite(ledVermelho, LOW);
}

else{

digitalWrite(ledVerde, HIGH);
digitalWrite(rele,HIGH);

myLCD.clear();
myLCD.setCursor(2,0);
myLCD.print("PORTA ABERTA");
myLCD.setCursor(0,1);
myLCD.print("A OU B P/FECHAR");

delay(3000);
digitalWrite(ledVerde, LOW);
}
}


// ===== LEITURA RFID =====
void leituraRfid(){

if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
return;

String strID = "";

for (byte i = 0; i < 4; i++) {

strID +=
(rfid.uid.uidByte[i] < 0x10 ? "0" : "") +
String(rfid.uid.uidByte[i], HEX) +
(i!=3 ? ":" : "");
}

strID.toUpperCase();


// ===== CARTÃO AUTORIZADO =====
if (strID.indexOf("33:9A:1D:19") >= 0) {

digitalWrite(rele,HIGH);
digitalWrite(ledVerde, HIGH);

myLCD.clear();
myLCD.setCursor(2,0);
myLCD.print("PORTA ABERTA");
myLCD.setCursor(0,1);
myLCD.print("A OU B P/FECHAR");

delay(3000);
digitalWrite(ledVerde, LOW);
}


// ===== CARTÃO INVÁLIDO =====
else{

digitalWrite(ledVermelho, HIGH);

myLCD.clear();
myLCD.setCursor(0,0);
myLCD.print("CARTAO INVALIDO");
myLCD.setCursor(0,1);
myLCD.print("TENTE NOVAMENTE");

delay(3000);

digitalWrite(ledVermelho, LOW);

myLCD.clear();
myLCD.setCursor(3,0);
myLCD.print("PARA ABRIR");
myLCD.setCursor(0,1);
myLCD.print("SENHA OU CARTAO");
}

rfid.PICC_HaltA();
rfid.PCD_StopCrypto1();

}
