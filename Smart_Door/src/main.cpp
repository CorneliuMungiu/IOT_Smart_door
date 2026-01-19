#include <Arduino.h>
#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>


#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
const int SERVO_PIN = 19;
const String PASSWORD = "1234";
const String PANIC_PASSWORD = "9999";


Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
BLECharacteristic *pCharacteristic;
bool deviceConnected = false;
int currentPos = 0;
int failedAttempts = 0;
bool isLocked = false;
unsigned long lockStartTime = 0;


class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
      Serial.println("Device Connected");
      lcd.setCursor(0, 0);
      lcd.print("Enter Password: ");
    };

    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      Serial.println("Device Disconnected");
      lcd.setCursor(0, 0);
      lcd.print("Waiting for BT...");
      pServer->getAdvertising()->start();
    }
};

class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      String value = pCharacteristic->getValue().c_str(); 
      if (value.length() > 0) {
        if (isLocked) {
            Serial.println("System is Locked!");
            return;
        }

        Serial.print("Received: ");
        Serial.println(value);

        if (value == PASSWORD || value == PANIC_PASSWORD) {
            Serial.println("Unlocked!");
            failedAttempts = 0;
            
            lcd.setCursor(0, 1);
            if (value == PANIC_PASSWORD) {
                 lcd.print("911 Called!!!   ");
                 Serial.println("PANIC: 911 Called");
            } else {
                 lcd.print("Unlocked!       ");
            }
            

            for (int pos = 0; pos <= 180; pos += 2) { 
                myServo.write(pos);
                delay(10);
            }
            delay(2000);

            for (int pos = 180; pos >= 0; pos -= 2) { 
                myServo.write(pos);
                delay(10);
            }
            
            lcd.setCursor(0, 1);
            lcd.print("Locked.         ");

        } else {
            failedAttempts++;
            Serial.print("Wrong Password. Attempts: ");
            Serial.println(failedAttempts);

            if (failedAttempts >= 3) {
                isLocked = true;
                lockStartTime = millis();
                Serial.println("SYSTEM LOCKED");
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("System Locked!  ");
                lcd.setCursor(0, 1);
                lcd.print("System locked!!!");
            } else {
                Serial.println("Wrong Password");
                lcd.setCursor(0, 1);
                lcd.print("Wrong Password! ");
                delay(2000);
                lcd.setCursor(0, 1);
                lcd.print("                ");
            }
        }
      }
    }
};

void setup() {
  Serial.begin(115200);


  Wire.begin(26, 27);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Starting BLE...");


  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myServo.setPeriodHertz(50); 
  myServo.attach(SERVO_PIN, 500, 2400);
  myServo.write(0);


  BLEDevice::init("ESP32_Secure_Door");
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_READ   |
                      BLECharacteristic::PROPERTY_WRITE  |
                      BLECharacteristic::PROPERTY_NOTIFY |
                      BLECharacteristic::PROPERTY_INDICATE
                    );

  pCharacteristic->setCallbacks(new MyCallbacks());
  pCharacteristic->addDescriptor(new BLE2902());

  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(false);
  pAdvertising->setMinPreferred(0x0);
  BLEDevice::startAdvertising();
  
  Serial.println("BLE Started. Waiting for client...");
  lcd.setCursor(0, 0);
  lcd.print("Waiting for BT...");
  lcd.setCursor(0, 1);
  lcd.print("                ");
}

void loop() {

  if (isLocked) {
      if (millis() - lockStartTime >= 10000) {
          isLocked = false;
          failedAttempts = 0;
          Serial.println("System Unlocked");

          lcd.setCursor(0, 0);
          lcd.print("Enter Password: ");
          lcd.setCursor(0, 1);
          lcd.print("                ");
      }
  }
  delay(100); 
}
