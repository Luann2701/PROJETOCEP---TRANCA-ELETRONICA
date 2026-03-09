// ===================== INCLUSÃO DE BIBLIOTECAS =====================

// Biblioteca para controlar teclado matricial (keypad)
#include <Keypad.h>        

// Biblioteca de comunicação I2C
#include <Wire.h> 

// Biblioteca de comunicação SPI (usada pelo RFID)
#include <SPI.h> 

// Biblioteca para módulo leitor RFID RC522
#include <MFRC522.h> 

// Biblioteca para controle do display LCD
#include <LiquidCrystal.h>


// ===================== DEFINIÇÃO DE PINOS =====================

// Pino do botão que abre/fecha manualmente a porta
#define pinbot 20

// Pino do relé que controla a trava elétrica
#define rele 10

// Pinos usados pelo display LCD
#define RS 14
#define E 15
#define DB4 16
#define DB5 17
#define DB6 18
#define DB7 19

// Pinos do módulo RFID
#define SS_PIN 9 
#define RST_PIN 8 


// ===================== OBJETOS DOS DISPOSITIVOS =====================

// Cria o objeto do LCD indicando os pinos conectados
LiquidCrystal myLCD(RS,E,DB4,DB5,DB6,DB7);

// Cria o objeto do leitor RFID
MFRC522 rfid(SS_PIN, RST_PIN);


// ===================== CONFIGURAÇÃO DA SENHA =====================

// Senha usada no teclado
char* password = "123";    

// Variável que controla posição da senha digitada
int position = 0;          


// ===================== CONFIGURAÇÃO DO TECLADO MATRICIAL =====================

// Quantidade de linhas do teclado
const byte ROWS = 4;      

// Quantidade de colunas do teclado
const byte COLS = 4;       

// Mapa de teclas do teclado matricial
char keys[ROWS][COLS] = {  
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};


// Pinos conectados às colunas do teclado
byte colPins[COLS] = { 7,6,5,4 }; 

// Pinos conectados às linhas do teclado
byte rowPins[ROWS] = { 3,2,1,0 }; 


// Cria o objeto keypad com o mapa e os pinos
Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );


// ===================== LEDS E CONTROLE =====================

// LED vermelho (porta fechada ou erro)
int ledVermelho = A1;              

// LED verde (porta aberta)
int ledVerde = A2;                 

// Variável que guarda se a porta está aberta ou fechada
int on=0;

// Variável que lê o estado do botão
int estadobot = 0;


// ===================== FUNÇÃO SETUP =====================

void setup(){

// Inicializa LCD com 16 colunas e 2 linhas
myLCD.begin(16,2);

// Inicializa comunicação I2C
Wire.begin(); 

// Inicializa comunicação SPI
SPI.begin(); 

// Inicializa módulo RFID
rfid.PCD_Init();

// Define LEDs como saída
pinMode(ledVermelho, OUTPUT);    
pinMode(ledVerde, OUTPUT);  

// Define relé como saída
pinMode(rele,OUTPUT);

// Define botão como entrada
pinMode(pinbot,INPUT);

// Inicialmente apaga LEDs
digitalWrite(ledVerde, LOW); 
digitalWrite(ledVermelho, LOW);      

// Inicia o sistema com porta trancada
setLocked(true);                 
}


// ===================== LOOP PRINCIPAL =====================

void loop(){

// Lê estado do botão
estadobot=digitalRead(pinbot);

// Se botão for pressionado
if (estadobot == HIGH) {    

// Alterna estado da porta
if(on==1){
on=0;
}
else{
on=1;
}

// Se porta estiver aberta
if (on == 1) {    

// Ativa relé (abre porta)
digitalWrite(rele, HIGH); 

// Mostra mensagem no LCD
myLCD.clear();
myLCD.setCursor(2, 0);  
myLCD.print("PORTA ABERTA");
myLCD.setCursor(0, 1);
myLCD.print("A 0U B P/ FECHAR"); 
}

// Se porta estiver fechada
else {

digitalWrite(rele, LOW);

// Mensagem no LCD
myLCD.clear();
myLCD.setCursor(3, 0);
myLCD.print("PARA ABRIR");

myLCD.setCursor(0, 1);
myLCD.print("SENHA OU CARTAO");
}
}

delay(100);
}


// Chama função que verifica leitura de cartão RFID
leituraRfid();


// Lê tecla pressionada no teclado
char key = keypad.getKey();


// Se apertar A ou B fecha o sistema
if (key == 'A' || key == 'B') {  

position = 0;                
setLocked(true);             
}


// Verifica se tecla digitada corresponde à senha
if (key == password[position]){    

position ++;                
}


// Se digitou os 3 números da senha corretamente
if (position == 3){                

setLocked(false);   
}

delay(100);                         
}


// ===================== FUNÇÃO QUE TRAVA OU DESTRAVA =====================

void setLocked(int locked){         

// Se estiver travado
if (locked){                        

// Liga LED vermelho
digitalWrite(ledVermelho, HIGH); 

// Desliga relé
digitalWrite(rele,LOW);


// Mostra mensagem no LCD
myLCD.clear();
myLCD.setCursor(3, 0);
myLCD.print("PARA ABRIR");

myLCD.setCursor(0, 1);
myLCD.print("SENHA OU CARTAO");

delay(3000); 

// Desliga LED vermelho
digitalWrite(ledVermelho, LOW);
}

// Se estiver destravado
else{                                

// Liga LED verde
digitalWrite(ledVerde, HIGH);

// Liga relé (abre porta)
digitalWrite(rele,HIGH);

// Mostra mensagem
myLCD.clear();
myLCD.setCursor(2, 0);  
myLCD.print("PORTA ABERTA");
myLCD.setCursor(0, 1);
myLCD.print("A 0U B P/ FECHAR");

delay(3000); 

// Desliga LED verde
digitalWrite(ledVerde, LOW);

}
}


// ===================== FUNÇÃO DE LEITURA RFID =====================

void leituraRfid(){

// Verifica se tem cartão presente
if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) 
return; 


// Cria string com ID do cartão
String strID = ""; 

for (byte i = 0; i < 4; i++) {

strID +=
(rfid.uid.uidByte[i] < 0x10 ? "0" : "") +
String(rfid.uid.uidByte[i], HEX) +
(i!=3 ? ":" : "");
}

// Converte para letras maiúsculas
strID.toUpperCase();


// ===================== CARTÃO AUTORIZADO =====================

// Se o ID do cartão for autorizado
if (strID.indexOf("33:9A:1D:19") >= 0) {

// Abre porta
digitalWrite(rele,HIGH); 

// Liga LED verde
digitalWrite(ledVerde, HIGH);

// Mostra mensagem
myLCD.clear();
myLCD.setCursor(2, 0);
myLCD.print("PORTA ABERTA");

myLCD.setCursor(0, 1);
myLCD.print("A OU B P/ FECHAR");

delay(3000); 

digitalWrite(ledVerde, LOW);
}


// ===================== CARTÃO NÃO AUTORIZADO =====================

else{ 

// Liga LED vermelho
digitalWrite(ledVermelho, HIGH); 

// Mostra erro no LCD
myLCD.clear();
myLCD.setCursor(0, 0);
myLCD.print("CARTAO INVALIDO");

myLCD.setCursor(0, 1);
myLCD.print("TENTE NOVAMENTE");

delay(3000); 

digitalWrite(ledVermelho, LOW); 

// Volta para tela inicial
myLCD.clear();
myLCD.setCursor(3, 0);
myLCD.print("PARA ABRIR");

myLCD.setCursor(0, 1);
myLCD.print("SENHA OU CARTAO");
}


// Para comunicação com cartão
rfid.PICC_HaltA(); 
rfid.PCD_StopCrypto1(); 

}
