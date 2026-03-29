/*
	Brazo automático (SERVO) con sensor ultrasónico (HC-SR04)

	Autor: Making Rbotics Colombia
*/

#include <Servo.h>

Servo myservo;     // create servo object to control a servo

int pos = 5;        // variable to store the servo position

int trig = A1;			// trigger en pin 10
int echo = A0;			// echo en pin 9

int tiempoDemora;
int distanciaCM;    //0 a 400cm

bool vehiculoDetectado = false;

void setup()
{
  myservo.attach(9);  // attaches the servo on pin 9 to the servo object
  
  pinMode(trig, OUTPUT); 	// trigger como salida
  pinMode(echo, INPUT);		// echo como entrada

  Serial.begin(9600);  		// inicializacion de comunicacion serial a 9600 bps
  
  myservo.write(pos);
}

void loop()
{
  
  digitalWrite(trig, HIGH); 		              // genero el alto para el pin trig
  delay(1);				                            // espero 1ms
  digitalWrite(trig, LOW);		                // genero el bajo para el pin trig
  
  tiempoDemora = pulseIn(echo, HIGH);	
  distanciaCM = tiempoDemora / 58.2;		      // en centimetros
  Serial.print("distanciaCM: ");
  Serial.println(distanciaCM);		            // envio de valor distanciaCM por serial
  
  if (distanciaCM > 0 && distanciaCM <= 10){	// entre 0 y 20 cms.
     vehiculoDetectado = true;                // Detectó el vehiculo
    }
    else{
     delay(200);				                      // demora entre datos
    }

    if(vehiculoDetectado == true)
    {
        for (pos = 5; pos <= 90; pos += 1) {   // va de 0 a 90°
        myservo.write(pos);                    // lleva el servo al valor de 'pos' 
        delay(5);                              // espero 5ms para que el servo alcance la posición
        }

        delay(3000);                            //Tiempo que tarda el brazo (servo) en 90°

        for (pos = 90; pos >= 5; pos -= 1) {    // va de 90 a 0°
        myservo.write(pos);                     // lleva el servo al valor de 'pos'
        delay(5);                               // waits 15 ms for the servo to reach the position
        }

        vehiculoDetectado = false;              //Borro la varible de detección de vehículo
    }
   
}
