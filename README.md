🚗 Smart Parking System

Concept

The Smart Parking System is an Arduino and Node-RED based parking assistant designed to make vehicle entry safer and easier. An ultrasonic sensor continuously measures the distance of an approaching vehicle, while LEDs, an LCD, a servo-controlled barrier and other outputs provide immediate physical feedback.

The system can automatically open the gate when a vehicle reaches the required distance and includes safety logic to prevent the gate from closing while a vehicle is detected. An IR remote and physical button provide additional local controls.

A Node-RED dashboard allows the user to monitor the system in real time, view distance history and live statistics, adjust the parking threshold and control the physical gate remotely. The project demonstrates how real-world sensor data can be transformed into meaningful information and two-way control.

⸻

🎯 Target Tier

Tier 2 – Advanced / Full Project

This project targets Tier 2.

Tier 1 Requirements

* [x]	Clear Smart Parking concept
* [x]	At least two different measuring inputs
* [x]	Physical outputs/actuators react to sensor data
* [x]	Arduino sends data over serial
* [x]	Node-RED processes and validates incoming messages
* [x]	Invalid ultrasonic readings are filtered
* [x]	Real-time dashboard monitoring
* [x]	Distance history chart
* [x]	Distance gauge
* [x]	Live Average, Minimum and Maximum statistics
* [x]	Threshold-based parking status
* [x]	Structured and commented Arduino code using functions
* [ ]	Analog sensor raw value (0–1023) displayed next to its converted value

Tier 2 Requirements

* [x]	At least three input components: ultrasonic sensor, tilt switch, IR receiver and push button
* [x]	Two-way Arduino ↔ Node-RED communication
* [x]	OPEN GATE dashboard control changes the physical servo
* [x]	CLOSE GATE dashboard control changes the physical servo
* [x]	Safety logic prevents unsafe gate closing
* [x]	Adjustable parking threshold from the dashboard
* [x]	Rolling live statistics
* [x]	Distance Trend: INCREASING / DECREASING / STABLE
* [x]	RESET STATISTICS control
* [x]	Dashboard divided into two pages with different purposes
* [x]	Custom Dashboard styling using ui-template and CSS

⸻

🛠 Hardware Components

The project uses:

* Arduino UNO
* HC-SR04 Ultrasonic Sensor
* Servo Motor
* 16×2 LCD Display
* IR Receiver and Remote Control
* Tilt Switch
* Active Buzzer
* Red LED
* Yellow LED
* Green LED
* Push Button
* Potentiometer for LCD contrast
* Breadboard
* Resistors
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
Servo Motor Signal	D7
IR Receiver Signal	D8
Ultrasonic TRIG	D9
Ultrasonic ECHO	D10
Tilt Switch	D11
LCD RS	A0
LCD Enable	A1
LCD D4	A2
LCD D5	A3
LCD D6	A4
LCD D7	A5

The LCD contrast pin (VO) is connected to the middle pin of a potentiometer. The two outer potentiometer pins are connected to 5V and GND.

⸻

🚦 Distance Detection

The ultrasonic sensor continuously measures the distance between the parking system and an approaching vehicle.

Distance	System Behaviour
More than 30 cm	System ready
21–30 cm	Vehicle approaching
11–20 cm	Slow down warning
6–10 cm	Vehicle should move closer
≤ 5 cm	Gate opens automatically in Auto Mode

The LCD displays the current system state while the LEDs and buzzer provide visual and audible feedback.

⸻

🚧 Automatic Gate System

The parking gate is controlled using a servo motor.

When a vehicle reaches the required distance in Auto Mode, the gate opens automatically.

The gate remains open for approximately 10 seconds.

Before closing, the system checks the ultrasonic sensor again.

If a vehicle is still detected within the safety zone, the gate remains open and displays:

CAR IN GATE – PLEASE MOVE

This prevents the gate from closing on a vehicle.

⸻

🔐 Security System

A tilt switch is used to detect unexpected movement or tampering.

When the security system is triggered:

* The gate closes.
* The red LED turns on.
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

📈 Live Statistics and Why They Are Useful

Node-RED calculates statistics from recent valid ultrasonic distance measurements.

Average Distance

The average provides a more stable representation of vehicle distance than relying on one measurement because individual ultrasonic readings can fluctuate slightly.

Minimum Distance

The minimum shows the closest valid distance detected during the current statistics window. This helps identify how close a vehicle has approached the gate.

Maximum Distance

The maximum shows the largest valid distance recorded during the current statistics window.

Distance Trend

The Distance Trend compares recent measurements and reports whether the measured distance is:

* ↑ INCREASING
* ↓ DECREASING
* → STABLE

This provides information that a single distance value cannot show because it indicates whether the vehicle is approaching, moving away or remaining approximately stationary.

Invalid/no-detection ultrasonic readings such as 999 are filtered before reaching the chart and statistics so that they do not create misleading spikes or distort the calculations.

The RESET STATISTICS button clears the current statistics window and starts a new measurement session.

⸻

🎚 Adjustable Parking Threshold

The dashboard includes an adjustable parking threshold slider.

The user can modify the parking threshold while the system is running without changing the Arduino code.

For example, when the threshold is set to 30 cm:

* Distance ≤ 30 cm → OCCUPIED
* Distance > 30 cm → FREE

⸻

🔄 Two-Way Communication

Arduino sends structured serial messages including:

Distance: 25.40
GATE:OPEN
GATE:CLOSED
CARS:2
SYSTEM:ON
MODE:AUTO
SECURITY:SAFE

Node-RED processes these messages and routes the relevant information to the dashboard.

Communication also works from Node-RED back to Arduino.

The dashboard sends:

OPEN
CLOSE

The OPEN GATE dashboard control physically opens the servo-controlled gate.

The CLOSE GATE control requests the gate to close.

Before closing, Arduino performs a safety check using the ultrasonic sensor. If a vehicle is detected inside the safety zone, the close request is rejected.

⸻

🛡 Safety Features

The project includes:

* Vehicle detection before gate closing
* Gate closing prevention when a vehicle is inside the safety zone
* Tilt-based security alarm
* Security lock mode
* Master ON/OFF control
* Invalid ultrasonic reading filtering
* Manual and automatic operating modes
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
* Green OPEN GATE button
* Red CLOSE GATE button
* Orange RESET STATISTICS button
* Separate Live Monitor and Statistics & Control pages

⸻

🔌 Wiring and Physical Setup

The wiring diagram is stored at:

docs/wiring-diagram.png

An interactive Tinkercad version of the circuit is available here:

https://www.tinkercad.com/things/koToxGrvAsV-cool-snaget/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fall%3Fsort%3Dnewest&sharecode=NJj3Jwv7tVmtEBVsIGpSgM-nShvqynd5fhDwuB1z6Dc

Photos of the completed physical Smart Parking System are stored as:

docs/setup-photo-1.jpg

docs/setup-photo-2.jpg

⸻

🧩 Node-RED Dependencies

The additional Node-RED packages used by this project are documented in:

node-red/installed-nodes.txt

Main packages:

* @flowfuse/node-red-dashboard 1.37.0
* node-red-node-serialport 2.0.3

Node-RED version:

* node-red 5.0.10

The complete exported Node-RED flow is stored in:

node-red/flows.json

⸻

▶️ How to Run the Project

Arduino

1. Connect the Smart Parking hardware to the Arduino UNO.
2. Open arduino/smartparking_final2short.ino in Arduino IDE.
3. Install the required libraries:
    * LiquidCrystal
    * Servo
    * IRremote
4. Select the correct Arduino board and COM port.
5. Upload the sketch.
6. Keep the Arduino connected through USB.
7. Close Arduino Serial Monitor before starting Node-RED so the serial port is available.

Node-RED

1. Start Node-RED.
2. Install the packages listed in node-red/installed-nodes.txt if necessary.
3. Import node-red/flows.json.
4. Select the COM port used by the Arduino.
5. Configure serial communication as:
    * 9600 baud
    * 8 data bits
    * No parity
    * 1 stop bit
6. Deploy the flow.
7. Open the Node-RED Dashboard.
8. Use Smart Parking – Live Monitor for real-time monitoring.
9. Use Statistics & Control for statistics, threshold adjustment and gate control.

The COM port number may differ between computers and should be selected according to the connected Arduino.

⸻

📝 Process & Reflection

Plan vs. What Actually Happened

My original plan was to build an Arduino parking system using distance sensing and a servo-controlled barrier, followed by a simple Node-RED dashboard for monitoring.

During development, the project became more advanced than the original plan. I added an LCD, LEDs, buzzer, IR remote, push button, tilt-based security feature, automatic and manual modes, vehicle counting, safety logic and two-way communication between Node-RED and Arduino.

The dashboard also developed from a basic distance display into two dedicated pages containing a gauge, historical chart, system states, adjustable threshold, gate controls and live statistics.

Biggest Problem and How I Solved It

One of the biggest problems was establishing reliable communication between Arduino and Node-RED while handling several different types of serial messages.

I solved this by using structured messages such as Distance:, GATE:, SYSTEM:, MODE: and SECURITY:. Node-RED Function nodes inspect incoming messages and send each type of information to the correct dashboard component.

Another problem was invalid ultrasonic measurements represented by 999. These values created unrealistic spikes in the chart and could distort the statistics. I added filtering in Node-RED so invalid readings are ignored before reaching the chart and statistical calculations.

Two-way gate control also required additional safety logic. Instead of allowing the dashboard to close the gate immediately, Arduino checks the ultrasonic distance first and rejects the command if a vehicle is still inside the safety zone.

What I Would Do Differently

If I developed the project again, I would design the serial communication format and repository structure earlier instead of reorganising them near the end of development.

I would also test the complete Arduino–Node-RED communication earlier while adding components one at a time. This would make debugging easier because hardware, serial communication and dashboard problems could be isolated more quickly.

For the physical construction, I would plan the final component positions and cable routing before assembling the complete model. This would make the finished system cleaner and reduce unnecessary wiring changes.

Overall, the project taught me that testing individual parts first and then integrating them gradually is more reliable than building the entire system at once.

⸻

🤖 AI Assistance

ChatGPT was used as a learning and debugging assistant during the project, including help with troubleshooting Arduino and Node-RED, serial communication, dashboard development, and project documentation.

All submitted functionality was tested on the physical system during development.

⸻

🧰 Tools and Technologies

* Arduino IDE
* LiquidCrystal
* Servo
* IRremote
* Node-RED
* FlowFuse Dashboard 2
* Node-RED Serial Port nodes
* Tinkercad Circuits
* GitHub

⸻

📁 Repository Structure

smart-parking-system/
├── arduino/
│   └── smartparking_final2short.ino
├── node-red/
│   ├── flows.json
│   └── installed-nodes.txt
├── docs/
│   ├── wiring-diagram.png
│   ├── setup-photo-1.jpg
│   └── setup-photo-2.jpg
└── README.md

⸻

🎥 Demo

The project demonstration shows the physical Smart Parking System and Node-RED Dashboard operating together.

The demonstration includes:

* Live ultrasonic distance readings
* Distance gauge and live chart
* FREE / OCCUPIED parking status
* Adjustable parking threshold
* Average, Minimum and Maximum statistics
* Distance Trend
* Statistics reset
* Automatic gate operation
* Dashboard OPEN GATE control
* Dashboard CLOSE GATE control
* Gate safety check
* System / Mode / Gate / Security status
* Two-way Arduino ↔ Node-RED communication

⸻

🎯 Final Result

The completed Smart Parking System combines physical sensing, automated gate control, safety logic, security monitoring, real-time data processing, live statistics, visualization and two-way communication.

The system monitors approaching vehicles, controls a physical parking gate, prevents unsafe gate closing, reports system states, calculates useful live statistics and provides real-time monitoring and control through a customized Node-RED Dashboard.
