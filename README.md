# EnviroGuardRover
Complete Esp32 code 
# EnviroGuard Rover 🚗🌍

An ESP32-powered smart rover** that combines **obstacle avoidance**, **toxic gas detection**, and **human presence monitoring.  
It displays real-time environment data on an LCD and triggers a buzzer alarm when hazards are detected, making it suitable for safety-critical environments.



 ##🔹 Features
- 🚧 Obstacle Avoidance: 3 ultrasonic sensors (front, left, right) for safe navigation.  
- 🧑‍🤝‍🧑 Human Presence Detection: PIR sensor detects nearby humans.  
- ☁️ Air Quality Monitoring: MQ-3 gas sensor detects toxic gases/alcohol vapors.  
- 📟 LCD Display: Shows temperature, humidity, gas levels, and human presence status.  
- 🔔 Buzzer Alarm: Alerts only when **toxic gas is detected AND a human is present**.  
- ⚡ Motor Control: L298N motor driver controls rover movement.  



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
Component           Pin(s) 
 DHT22            GPIO 4 
 PIR Sensor       GPIO 15 
 MQ-3 (AOUT)      GPIO 39 (ADC) |
 Buzzer           GPIO 2 |
 HC-SR04 (Front)  TRIG → GPIO 5, ECHO → GPIO 34 |
 HC-SR04 (Left)   TRIG → GPIO 19, ECHO → GPIO 35 |
 HC-SR04 (Right)  TRIG → GPIO 18, ECHO → GPIO 36 |
 LCD I²C          SDA → GPIO 21, SCL → GPIO 22 |
 Motor Driver     IN1=26, IN2=27, ENA=25, IN3=33, IN4=14, ENB=32 |



## 🔹 Simulation (Wokwi)
This project can be simulated online using Wokwi:  
1. Open [https://wokwi.com/projects/441582600530802689]
2. Run ▶️ the project.  
- Use sliders to simulate gas values (potentiometer).  
- Toggle PIR sensor for motion.  
- Adjust ultrasonic distance sensors to simulate obstacles.  



## 🔹 How It Works
1. The rover moves forward until an obstacle is detected.  
2. If blocked, it checks left and right ultrasonic sensors → turns in the clearer direction.  
3. The MQ-3 sensor continuously monitors air quality.  
   - If toxic gas detected and a human is present → LCD shows ⚠ GAS ALERT! and buzzer turns ON.  
4. LCD always displays live Temp, Humidity, Gas level, and Human presence.  



## 🔹 Demo Behavior
- Safe environment → LCD shows gas level + human status, rover moves.  
- Obstacle → Rover stops, turns left/right, then resumes.  
- Gas only → Rover keeps moving, no buzzer.  
- Human only → Rover keeps moving, LCD shows HUMAN:Yes.  
- Gas + Human → LCD flashes ⚠ GAS ALERT!, buzzer sounds.  



## 🔹 Future Improvements
- 📡 IoT integration (MQTT, Firebase, or ThingSpeak) for cloud monitoring.  
- 🔋 Power optimization with battery + solar.  
- 🤖 Integration with AI (ESP32-S3 or external processor) for smarter decision-making.  
- 🌐 Web dashboard for remote monitoring and control.  



## 🔹 Author
👤 Adedayo Oluwasegun Dada
Graduate Research Project – Smart Cyber-Physical Systems
