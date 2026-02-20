#include "BluetoothSerial.h"
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Ultrasonic.h>

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

#define SERVO_PIN1 15  // servo arriba abajo
#define SERVO_PIN2 2   //   servo lados
#define Rele1_M1 19
//#define Rele2_M1 12
#define Rele1_M2 18
//#define Rele2_M2 27
const int Dac_Vel = 25;
const int Dac_Vel_2 = 26;

/*const int echoPin_1 = 13;
const int trigPin_1 = 12;
const int echoPin_2 = 14;
const int trigPin_2 = 27;
const int echoPin_3 = 33;
const int trigPin_3 = 32;
const int echoPin_4 = 35;
const int trigPin_4 = 34;*/

bool bluetoothConnected = false;

float vel = 0.0;
float vel_2 = 0.0;
float velocidad_1 = 0.0;

String inicio_oruga = "INICIANDO ROBOT ...";
int ancho_LCD = 20;
int tamano_LCD = 20;
int stringStart, stringStop = 0;
int scrollCursor = ancho_LCD;

Servo servo1;
Servo servo2;
/*Ultrasonic ultrasonic_1(trigPin_1, echoPin_1);
Ultrasonic ultrasonic_2(trigPin_2, echoPin_2);
Ultrasonic ultrasonic_3(trigPin_3, echoPin_3);
Ultrasonic ultrasonic_4(trigPin_4, echoPin_4);*/
BluetoothSerial SerialBT;
String readString;

//LiquidCrystal_I2C lcd(0x3F, 16, 2);  // Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 20, 4);  // Set the LCD address to 0x27 for a 16 chars and 2 line display

void setup() {
  lcd.init();                      // Initialize the LCD
  lcd.backlight();                 // Turn on the backlight
  lcd.clear();                     // Clear the LCD screen
  lcd.setCursor(scrollCursor, 3);  // Set the cursor to the first column and first row
  //lcd.print(inicio_oruga.substring(stringStart,stringStop));
  lcd.print(inicio_oruga);
  delay(2000);
  servo1.attach(SERVO_PIN1);
  servo2.attach(SERVO_PIN2);
  pinMode(Rele1_M1, OUTPUT);
  pinMode(Rele1_M2, OUTPUT);
  pinMode(Dac_Vel, OUTPUT);
  vel = 0.0;
  vel_2 = 0.0;
  dacWrite(Dac_Vel, vel);
  dacWrite(Dac_Vel_2, vel_2);
  Serial.begin(115200);           // Inicializa la comunicación serial
  SerialBT.begin("ESP32_Oruga");  //Bluetooth device name
  Serial.println("The device started, now you can pair it with bluetooth!");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("READY");
  lcd.setCursor(0, 1);
  lcd.print("TO >>");
  lcd.setCursor(0, 2);
  lcd.print("RACE");
}

void loop() {

  while (SerialBT.available()) {
    delay(50);
    char c = SerialBT.read();
    readString += c;
  }

  if (!SerialBT.connected() && bluetoothConnected) {
    dacWrite(Dac_Vel, 0);
    dacWrite(Dac_Vel_2, 0);
    bluetoothConnected = false;
    Serial.println("****DESCONEXION BLUETOOTH****");
    lcd.clear();
    lcd.setCursor(0, 1);
    lcd.print("****DESCONECTADO****");
  } else if (SerialBT.connected() && !bluetoothConnected) {
    bluetoothConnected = true;
    SerialBT.println("---CONEXION ESTABLECIDA---");
    Serial.println("---CONEXION ESTABLECIDA---");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  ----CONEXION----  ");
    lcd.setCursor(0, 2);
    lcd.print(" ----ESTABLECIDA----");
    delay(1000);
  }

  /*int distance_1 = ultrasonic_1.read(CM);
  int distance_2 = ultrasonic_2.read(CM);
  int distance_3 = ultrasonic_3.read(CM);
  long distance_4 = ultrasonic_4.read(CM);*/
  /*lcd.clear();
  lcd.setCursor(0, 2);
  lcd.print("SENSOR  1  2  3  4");
  lcd.setCursor(7, 3);
  lcd.print(distance_1);
  lcd.setCursor(10, 3);
  lcd.print(distance_2);
  lcd.setCursor(13, 3);
  lcd.print(distance_3);
  lcd.setCursor(16, 3);
  lcd.print(distance_4);*/

  if (readString.length() > 0) {
    Serial.println(readString);
    velocidad_1 = 0.0;
    dacWrite(Dac_Vel, velocidad_1);
    dacWrite(Dac_Vel_2, velocidad_1);

    /*if (readString == "AUTO") {  // AUTOMATICO
      SerialBT.println("/---INICIO MODO AUTOMATICO---/");
      if (sensorValue2 == 0 || sensorValue3 == 0) {
        SerialBT.println("->DETECTA SENSOR 2y3");
        analogWrite(MotFwd1, 190);
        analogWrite(MotRev1, 0);
        analogWrite(MotFwd2, 0);
        analogWrite(MotRev2, 190);
        delay(90);  //100
        analogWrite(MotFwd1, 0);
        analogWrite(MotRev1, 200);
        analogWrite(MotFwd2, 0);
        analogWrite(MotRev2, 200);
        delay(100);
      } else if (sensorValue2 == 0 || sensorValue3 == 0 && sensorValue1 == 0) {
        SerialBT.println("->DETECTA 1,2y3");
        analogWrite(MotFwd1, 0);
        analogWrite(MotRev1, 200);
        analogWrite(MotFwd2, 0);
        analogWrite(MotRev2, 80);
      } else if (sensorValue2 == 0 || sensorValue3 == 0 && sensorValue4 == 0) {
        SerialBT.println("->DETECTA 4,2y3");
        analogWrite(MotFwd1, 80);
        analogWrite(MotRev1, 0);
        analogWrite(MotFwd2, 200);
        analogWrite(MotRev2, 0);
      } else if (sensorValue1 == 0) {
        SerialBT.println("->DETECTA SENSOR 1");
        analogWrite(MotFwd1, 0);
        analogWrite(MotRev1, 200);
        analogWrite(MotFwd2, 100);
        analogWrite(MotRev2, 0);
      } else if (sensorValue4 == 0) {
        SerialBT.println("->DETECTA SENSOR 4");
        analogWrite(MotFwd1, 0);
        analogWrite(MotRev1, 100);
        analogWrite(MotFwd2, 200);
        analogWrite(MotRev2, 0);
      } else {
        SerialBT.println("SIN OBSTACULOS");
        analogWrite(MotFwd1, 0);
        analogWrite(MotRev1, 80);
        analogWrite(MotFwd2, 180);
        analogWrite(MotRev2, 0);
      }
    }*/

    int startPos = readString.indexOf('-');              // Busca la posición del carácter '-' en la cadena
    if (startPos != -1) {                                // Si se encuentra el carácter '*'
      float posX_0 = readString.indexOf('X', startPos);  // Busca la posición de 'X' después del '*'
      float posY_0 = readString.indexOf('Y', startPos);  // Busca la posición de 'Y' después del '*'

      if (posX_0 != -1 && posY_0 != -1) {                                // Si se encuentran ambos caracteres
        String valueX_0 = readString.substring(posX_0 + 1, posX_0 + 3);  // Extrae los dos caracteres después de 'X'
        String valueY_0 = readString.substring(posY_0 + 1, posY_0 + 3);  // Extrae los dos caracteres después de 'Y'

        float X_0 = valueX_0.toFloat();  // Convierte el valor de X a entero
        float Y_0 = valueY_0.toFloat();  // Convierte el valor de Y a entero

        velocidad_1 = 0.0;
        dacWrite(Dac_Vel, velocidad_1);
        dacWrite(Dac_Vel_2, velocidad_1);
        digitalWrite(Rele1_M1, HIGH);
        digitalWrite(Rele1_M2, HIGH);
        SerialBT.print("INICIO VEL CERO: ");
        SerialBT.println(velocidad_1);
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("        CERO       ");
        lcd.setCursor(8, 2);
        lcd.print(velocidad_1);

        if (Y_0 < 35) {
          velocidad_1 = map(Y_0, 0.0, 45.0, 125.0, 0.0);
          dacWrite(Dac_Vel, velocidad_1);
          dacWrite(Dac_Vel_2, velocidad_1);
          digitalWrite(Rele1_M1, HIGH);
          digitalWrite(Rele1_M2, HIGH);
          SerialBT.print("*DELANTE, ");
          SerialBT.println(velocidad_1);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("      ADELANTE     ");
          lcd.setCursor(8, 2);
          lcd.print(velocidad_1);

        } else if (Y_0 > 65) {
          velocidad_1 = map(Y_0, 55.0, 99.0, 0.0, 125.0);
          dacWrite(Dac_Vel, velocidad_1);
          dacWrite(Dac_Vel_2, velocidad_1);
          digitalWrite(Rele1_M1, LOW);
          digitalWrite(Rele1_M2, LOW);
          SerialBT.print("*ATRAS, ");
          SerialBT.println(velocidad_1);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("       ATRAS      ");
          lcd.setCursor(8, 2);
          lcd.print(velocidad_1);
        } else if (X_0 < 35) {
          velocidad_1 = map(X_0, 0.0, 45.0, 125.0, 0.0);
          dacWrite(Dac_Vel, velocidad_1);
          dacWrite(Dac_Vel_2, velocidad_1);
          digitalWrite(Rele1_M1, LOW);
          digitalWrite(Rele1_M2, HIGH);
          SerialBT.print("*IZQ, ");
          SerialBT.println(velocidad_1);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("     IZQUIERDA    ");
          lcd.setCursor(8, 2);
          lcd.print(velocidad_1);

        } else if (X_0 > 65) {
          velocidad_1 = map(X_0, 55.0, 99.0, 0.0, 125.0);
          dacWrite(Dac_Vel, velocidad_1);
          dacWrite(Dac_Vel_2, velocidad_1);
          digitalWrite(Rele1_M1, HIGH);
          digitalWrite(Rele1_M2, LOW);
          SerialBT.print("*DERE, ");
          SerialBT.println(velocidad_1);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("      DERECHA     ");
          lcd.setCursor(8, 2);
          lcd.print(velocidad_1);
        } else {
          velocidad_1 = 0.0;
          dacWrite(Dac_Vel, velocidad_1);
          dacWrite(Dac_Vel_2, velocidad_1);
          digitalWrite(Rele1_M1, HIGH);
          digitalWrite(Rele1_M2, HIGH);
          SerialBT.print("*STATIC, ");
          SerialBT.println(velocidad_1);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("       QUIETO      ");
          lcd.setCursor(8, 2);
          lcd.print(velocidad_1);
        }
      }
    }

    int startPos_1 = readString.indexOf('*');            // Busca la posición del carácter '*' en la cadena
    if (startPos_1 != -1) {                              // Si se encuentra el carácter '*'
      int posX_1 = readString.indexOf('X', startPos_1);  // Busca la posición de 'X' después del '*'
      int posY_1 = readString.indexOf('Y', startPos_1);  // Busca la posición de 'Y' después del '*'

      if (posX_1 != -1 && posY_1 != -1) {                                // Si se encuentran ambos caracteres
        String valueX_1 = readString.substring(posX_1 + 1, posX_1 + 3);  // Extrae los dos caracteres después de 'X'
        String valueY_1 = readString.substring(posY_1 + 1, posY_1 + 3);  // Extrae los dos caracteres después de 'Y'
        int X_1 = valueX_1.toInt();                                      // Convierte el valor de X a entero
        int Y_1 = valueY_1.toInt();                                      // Convierte el valor de Y a entero
        Y_1 = map(Y_1, 0, 99, 55, 170);
        X_1 = map(X_1, 0, 99, 180, 0);
        servo1.write(Y_1);
        servo2.write(X_1);
        /*SerialBT.print("Y:, ");
        SerialBT.println(Y_1);
        SerialBT.print("X:, ");
        SerialBT.println(X_1);*/
      }
    }

    int startPos_2 = readString.indexOf('.');              // Busca la posición del carácter '.' en la cadena
    if (startPos_2 != -1) {                                // Si se encuentra el carácter '.'
      float posV_2 = readString.indexOf('V', startPos_2);  // Busca la posición de 'X' después del '.'

      if (posV_2 != -1) {                                    // Si se encuentran ambos caracteres
        String valueV_2 = readString.substring(posV_2 + 1);  // Extrae el valor después de 'V'
        float V_2 = valueV_2.toFloat();
        vel_2 = V_2;
        vel = V_2;
        SerialBT.print("SET_VEL: ");
        SerialBT.println(V_2);
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("VELOCIDAD:");
        lcd.setCursor(0, 2);
        lcd.print("ASIGNADA:");
        lcd.setCursor(0, 3);
        lcd.print(vel);
        lcd.setCursor(5, 3);
        lcd.print(vel_2);
      }
    }

    int texto_personalizado = readString.indexOf('+');            // Busca la posición del carácter '.' en la cadena
    if (texto_personalizado != -1) {                              // Si se encuentra el carácter '.'
      SerialBT.println("PROFE... ");
      lcd.clear();
      lcd.setCursor(7, 0);
      lcd.print("PROFE");
      lcd.setCursor(5, 2);
      lcd.print("AYUDANOS");
      lcd.setCursor(3, 3);
      lcd.print("POR FAVOR :')");
    }
    if (readString == "v1") {  // VELOCIDAD 1
      vel = 120;
      vel_2 = 120;
      SerialBT.print("*---M1_VEL_1 , ");
      SerialBT.println(vel);
      SerialBT.print("M2_VEL_1 , ");
      SerialBT.println(vel_2);
      lcd.clear();
      lcd.setCursor(0, 2);
      lcd.print("VEL:");
      lcd.setCursor(0, 3);
      lcd.print(vel);
    }
    if (readString == "v2") {  // VELOCIDAD 2
      vel = 150;
      vel_2 = 150;
      SerialBT.print("*---M1_VEL_2 , ");
      SerialBT.println(vel);
      SerialBT.print("M2_VEL_2 , ");
      SerialBT.println(vel_2);
      lcd.clear();
      lcd.setCursor(0, 2);
      lcd.print("VEL:");
      lcd.setCursor(0, 3);
      lcd.print(vel);
    }
    if (readString == "v3") {  // VELOCIDAD 3
      vel = 220;
      vel_2 = 220;
      SerialBT.print("*---M1_VEL_3 , ");
      SerialBT.println(vel);
      SerialBT.print("M2_VEL_3 , ");
      SerialBT.println(vel_2);
      lcd.clear();
      lcd.setCursor(0, 2);
      lcd.print("VEL:");
      lcd.setCursor(0, 3);
      lcd.print(vel);
    }

    if (readString == "W") {  // MOVE FORWARD
      dacWrite(Dac_Vel, vel);
      dacWrite(Dac_Vel_2, vel_2 + 5);
      digitalWrite(Rele1_M1, HIGH);
      digitalWrite(Rele1_M2, HIGH);
      SerialBT.print("*DELANTE, ");
      SerialBT.println(vel);
      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("      ADELANTE     ");
    }
    if (readString == "S") {  // MOVE BACKWARD
      dacWrite(Dac_Vel, vel);
      dacWrite(Dac_Vel_2, vel_2 + 5);
      digitalWrite(Rele1_M1, LOW);
      digitalWrite(Rele1_M2, LOW);
      SerialBT.print("*ATRAS, ");
      SerialBT.println(vel);
      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("       ATRAS      ");
    }
    if (readString == "A") {  // ROTATE LEFT SIDE
      dacWrite(Dac_Vel, vel);
      dacWrite(Dac_Vel_2, vel_2 + 5);
      digitalWrite(Rele1_M1, LOW);
      digitalWrite(Rele1_M2, HIGH);
      SerialBT.print("*IZQ, ");
      SerialBT.println(vel);
      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("     IZQUIERDA    ");
    }
    if (readString == "D") {  // ROTATE RIGHT SIDE
      dacWrite(Dac_Vel, vel);
      dacWrite(Dac_Vel_2, vel_2 + 5);
      digitalWrite(Rele1_M1, HIGH);
      digitalWrite(Rele1_M2, LOW);
      SerialBT.print("*DERE, ");
      SerialBT.println(vel);
      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("      DERECHA     ");
    }
    if (readString == "STOP") {  // STOP
      vel = 0.0;
      vel_2 = 0.0;
      dacWrite(Dac_Vel, vel);
      dacWrite(Dac_Vel_2, vel_2);
      SerialBT.print("STOP, ");
      SerialBT.println(vel);
      lcd.clear();
      lcd.setCursor(0, 1);
      lcd.print("       QUIETO      ");
    }
    if (readString == "1") {  // Servo Arriba abajo
      Serial.print(Serial.read());
      SerialBT.print("*Serv1");
      servo1.write(20);
    }
    if (readString == "2") {
      Serial.print(Serial.read());
      SerialBT.print("*Serv11");
      servo1.write(180);
    }
    if (readString == "12") {
      Serial.print(Serial.read());
      SerialBT.print("*Serv1_medio");
      servo1.write(80);
    }
    if (readString == "3") {  //Servo Lados
      Serial.print(Serial.read());
      SerialBT.print("*Serv2");
      servo2.write(0);
    }
    if (readString == "4") {
      Serial.print(Serial.read());
      SerialBT.print("*Serv22");
      servo2.write(180);
    }
    if (readString == "34") {
      Serial.print(Serial.read());
      SerialBT.print("*Serv2_medio");
      servo2.write(90);
    }
    readString = "";
  }
}
