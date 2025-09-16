# EnviroGuard Rover 🚗🌍

An ESP32-powered smart rover that combines obstacle avoidance, toxic gas detection, and human presence monitoring.  
It displays real-time environment data on an LCD and triggers a buzzer alarm when hazards are detected, making it suitable for safety-critical environments such as factories, hospitals, and smart homes.

## 🔹 Features
- 🚧 Obstacle Avoidance: 3 × HC-SR04 ultrasonic sensors (front, left, right) for safe navigation.  
- 🧑‍🤝‍🧑 Human Presence Detection: PIR sensor detects nearby humans.  
- ☁️ Air Quality Monitoring: MQ-3 gas sensor detects toxic gases/alcohol vapors.  
- 📟 LCD Display: Shows temperature, humidity, gas levels, and human presence status.  
- 🔔 Buzzer Alarm: Alerts whenever toxic gas is detected (independent of human presence).  
- ⚡ Motor Control: L298N motor driver controls rover movement (currently ON/OFF control only).  

## 🔹 Components Used
- ESP32 DevKit V1 (38-pin)
- DHT22 – Temperature & Humidity sensor  
- PIR motion sensor (HC-SR501)
- MQ-3 gas sensor (alcohol/toxic detection)  
- 3 × Ultrasonic sensors (HC-SR04) – Front, Left, Right  
- I²C LCD (16x2) – Displays status  
- Buzzer – Hazard alarm  
- L298N Motor Driver + 2 DC Motors

## 🔹 Pin Connections (ESP32)
Component                         Pin(s) 
DHT22                                  GPIO 4 
PIR Sensor                          GPIO 15 
MQ-3 (AOUT)                      GPIO 39 (ADC) 
Buzzer                                  GPIO 2 
HC-SR04 (Front)                 TRIG → GPIO 5, ECHO → GPIO 34 
HC-SR04 (Left)                   TRIG → GPIO 19, ECHO → GPIO 35 
HC-SR04 (Right)                 TRIG → GPIO 18, ECHO → GPIO 36 
LCD I²C                                SDA → GPIO 21, SCL → GPIO 22 
Motor Driver                       IN1=26, IN2=27, ENA=25, IN3=33, IN4=14, ENB=32 

## 🔹 Performance Metrics
- Obstacle detection range: 20–200 cm (HC-SR04).  
- Ultrasonic latency: ~20–30 ms per reading.  
- Gas sensor warm-up: ~1–2 minutes.  
- Rover speed: ~0.3–0.5 m/s (depending on motor voltage).  
- Motor control: Currently ON/OFF (no PWM).  
- Power consumption:  
  - ESP32: ~160 mA active Wi-Fi OFF.  
  - Motors: 300–500 mA each under load.  
  - Total peak: ~1.2–1.5 A.  

## 🔹 Control Algorithm
1. Rover moves forward by default.  
2. If obstacle detected in front (<20 cm):  
   - Stops.  
   - Compares left vs. right distances.  
   - Turns in the clearer direction.  
   - Resumes forward motion.  
3. The MQ-3 sensor continuously monitors air quality.  
   - If toxic gas detected → LCD shows ⚠ GAS ALERT! and buzzer turns ON.  
   - If no gas, LCD shows current gas reading + human status.  
4. PIR sensor shows `HUMAN:Yes/No` on LCD but does not control the buzzer.  

## 🔹 Demo Behavior
- Safe environment→ LCD shows temperature, humidity, gas, human status; rover moves forward.  
- Obstacle detected→ Rover stops, turns left/right, continues.  
- Gas detected→ LCD flashes ⚠ GAS ALERT!, buzzer sounds (regardless of human presence).  
- Human only→ Rover keeps moving, LCD shows `HUMAN:Yes` (no buzzer).  

## 🔹 Limitations
- MQ-3 detects alcohol gases only, not full air quality.  
- PIR can false-trigger in outdoor sunlight.  
- No GPS or odometry → no mapping capability yet.  
- Obstacle avoidance is reactive only (no memory of environment).  
- Motors run at full power (ON/OFF) — no smooth speed control yet.  

## 🔹 Future Improvements
- 📡 IoT integration (MQTT, Firebase, or ThingSpeak) for cloud monitoring.  
- 🔋 Power optimization with battery + solar charging.  
- 🤖 Upgrade to ESP32-S3 + edge AI (TensorFlow Lite) for smart decision-making.  
- 🌐 Web dashboard for remote monitoring and control.  
- 🛰️ GPS + odometry for navigation and mapping.  
- ⚙️ PWM motor control for smoother speed adjustment and power efficiency.  

## 🔹 Author
👤 Adedayo Oluwasegun Dada
Undergraduate Research Project – Smart Cyber-Physical Systems