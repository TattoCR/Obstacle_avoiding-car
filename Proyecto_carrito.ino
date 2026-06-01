/*   
pines usados
HC-SR04:
trigPin ---> 13
ecoPin ---> 12
servo:
servoPin ---> 3

l298n:
in1 ---> 11
in2 ---> 10
in3 ---> 9
in4 ---> 6

alarma:
warningPin ---> 2
*/
#include<Wire.h>


//Inicia pines de Arduino
const int trigPin = 13;
const int ecoPin = 12;
const int warningPin = 2;
const int in1 = 11;
const int in2 = 10;
const int in3 = 9;
const int in4 = 6;
//Inicia variables
long duracion;
int distancia;
int ultdis = 10;
 

void setup() {

      pinMode(trigPin, OUTPUT);
      pinMode(ecoPin, INPUT);
      pinMode(warningPin,OUTPUT);
      pinMode(in1, OUTPUT);    // Configura  los pines como salida
      pinMode(in2, OUTPUT);
      pinMode(in3, OUTPUT);    
      pinMode(in4, OUTPUT);
      //
      

      Serial.begin (9600);
      
}

void loop() {

  calculoDistancia(trigPin,ecoPin);
  ultdis = distancia;
 
      if(ultdis > 30){
        avanzar();              
       }       
        if(ultdis >= 25 && ultdis <= 30){
        giroIzq(); 
        delay(500);             
       }
         if(ultdis < 25){  
        retroceder();          
        }                            
       delay(500);   
}
void calculoDistancia(int t, int e){
  
  digitalWrite(t, LOW);
  delayMicroseconds(2);   
  digitalWrite(t, HIGH);
  delayMicroseconds(10);
  digitalWrite(t, LOW);      
  duracion = pulseIn(e, HIGH);
  distancia= (duracion*0.034)/2;

  }
void pararCarro(){  
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  //digitalWrite(warningPin,HIGH); 
  }
void avanzar(){  
  analogWrite(in1, 0);
  analogWrite(in2, 200);
  analogWrite(in3, 0);
  analogWrite(in4, 200);  
  //digitalWrite(warningPin,LOW);
  
  }
void retroceder(){
  analogWrite(in1, 200);
  analogWrite(in2, 0);       
  analogWrite(in3, 200);     
  analogWrite(in4, 0);
  //digitalWrite(warningPin,HIGH);
  }
void giroDer(){
  analogWrite(in1, 0);
  analogWrite(in2, 0);       
  analogWrite(in3, 200);     
  analogWrite(in4, 0);
  //digitalWrite(warningPin,HIGH);  
  }
void giroIzq(){
  analogWrite(in1, 200);
  analogWrite(in2, 0);       
  analogWrite(in3, 0);     
  analogWrite(in4, 0);
  //digitalWrite(warningPin,HIGH); 
  }
