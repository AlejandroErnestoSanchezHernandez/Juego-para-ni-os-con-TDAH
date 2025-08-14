
#include "DFRobotDFPlayerMini.h"
#include <SoftwareSerial.h>

#define INICIO 9
#define BOTON 8
#define RELAY 2 


// 10 -> rx , 11 -> tx
SoftwareSerial softSerial(10, 11);


DFRobotDFPlayerMini reproductor; 
// bool reproduciendo = true;
int contador = 0;
//int AntesApagar = 0
bool reproduciendo = false;
bool contando = true;
bool fin = false;
int ultimoSeg = -1;


void setup() {
  softSerial.begin(9600);
  Serial.begin(9600);
  pinMode(BOTON, INPUT_PULLUP);
  pinMode (INICIO, INPUT_PULLUP);
  pinMode(RELAY, OUTPUT);
  
  if (!reproductor.begin(softSerial, true, false)){
    Serial.println("Error de inicializacion.");
    while(true);
    
  }
  Serial.println("Reproductor preparado,");
  delay(1000);
  
  reproductor.stop();
  reproductor.volume(25);
  Serial.println("Iniciando conteo");

}

void loop(){
  static unsigned long anterior = 0;
  unsigned long ahora = millis();

  
  if (digitalRead(INICIO) == LOW){
    Serial.println("*****Reiniciando juego****");
    contador =0 ;
    contando = true;
    fin = false;
    digitalWrite(RELAY, LOW);
    delay (500);
  } 

  if (contando && (ahora - anterior >= 1000)){

    // digitalWrite(relay, HIGH);
    // Serial.println("########ABEMUS LUZ#######")
    
    anterior = ahora;
    contador ++;
    Serial.print("Contador: ");
    Serial.println(contador);

    if (contador >=50 &&  contador <60 && !fin){
      if(contador != ultimoSeg){
        reproductor.stop();
        reproductor.advertise(4);      
        ultimoSeg = contador;
        Serial.println("COREE!!!!");
      // delay (200);
      }
      
      
    }

    if (contador >= 60 && !fin){
      contando = false;
      Serial.println("Se acabo el tiempo");

      digitalWrite(RELAY , HIGH);
      reproductor.stop();
      delay(200);
      reproductor.advertise(3);      
      
      fin = true;
      
    }
  }

  if (digitalRead(BOTON) == LOW && contando) {
    Serial.println("¡¡Felicidades, ganaaste!!");
    reproductor.stop();
    reproductor.advertise(1); 
    reproductor.stop();
    // digitalWrite(RELAY , HIGH);
    contador = 0;
    contando = false;
    fin = true;
    Serial.println("******");
    Serial.println("ESPERE");
    delay(60000); // Anti-rebote


    digitalWrite(RELAY , HIGH);
    Serial.println("******");
    Serial.println("FIN");
    delay(1000); // Anti-rebote
  }
}
