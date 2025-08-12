//Necessary for display
#include <TFT_eSPI.h>
#include <TFT_eWidget.h>
#include "user_setup.h"

//Necessary for IRremote
#include <IRremote.h>     // IR remote header file
#include <Arduino.h>
#include "PinDefinitionsAndMore.h"
#include <IRremote.hpp>  // include the library

#include "TemperatureUtils.h"
#include <math.h>         // import Math library
#include <vector>         // import vector library
#include <string.h>


#define moisture_1 A0
#define moisture_2 A1
#define moisture_3 A2


#define water_pump_1 2 
#define water_pump_2 3 
#define water_pump_3 4 


#define IR_RECEIVER_PIN 5
#define DECODE_NEC

#define LED_G  6  // Green_LED
#define LED_R  7  // Red_LED


#define TEMP3 A5
#define TEMP2 A4
#define TEMP1 A3 

#define DRY_VALUE 600


// create instance of TFT display
TFT_eSPI tft = TFT_eSPI();


int counter = 0;
int count = 0;
const int flag = 2;  // three channels 
bool flag_display = false;

const int numPlants = 3;

const int moisturePins[numPlants] = {A2, A1, A0};
const int pumpPins[numPlants] = {water_pump_1, water_pump_2, water_pump_3};

const unsigned long wateringDuration = 30000;  // 30 segundos en ms
const unsigned long waitDuration = 7200000;    // 2 horas en ms

unsigned long wateringStartTime[numPlants] = {0, 0, 0};
unsigned long waitStartTime[numPlants] = {0, 0, 0};

unsigned int timesWatered[numPlants] = {0, 0, 0};

bool isWatering[numPlants] = {false, false, false};
bool isWaiting[numPlants] = {false, false, false};

void start_display()
{ 
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 2); // (x, y)
  tft.setTextColor(TFT_YELLOW);
  tft.setTextSize(3);
  tft.println("\nVascongadas \n\n Watering");
  delay(3000);
}

void setup() {
  Serial.begin(115200);


  pinMode(LED_G, OUTPUT);
  pinMode(LED_R, OUTPUT);
  
// enable IR
  IrReceiver.begin(IR_RECEIVER_PIN, ENABLE_LED_FEEDBACK);
  
  // init tft display and clear screen
  tft.begin();
  start_display();
  
  pinMode(water_pump_1, OUTPUT);
  pinMode(water_pump_2, OUTPUT);
  pinMode(water_pump_3, OUTPUT);
}

void switch_pumps(bool flag)
{
  
  for (int i = 0; i < numPlants; i++) {
   digitalWrite(pumpPins[i], flag); // turn on/off the water pumps.
   if (flag == HIGH)
    timesWatered[i]++;
  }
  
}

void loop() {
  if (IrReceiver.decode()) {
    /*
      * print a summary of received data
      */
    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      Serial.println(F("Received noise or an unknown (or not yet enabled )protocol"));
      // we have an unknown protocol here, print extend info
      IrReceiver.printIRResultRawFormatted(&Serial, true);
      IrReceiver.resume();
      // Do it here to preserve raw data for printing with printIRResultRawFormatted()
    } else {
      IrReceiver.resume();
      IrReceiver.printIRResultShort(&Serial);
      IrReceiver.printIRSendUsage(&Serial);
    }
    Serial.println();
    Serial.println(IrReceiver.decodedIRData.command);

    if (IrReceiver.decodedIRData.command == 0x40 && count % flag == 0) {
      // press on button on IR controller will generate this data 0x40
      digitalWrite(LED_G, HIGH); // turn on green led 
      count+=1;  // add to count variable  
      
      flag_display = true;
      tft.writecommand(0x11);
      delay(5);
      start_display();
      
      IrReceiver.resume(); // resume IR 
      digitalWrite(LED_G, LOW);

    } else if (IrReceiver.decodedIRData.command == 0x40 && count % flag == 1) {
      digitalWrite(LED_G, HIGH); // turn on green led 
      
      switch_pumps(HIGH);
      
      count+=1;  // add to count variable  
      
      IrReceiver.resume(); // resume IR 
      digitalWrite(LED_G, LOW);
       
    } else if (IrReceiver.decodedIRData.command == 0x19) {
      digitalWrite(LED_R, HIGH); // turn off green led 
      flag_display = false;

      // turn off display
      tft.writecommand(0x10);
      delay(5); 
      
      switch_pumps(LOW);
      
      count = 0;
      
      IrReceiver.resume();
      digitalWrite(LED_R, LOW); // turn on red led 
    }
   }
  
  float value_1 = analogRead(moisture_1);
  float value_2 = analogRead(moisture_2);
  float value_3 = analogRead(moisture_3);
  
  float ntc_1_raw_data = analogRead(TEMP1);
  float ntc_2_raw_data = analogRead(TEMP2);
  float ntc_3_raw_data = analogRead(TEMP3);
  
  TempValue ntc_1_temp = closestNumber(temp_table, ntc_1_raw_data);
  TempValue ntc_2_temp = closestNumber(temp_table, ntc_2_raw_data);
  TempValue ntc_3_temp = closestNumber(temp_table, ntc_3_raw_data);
  
  if (flag_display == 1)
  {
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(0, 0); // (x, y)
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(3);
  
    tft.println("Temp/Humidity:");
    tft.print("\t1: "); tft.print(ntc_1_temp.index);tft.print(" ");tft.println(value_1);
    tft.print("\t2: "); tft.print(ntc_2_temp.index);tft.print(" ");tft.println(value_2);
    tft.print("\t3: "); tft.print(ntc_3_temp.index);tft.print(" ");tft.println(value_3);
    tft.println("Times watered");
    tft.print("\t1: "); tft.println(timesWatered[0]);
    tft.print("\t2: "); tft.println(timesWatered[1]);
    tft.print("\t3: "); tft.println(timesWatered[2]);
    
  
//    tft.println("Humidity:");
//    tft.print("\t1: "); tft.println(value_1);
//    tft.print("\t2: "); tft.println(value_2);
//    tft.print("\t3: "); tft.println(value_3);
//    
  
//    Serial.println("Temperatures:");
//    Serial.print("\tNTC1: "); Serial.println(ntc_1_temp.index);
//    Serial.print("\tNTC2: "); Serial.println(ntc_2_temp.index);
//    Serial.print("\tNTC3: "); Serial.println(ntc_3_temp.index);
//    
//    Serial.println("Humidity:");
//    Serial.print("\tmoisture1: "); Serial.println(value_1);
//    Serial.print("\tmoisture2: "); Serial.println(value_2);
//    Serial.print("\tmoisture3: "); Serial.println(value_3);
    delay(3000);
    
  }
  else
  {
    tft.fillScreen(TFT_BLACK);
    delay(3000);
  }
   
  //delay(200);
  //Automatic watering when too dry.
  unsigned long currentMillis = millis();
  for (int i = 0; i < numPlants; i++) {
    float moistureValue = analogRead(moisturePins[i]);
  
    if (!isWatering[i] && !isWaiting[i] && moistureValue > DRY_VALUE) {
      // Empezar a regar planta i
      digitalWrite(pumpPins[i], HIGH);
      wateringStartTime[i] = currentMillis;
      isWatering[i] = true;
      timesWatered[i]++;
      Serial.print("Regando planta ");
      Serial.println(i + 1);
    }

    if (isWatering[i]) {
      if (currentMillis - wateringStartTime[i] >= wateringDuration) {
        // Parar riego planta i
        digitalWrite(pumpPins[i], LOW);
        isWatering[i] = false;
        isWaiting[i] = true;
        waitStartTime[i] = currentMillis;
        Serial.print("Parado riego planta ");
        Serial.println(i + 1);
      }
    }

    if (isWaiting[i]) {
      if (currentMillis - waitStartTime[i] >= waitDuration) {
        // Terminar periodo de espera para planta i
        isWaiting[i] = false;
        Serial.print("Listo para nuevo riego planta ");
        Serial.println(i + 1);
      }
    }
  }
}
