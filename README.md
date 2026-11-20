🚗 Smart Parking System

Project Overview

The Smart Parking System is an Arduino-based parking management and gate control system integrated with a Node-RED Dashboard.

The system monitors the distance of an approaching vehicle using an ultrasonic sensor, provides visual and audible warnings, automatically controls a servo-powered parking gate, monitors security using a tilt sensor, and provides real-time monitoring and control through Node-RED.

The system supports both automatic and manual operation and includes safety features to prevent the gate from closing while a vehicle is detected.

⸻

🛠 Hardware Components

The project uses:

* Arduino
* HC-SR04 Ultrasonic Sensor
* Servo Motor
* 16×2 LCD Display
* IR Receiver and Remote Control
* Tilt Sensor
* Active Buzzer
* Red LED
* Yellow LED
* Green LED
* Push Button
* Breadboard
* Jumper Wires
* USB connection to the computer

⸻

🔌 Arduino Pin Configuration

Component	Arduino Pin
Push Button	D2
Red LED	D3
Yellow LED	D4
Green LED	D5
Active Buzzer	D6
Servo Motor	D7
IR Receiver	D8
Ultrasonic TRIG	D9
Ultrasonic ECHO	D10
Tilt Sensor	D11
LCD RS	A0
LCD Enable	A1
LCD D4	A2
LCD D5	A3
LCD D6	A4
LCD D7	A5

⸻

🚦 Distance Detection

The ultrasonic sensor continuously measures the distance between the parking system and an approaching vehicle.

Distance	System Behaviour
More than 30 cm	System ready
21–30 cm	Vehicle approaching
11–20 cm	Slow down warning
6–10 cm	Vehicle should move closer
≤ 5 cm	Gate opens automatically in Auto Mode

The LCD displays the current system state, while the LEDs and buzzer provide visual and audible feedback.

⸻

🚧 Automatic Gate System

The parking gate is controlled by a servo motor.

When a vehicle reaches the required distance in Auto Mode, the gate opens automatically.

The gate remains open for approximately 10 seconds.

Before closing, the system checks the ultrasonic sensor again. If a vehicle is still detected within the safety zone, the gate remains open and displays:

CAR IN GATE – PLEASE MOVE

This prevents the gate from closing on a vehicle.

⸻

🔐 Security System

A tilt sensor is used to detect unexpected movement or tampering.

When the security sensor is triggered:

* The gate closes.
* The red LED turns on.
* The buzzer activates.
* The LCD displays a security warning.
* Node-RED displays ALARM.

The alarm can be reset using the IR remote or the physical push button.

⸻

🎮 IR Remote Functions

Key	Function
0	Reset security alarm
1	Open gate
2	Safely close gate
3	Switch Auto / Manual mode
4	Sound ON / OFF
5	Display cars entered
6	Display live distance
7	Lock / Unlock gate
8	Master System ON / OFF
9	Demo mode

⸻

📊 Node-RED Dashboard

The Arduino communicates with Node-RED using serial communication at 9600 baud.

Communication is two-way: Arduino sends live information to Node-RED, while Node-RED can send control commands back to the Arduino.

The dashboard contains two main pages.

⸻

Page 1 – Smart Parking Live Monitor

The Live Monitor displays:

* Alarm Status
* Mode Status
* System Status
* Gate Status
* Parking Status
* Live Distance Gauge
* Distance Over Time Chart

Sensor readings are displayed in real time.

Invalid/no-detection ultrasonic readings such as 999 are filtered before being sent to the chart and statistical calculations.

⸻

Page 2 – Statistics & Control

The Statistics & Control page contains:

* Average Distance
* Minimum Distance
* Maximum Distance
* Distance Trend
* Adjustable Parking Threshold
* Cars Entered Counter
* OPEN GATE button
* CLOSE GATE button
* RESET STATISTICS button

⸻

📈 Live Statistics

Node-RED calculates statistics from recent valid ultrasonic readings.

The dashboard calculates:

* Average Distance
* Minimum Distance
* Maximum Distance

A rolling window of recent readings is used for these calculations.

The Distance Trend indicates whether the measured distance is:

* ↑ INCREASING
* ↓ DECREASING
* → STABLE

The RESET STATISTICS button clears the stored statistics so a new calculation window can begin.

⸻

🎚 Adjustable Parking Threshold

The dashboard includes an adjustable parking threshold slider.

The user can modify the parking threshold while the system is running without changing the Arduino code.

For example, when the threshold is set to 30 cm:

* Distance ≤ 30 cm → OCCUPIED
* Distance > 30 cm → FREE

This allows the parking detection threshold to be adjusted directly from Node-RED.

⸻

🔄 Two-Way Communication

The project implements two-way serial communication between Arduino and Node-RED.

Arduino → Node-RED

Arduino sends:

* Distance
* Gate Status
* Cars Entered
* System Status
* Operating Mode
* Security Status

Node-RED → Arduino

Node-RED sends control commands including:

* OPEN
* CLOSE

The OPEN GATE dashboard button physically opens the servo-controlled gate.

The CLOSE GATE button requests the gate to close.

Before closing, Arduino performs a safety check using the ultrasonic sensor. If a vehicle is detected within 20 cm, the close command is rejected.

This prevents the gate from closing on a vehicle.

⸻

🛡 Safety Features

The project includes:

* Vehicle detection before gate closing
* Gate closing prevention when a vehicle is in the safety zone
* Tilt-based security alarm
* Security lock mode
* Master ON/OFF control
* Invalid ultrasonic reading filtering
* Manual and automatic operation modes
* Safe remote gate closing
* Safe dashboard gate closing

⸻

🎨 Custom Dashboard Design

The Node-RED Dashboard uses Dashboard 2 ui-template with custom CSS.

The custom interface includes:

* Custom dashboard header
* Styled cards
* Rounded interface elements
* Improved spacing
* Customized control buttons
* 🟢 Green OPEN GATE button
* 🔴 Red CLOSE GATE button
* 🟠 Orange RESET STATISTICS button
* Separate Live Monitor and Statistics & Control pages

This provides a clearer and more product-like interface than the default Node-RED Dashboard styling.

⸻

⭐ Advanced Dashboard Features

The completed dashboard includes:

* Real-time sensor monitoring
* Live distance gauge
* Historical distance chart
* Invalid-data filtering
* Average, minimum and maximum calculations
* Rolling statistics
* Distance trend detection
* Adjustable threshold
* Threshold-based FREE/OCCUPIED status
* Statistics reset
* Two-way Arduino communication
* Physical servo control from Node-RED
* Gate safety checking
* Multiple dashboard pages
* Custom CSS styling

⸻

📁 Repository Files

smartparking_final2short.ino

This is the final Arduino code used by the completed Smart Parking System.

It contains:

* Ultrasonic distance sensing
* Servo gate control
* LCD control
* LED indicators
* Active buzzer control
* IR remote control
* Tilt security system
* Vehicle counter
* Automatic and manual modes
* Gate safety logic
* Serial communication
* Node-RED OPEN/CLOSE command handling

flows.json

This is the exported Node-RED flow and Dashboard configuration.

It contains:

* Serial communication
* Sensor data processing
* Invalid reading filtering
* Live distance gauge
* Distance chart
* Average / Minimum / Maximum statistics
* Distance trend
* Adjustable parking threshold
* Parking status logic
* Gate controls
* Statistics reset
* Dashboard pages
* Custom CSS styling

smartparking_final.ino

This is an earlier version of the Arduino program kept in the repository for development history/reference.

The final version used for the completed project is:

smartparking_final2short.ino

⸻

▶️ How to Run the Project

1. Connect the Arduino and all hardware components.
2. Open smartparking_final2short.ino in the Arduino IDE.
3. Upload the program to the Arduino.
4. Keep the Arduino connected through USB.
5. Close the Arduino Serial Monitor if it is using the serial port.
6. Start Node-RED.
7. Import flows.json if the flow is not already installed.
8. Deploy the Node-RED flow.
9. Ensure the Arduino serial connection is configured at 9600 baud.
10. Open the Node-RED Dashboard.
11. Use Smart Parking – Live Monitor for real-time monitoring.
12. Use Statistics & Control for statistics, threshold adjustment and gate control.

⸻

🎯 Final Result

The completed Smart Parking System combines embedded hardware, real-time sensing, automated control, security monitoring, safety logic, live statistics, data visualization and two-way communication.

The system can monitor approaching vehicles, automatically operate a physical parking gate, prevent unsafe gate closing, provide security alerts, calculate live statistics and allow real-time monitoring and control through a customized Node-RED Dashboard.
