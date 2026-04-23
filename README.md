<img width="1200" height="1600" alt="image" src="https://github.com/user-attachments/assets/41917b67-3983-4796-893d-f4a2e64ebdd7" />
<img width="1200" height="1600" alt="image" src="https://github.com/user-attachments/assets/2f1537dc-d00a-4343-986d-eee4398cd02d" />

Safe Step – Smart Wearable Safety & Health Monitoring System
📌 Project Overview

Safe Step is an advanced ESP32-based smart wearable safety system designed to assist elderly people, women, patients, and physically vulnerable individuals. It continuously monitors movement, gait balance, falls, temperature, emergency voice signals, and manual SOS input.

The device uses multiple sensors integrated with the ESP32 microcontroller and provides alerts through:

📱 SMS Notifications
📞 Automatic Calling
🔔 Buzzer Alarm
📳 Vibration Feedback
📺 LCD Live Display
📶 Bluetooth Data Monitoring

This project combines health monitoring + personal safety + smart emergency response into one portable wearable solution.

🎯 Main Objectives
Detect accidental falls instantly
Monitor walking imbalance / gait disorders
Count steps and detect movement activity
Detect voice emergencies (shouting/help cries)
Manual SOS emergency button
Body temperature monitoring
Rest reminder after walking
Real-time LCD monitoring
Bluetooth health data transmission
Immediate family alert system
⚙️ Hardware Components Used
Component	Quantity
ESP32 Dev Board	1
MPU6050 Accelerometer/Gyroscope	1
FSR Force Sensors	2
DS18B20 Temperature Sensor	1
SIM800L / GSM Module	1
I2C LCD 16x2 Display	1
Buzzer	1
Vibration Motor	1
Microphone Sensor	1
Push Button	1
Battery / Power Supply	1


🧠 Features Explained
1️⃣ Fall Detection System

Using MPU6050, the device detects sudden high-force body impact.

Process:
If body acceleration exceeds threshold
Feet lose ground contact
Fall mode activates
Response:
🔔 Buzzer ON
LCD shows FALL DETECTED
After 15 sec → SMS sent
After 25 sec → Auto Call + Critical SMS
2️⃣ Step Counter

Tracks walking steps using:

Foot pressure sensors
Body acceleration changes

Used for:

Daily fitness
Mobility monitoring
Activity tracking
3️⃣ Rest Mode / Massage Alert

After 5 steps:

Device activates vibration motor
Suggests user to take rest
Works for 30 seconds

Useful for:

Elderly people
Patients
Recovery users
4️⃣ Gait Imbalance Detection

Compares left foot pressure vs right foot pressure.

If imbalance:
15%+ → Risk
30%+ → High Risk

If high risk continues for 5 sec:

SMS sent
Auto call made

Useful for:

Stroke patients
Parkinson patients
Leg weakness detection
5️⃣ Voice Emergency Detection

Microphone listens for loud distress sounds.

Examples:

Help!
Shouting
Crying loudly
Response:
Medium emergency → SMS
Severe emergency → SMS + Call
6️⃣ Body Temperature Monitoring

Using DS18B20 sensor

If temperature ≥ 40°C:

Vibration alert activates

Useful for fever detection.

7️⃣ Manual SOS Button

Single press:

Sends SOS SMS

Double press:

Sends Critical SOS SMS
Makes automatic call
8️⃣ Bluetooth Monitoring

ESP32 transmits real-time data via Bluetooth:

Data sent:

Steps, GForce, Temp, Left Pressure, Right Pressure, Imbalance

Can connect with mobile app.

📺 LCD Display Output

Top Line:

Steps | G-Force | Activity

Bottom Line:

Gait Status | Mic Peak | Temperature

Activities:

Symbol	Meaning
I	Idle
S	Standing
W	Walking
R	Running
📱 SMS Alert Messages

Examples:

Fall Alert
FALL DETECTED!
User may be unconscious.
Gait Warning
High risk gait disorder detected.
Consult doctor.
SOS Alert
Manual emergency button pressed.
🔥 Why This Project is Unique

✅ Combines Safety + Health Monitoring
✅ Automatic Emergency Response
✅ Real-time Mobility Analysis
✅ Smart Fall Detection
✅ Wearable Friendly
✅ Low Cost
✅ Portable
✅ Useful in Real Life

👨‍⚕️ Best Use Cases
Elderly People
Women Safety Device
Stroke Recovery Patients
Parkinson Patients
Disabled Users
Home Alone Users
Smart Hospitals
Caretaker Monitoring
💻 Software Used
Arduino IDE
Embedded C++
ESP32 Libraries
Bluetooth Serial
GSM AT Commands
📚 Libraries Used
Wire.h
LiquidCrystal_I2C.h
OneWire.h
DallasTemperature.h
BluetoothSerial.h
HardwareSerial.h
math.h

🚀 Future Improvements
GPS Live Tracking
Mobile App Dashboard
Cloud Health Monitoring
AI Fall Prediction
Heart Rate Sensor
ECG Sensor
Voice Assistant
WiFi Notification System
📷 Final Output Idea

Wearable shoe/smart slipper device that monitors:

Walking
Balance
Temperature
Emergency situations

And automatically contacts family.

📌 Conclusion

Safe Step is a life-saving wearable IoT project designed to improve personal safety and healthcare. It intelligently detects danger situations and automatically responds without needing user action.

This system can become a powerful product for elder care, women safety, and patient monitoring.
