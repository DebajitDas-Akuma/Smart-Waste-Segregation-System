# Smart Waste Segregation System

An Arduino-based smart waste segregation system that automatically identifies and sorts waste into **Metal**, **Plastic**, and **Organic/Wet** categories using multiple sensors and servo-controlled mechanisms.

---

## Features

- Automatic waste detection using IR sensor
- Metal detection using metal sensor
- Moisture-based organic waste detection
- RGB color detection using color sensor
- Conveyor belt automation using DC motor
- Servo-based waste sorting mechanism
- Real-time monitoring through Serial Monitor

---

## Components Used

| Component | Quantity |
|---|---|
| Arduino Uno/Nano | 1 |
| Servo Motor | 2 |
| IR Sensor | 1 |
| Moisture Sensor | 1 |
| Metal Detection Sensor | 1 |
| TCS3200/TCS230 Color Sensor | 1 |
| L298N Motor Driver | 1 |
| DC Motor + Conveyor Belt | 1 |
| Jumper Wires | Multiple |
| Power Supply | 1 |

---

## Working Principle

### 1. Waste Detection
The IR sensor detects the presence of an object on the conveyor belt.

### 2. Metal Detection
If the metal sensor detects metal:
- The object is classified as **Metal**
- Conveyor temporarily stops
- Sorting servo rotates toward the metal bin

### 3. Color & Moisture Analysis
For non-metal objects:
- RGB values are collected from the color sensor
- Moisture values are read
- The system evaluates whether the object is:
  - Organic/Wet Waste
  - Plastic Waste

### 4. Sorting
The main servo rotates to a predefined angle:
- `180°` → Metal
- `135°` → Plastic
- `90°` → Organic
- `45°` → Mixed/Unknown

---

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| Color Sensor S0 | 8 |
| Color Sensor S1 | 12 |
| Color Sensor S2 | 4 |
| Color Sensor S3 | 2 |
| Color Sensor OUT | 7 |
| IR Sensor | 3 |
| Moisture Sensor | A0 |
| Metal Sensor | 13 |
| Sorting Servo | 10 |
| Moisture Servo | 9 |
| Motor Driver ENA | 5 |
| Motor Driver IN1 | 11 |
| Motor Driver IN2 | 6 |

---

## Algorithm

1. Start conveyor motor
2. Wait for waste detection using IR sensor
3. Check for metal presence
4. If not metal:
   - Read RGB values
   - Deploy moisture sensor
   - Measure moisture
   - Classify waste
5. Rotate sorting servo
6. Resume conveyor operation

---

## Serial Monitor Output Example

```text
______________________________________
Room Moisture Value: 520
IR : 0
Metal : Not-Detected

Color Pulse RGB
Red   : 102, 180
Green : 115, 165
Blue  : 210, 60

Evaluation of Color : plastic
sorter turning angle : 135
Metal Value : 0
Plastic Value : 1
Organic Value : 0
```

---

## Project Structure

```text
smart-waste-segregation/
│
├── sketch_dec19a.ino
├── README.md
└── images/
```

---

## Installation

### 1. Clone Repository

```bash
git clone https://github.com/your-username/smart-waste-segregation.git
```

### 2. Open Arduino IDE
Open the `.ino` file in Arduino IDE.

### 3. Install Required Library

Install:

```text
Servo.h
```

(Usually pre-installed with Arduino IDE)

### 4. Upload Code
- Select correct board and COM port
- Click Upload

---

## Future Improvements

- Machine Learning based waste classification
- IoT monitoring dashboard
- Automatic bin level detection
- Mobile app integration
- Camera-based object recognition

---

## Applications

- Smart Cities
- Automated Recycling Plants
- Schools & Science Exhibitions
- Waste Management Systems
- Environmental Projects

---

## Team / Author

Developed by \_JOY_/  
Science & Robotics Project

---

## License

This project is open-source and available under the MIT License.
