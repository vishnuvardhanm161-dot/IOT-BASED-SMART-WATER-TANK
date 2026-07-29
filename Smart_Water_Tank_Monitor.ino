/*
  IoT Based Smart Water Tank Monitoring and Automatic Pump Control System
  --------------------------------------------------------------------
  Author : Vishnuvardhan M
  Board  : NodeMCU (ESP8266)
  Cloud  : Arduino IoT Cloud

  Description:
  Monitors water level using an ultrasonic sensor (HC-SR04), displays
  real-time status on a 16x2 I2C LCD, automatically controls a water
  pump via relay/motor driver, and syncs data to Arduino IoT Cloud for
  remote monitoring through a mobile app / web dashboard.

  IMPORTANT: Replace the placeholder credentials below with your own
  before uploading to your board. Never commit real credentials to a
  public repository — consider using a separate secrets.h file that is
  listed in .gitignore for production use.
*/

#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
#include <Arduino_DebugUtils.h>
#include <ArduinoMqttClient.h>

// ---------------- Arduino IoT Cloud credentials ----------------
// Replace these with your own values from the Arduino IoT Cloud dashboard.
const char DEVICE_LOGIN_NAME[] = "YOUR_DEVICE_LOGIN_NAME";   // e.g. xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
const char SSID[]              = "YOUR_WIFI_SSID";
const char PASS[]               = "YOUR_WIFI_PASSWORD";
const char DEVICE_KEY[]         = "YOUR_DEVICE_SECRET_KEY";

// ---------------- Cloud property declarations ----------------
void onWaterLevelStatusChange();
void onWaterLevelChange();
void onMotorStatusChange();

String water_level_Status;
int water_Level;
bool motor_Status;

void initProperties() {
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.addProperty(water_level_Status, READWRITE, ON_CHANGE, onWaterLevelStatusChange);
  ArduinoCloud.addProperty(water_Level, READWRITE, ON_CHANGE, onWaterLevelChange);
  ArduinoCloud.addProperty(motor_Status, READWRITE, ON_CHANGE, onMotorStatusChange);
}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);

// ---------------- Pin configuration ----------------
#define TRIG_PIN    D7
#define ECHO_PIN    D6
#define MOTOR_PIN1  D8   // PWM pin for motor/relay control
#define MOTOR_PIN2  D4   // Held LOW for single-direction control
#define BUZZER_PIN  D3

hd44780_I2Cexp lcd;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PIN1, OUTPUT);
  pinMode(MOTOR_PIN2, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Water Level ");
  lcd.setCursor(0, 1);
  lcd.print("Monitor Via IOT ");
  delay(2000);
  lcd.clear();
}

// Measures distance (cm) from the ultrasonic sensor to the water surface
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;
  water_Level = distance;
  return distance;
}

void loop() {
  ArduinoCloud.update();

  long distance = getDistance();
  lcd.setCursor(0, 0);
  lcd.print("Water Level: ");
  lcd.print(distance);
  lcd.print(" cm ");

  if (distance >= 10) {
    // Low water level (tank near empty) -> turn pump ON
    lcd.setCursor(0, 1);
    lcd.print("WaterLOW Pump ON ");
    analogWrite(MOTOR_PIN1, HIGH);
    digitalWrite(MOTOR_PIN2, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    water_level_Status = "Water Level Low Pump ON ";
    motor_Status = true;

  } else if (distance < 10 && distance > 5) {
    // Medium level -> pump off, no alert
    lcd.setCursor(0, 1);
    lcd.print("WaterOK PumpOFF ");
    analogWrite(MOTOR_PIN1, 0);
    digitalWrite(MOTOR_PIN2, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    water_level_Status = "Water Level OK Pump Off ";
    motor_Status = false;

  } else {
    // Tank full -> pump off
    lcd.setCursor(0, 1);
    lcd.print("TankFull PumpOFF");
    analogWrite(MOTOR_PIN1, 0);
    digitalWrite(MOTOR_PIN2, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    water_level_Status = "WaterLevel Full Pump Off ";
    motor_Status = false;
  }

  delay(1000);
}

// ---------------- Arduino IoT Cloud callback handlers ----------------
// These run automatically whenever the corresponding cloud property
// value changes (either from the device or the mobile app/dashboard).

void onWaterLevelChange() {
  Serial.println("Water level changed to: " + String(water_Level));
}

void onMotorStatusChange() {
  Serial.println("Motor status changed to: " + String(motor_Status));
}

void onWaterLevelStatusChange() {
  Serial.println("Water level status changed to: " + String(water_level_Status));
}
