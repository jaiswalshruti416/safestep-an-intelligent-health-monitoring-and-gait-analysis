/*
 * ============================================================================
 * ESP32 Safe Step - FULLY COMPILING VERSION (FIXED CONCAT + sosPressed)
 * ============================================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <math.h>
#include <HardwareSerial.h>
#include <BluetoothSerial.h>

// ================= PIN DEFINITIONS =================
#define MPU_ADDR       0x68
#define FSR_LEFT       34
#define FSR_RIGHT      35
#define BUZZER         25
#define VIBRATION      26
#define MIC_PIN        32
#define BUTTON_PIN     33
#define ONE_WIRE_BUS   27

#define PHONE_NUMBER   "7739447323"
#define LOCATION_LINK  "https://www.google.com/maps/place/IIT+Hyderabad/@17.5846995,78.1198167,17z/data=!3m1!4b1!4m6!3m5!1s0x3bcbf1007e345c65:0xe32b239145061491!8m2!3d17.5846995!4d78.1198167!16s%2Fg%2F11wxrk8nl5!18m1!1e1?entry=ttu&g_ep=EgoyMDI2MDMxOC4xIKXMDSoASAFQAw%3D%3D"

// ================= OBJECTS =================
LiquidCrystal_I2C lcd(0x27, 16, 2);
TwoWire I2CMPU = TwoWire(1);
HardwareSerial gsm(2);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
BluetoothSerial SerialBT;

// ================= VARIABLES =================
float ax, ay, az, gForce;
float prevG = 1.0;

int stepCount = 0;
unsigned long lastStepTime = 0;

bool restMode = false;
unsigned long restStartTime = 0;

// FALL SYSTEM
bool fallActive = false;
unsigned long fallStartTime = 0;
bool fall15Sent = false;
bool fall25Sent = false;

// MIC
int baseValue = 0;
int micPeak = 0;
int strongCount = 0;
unsigned long micStart = 0;

unsigned long lastEmergency = 0;
#define ALERT_COOLDOWN 30000

// BUTTON LOGIC (improved)
unsigned long lastButtonPressTime = 0;
int buttonPressCount = 0;
bool buttonWasPressed = false;
#define DEBOUNCE_MS     50
#define DOUBLE_PRESS_WINDOW  1500

bool sosPressed = false;          // <--- FIXED: was missing

// GAIT
bool highRiskSent = false;
unsigned long highRiskStart = 0;

// ================= FUNCTIONS =================

void sendSMS(String msg) {
  if (millis() - lastEmergency < ALERT_COOLDOWN) return;
  lastEmergency = millis();

  lcd.clear();
  lcd.print("Sending SMS...");

  gsm.println("AT");          delay(800);
  gsm.println("AT+CMGF=1");   delay(1000);

  gsm.print("AT+CMGS=\"");
  gsm.print(PHONE_NUMBER);
  gsm.println("\"");          delay(1000);

  gsm.print(msg);
  delay(800);
  gsm.write(26);              // Ctrl+Z
  delay(5000);

  lcd.clear();
  lcd.print("SMS Sent");
  delay(1500);
  lcd.clear();
}

void makeCall() {
  lcd.clear();
  lcd.print("Calling...");

  gsm.println("AT");          delay(1000);
  gsm.print("ATD");
  gsm.print(PHONE_NUMBER);
  gsm.println(";");           delay(20000);

  gsm.println("ATH0");        delay(2000);

  lcd.clear();
  lcd.print("Call Ended");
  delay(1500);
  lcd.clear();
}

void readMPU() {
  I2CMPU.beginTransmission(MPU_ADDR);
  I2CMPU.write(0x3B);
  I2CMPU.endTransmission(false);
  I2CMPU.requestFrom(MPU_ADDR, 6, true);

  int16_t axRaw = (I2CMPU.read() << 8 | I2CMPU.read());
  int16_t ayRaw = (I2CMPU.read() << 8 | I2CMPU.read());
  int16_t azRaw = (I2CMPU.read() << 8 | I2CMPU.read());

  ax = axRaw / 16384.0;
  ay = ayRaw / 16384.0;
  az = azRaw / 16384.0;

  gForce = sqrt(ax*ax + ay*ay + az*az);
}

void sendBluetoothData(int left, int right, float temp, float imbalance, int steps, float gForceVal) {
  String data = String(steps) + "," +
                String(gForceVal, 2) + "," +
                String(temp, 1) + "," +
                String(left) + "," +
                String(right) + "," +
                String(imbalance, 1);

  if (SerialBT.hasClient()) {
    SerialBT.println(data);
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(FSR_LEFT,  INPUT);
  pinMode(FSR_RIGHT, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  ledcAttach(BUZZER,    3000, 10);  ledcWrite(BUZZER, 0);
  ledcAttach(VIBRATION, 1000, 8);   ledcWrite(VIBRATION, 0);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0); lcd.print("Welcome To");
  lcd.setCursor(0, 1); lcd.print("Safe Step");
  delay(3000);
  lcd.clear();

  I2CMPU.begin(18, 19);
  I2CMPU.beginTransmission(MPU_ADDR);
  I2CMPU.write(0x6B);
  I2CMPU.write(0);
  I2CMPU.endTransmission(true);

  gsm.begin(9600, SERIAL_8N1, 16, 17);
  delay(6000);

  gsm.println("AT");         delay(1500);
  gsm.println("AT+CMGF=1");  delay(1500);
  gsm.println("AT+CLIP=1");  delay(1500);

  sensors.begin();

  SerialBT.begin("SafeStep");
  Serial.println("Bluetooth Device: SafeStep");

  long sum = 0;
  for (int i = 0; i < 300; i++) {
    sum += analogRead(MIC_PIN);
    delay(2);
  }
  baseValue = sum / 300;
}

// ================= LOOP =================
void loop() {
  readMPU();
  sensors.requestTemperatures();
  float temperature = sensors.getTempCByIndex(0);

  int leftValue  = analogRead(FSR_LEFT);
  int rightValue = analogRead(FSR_RIGHT);
  bool bothFeet = (leftValue > 300 && rightValue > 300);

  // STEP DETECTION
  if (bothFeet) {
    if (gForce > 1.1 && prevG < 1.0) {
      if (millis() - lastStepTime > 200) {
        stepCount++;
        lastStepTime = millis();
      }
    }
  }
  prevG = gForce;

  // REST MODE
  if (stepCount >= 5 && !restMode) {
    restMode = true;
    restStartTime = millis();
  }

  if (restMode) {
    ledcWrite(VIBRATION, 255);
    lcd.setCursor(0, 0); lcd.print("Take Rest     ");
    lcd.setCursor(0, 1); lcd.print("Massage ON    ");

    if (millis() - restStartTime > 30000) {
      ledcWrite(VIBRATION, 0);
      restMode = false;
      stepCount = 0;
      lcd.clear();
    }
    delay(100);
    return;
  }

  // FALL DETECTION
  if (gForce > 1.5 && !fallActive && !bothFeet) {
    fallActive = true;
    fallStartTime = millis();
    fall15Sent = false;
    fall25Sent = false;
  }

  if (fallActive) {
    ledcWrite(BUZZER, 512);
    lcd.setCursor(0, 1); lcd.print("FALL DETECTED  ");

    if (bothFeet && gForce > 0.9 && gForce < 1.3) {
      fallActive = false;
      ledcWrite(BUZZER, 0);
    }

    unsigned long fallTime = (millis() - fallStartTime) / 1000;

    if (fallTime >= 15 && !fall15Sent) {
      sendSMS(String("FALL DETECTED!\nUser may be unconscious.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
      fall15Sent = true;
    }

    if (fallTime >= 25 && !fall25Sent) {
      sendSMS(String("HIGH ALERT!\nNo movement after fall.\nImmediate help needed.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
      makeCall();
      fall25Sent = true;
    }
  } else {
    ledcWrite(BUZZER, 0);
  }

  // GAIT IMBALANCE
  float imbalance = 0;
  if (bothFeet) {
    float total = leftValue + rightValue;
    float lp = (leftValue * 100.0) / total;
    float rp = (rightValue * 100.0) / total;
    imbalance = abs(lp - rp);
  }

  String gaitStatus = "Normal";

  if (imbalance > 30) {
    gaitStatus = "HighRisk";
    if (highRiskStart == 0) highRiskStart = millis();

    if (millis() - highRiskStart > 5000 && !highRiskSent) {
      sendSMS(String("GAIT WARNING!\nHigh risk of gait disorder detected.\nConsult doctor.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
      makeCall();
      highRiskSent = true;
    }
  } else if (imbalance > 15) {
    gaitStatus = "Risk";
    highRiskStart = 0;
  } else {
    gaitStatus = "Normal";
    highRiskStart = 0;
    highRiskSent = false;
  }

  // MICROPHONE
  micPeak = 0;
  for (int i = 0; i < 60; i++) {
    int diff = abs(analogRead(MIC_PIN) - baseValue);
    if (diff > micPeak) micPeak = diff;
  }

  if (micPeak > 400) {
    if (strongCount == 0) micStart = millis();
    strongCount++;
  }

  if (strongCount > 0 && millis() - micStart > 4000) {
    if (strongCount >= 2 && strongCount < 5) {
      sendSMS(String("VOICE EMERGENCY!\nUser shouted for help.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
    } else if (strongCount >= 5) {
      sendSMS(String("SEVERE VOICE EMERGENCY!\nImmediate assistance required.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
      makeCall();
    }
    strongCount = 0;
  }

  // TEMPERATURE
  if (temperature >= 40) ledcWrite(VIBRATION, 255);
  else if (!restMode) ledcWrite(VIBRATION, 0);

  // EMERGENCY BUTTON
  bool currentButton = (digitalRead(BUTTON_PIN) == LOW);

  if (currentButton && !buttonWasPressed) {
    delay(DEBOUNCE_MS);
    if (digitalRead(BUTTON_PIN) == LOW) {
      buttonPressCount++;
      lastButtonPressTime = millis();
      buttonWasPressed = true;
      sosPressed = true;
    }
  }

  if (!currentButton) {
    buttonWasPressed = false;
  }

  if (buttonPressCount > 0 && millis() - lastButtonPressTime > DOUBLE_PRESS_WINDOW) {
    lcd.clear();

    if (buttonPressCount == 1) {
      sendSMS(String("SOS ALERT!\nManual emergency button pressed.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
      lcd.print("SOS Single!");
    } else if (buttonPressCount >= 2) {
      sendSMS(String("SOS CRITICAL!\nImmediate assistance required.\nSri Eshwar College of Engineering\n") + LOCATION_LINK);
      makeCall();
      lcd.print("SOS Double!");
    }

    delay(2000);
    lcd.clear();

    buttonPressCount = 0;
    sosPressed = false;
  }

  // LCD UPDATE
  if (!fallActive) {
    char activity = 'I';
    if (bothFeet && gForce > 0.9  && gForce < 1.1)  activity = 'S';
    else if (bothFeet && gForce >= 1.2 && gForce < 2.0) activity = 'W';
    else if (bothFeet && gForce >= 2.0) activity = 'R';

    lcd.setCursor(0, 0);
    lcd.print("S:");
    lcd.print(stepCount);
    lcd.print(" G:");
    lcd.print(gForce, 1);
    lcd.print(" ");
    lcd.print(activity);
    lcd.print("   ");

    lcd.setCursor(0, 1);
    lcd.print(gaitStatus.substring(0,7));
    lcd.print(" M:");
    lcd.print(micPeak);
    lcd.print(" T:");
    lcd.print(temperature, 1);
    lcd.print("  ");
  }

  if (sosPressed && buttonPressCount > 0) {
    lcd.setCursor(0, 0); lcd.print("SOS BUTTON!   ");
    lcd.setCursor(0, 1); lcd.print("Press Again!  ");
  }

  sendBluetoothData(leftValue, rightValue, temperature, imbalance, stepCount, gForce);

  delay(200);
}
