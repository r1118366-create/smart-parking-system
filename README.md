🚗 Smart Parking System

Concept

The Smart Parking System is an Arduino and Node-RED based parking assistant designed to make vehicle entry safer and easier. An ultrasonic sensor measures the distance of an approaching vehicle, while a DHT11 sensor monitors temperature and humidity around the parking area.

The system automatically controls a servo-operated parking barrier and uses LEDs, an LCD and a buzzer to provide physical feedback. Safety logic prevents the gate from closing while a vehicle is detected.

An IR remote and physical push button provide local controls, while a Node-RED dashboard provides real-time monitoring, statistics, adjustable settings and two-way gate control.

⸻

🎯 Target Tier

Tier 2 – Advanced / Full Project

This project targets Tier 2.

Tier 1 Requirements

* [x]	Clear Smart Parking concept
* [x]	At least two different measuring sensors: HC-SR04 and DHT11
* [x]	Physical outputs and actuators react to sensor data
* [x]	Arduino sends sensor and system data over Serial
* [x]	Node-RED processes and validates incoming messages
* [x]	Invalid ultrasonic readings are filtered
* [x]	Real-time dashboard monitoring
* [x]	Distance history chart
* [x]	Distance gauge
* [x]	Live statistics
* [x]	Threshold-based parking status and humidity warning
* [x]	Structured and commented Arduino code using functions

Tier 2 Requirements

* [x]	At least three input components: Ultrasonic sensor, DHT11 sensor, IR receiver and push button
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
* DHT11 Temperature and Humidity Sensor
* Servo Motor
* 16×2 LCD Display
* IR Receiver and Remote Control
* Push Button
* Active Buzzer
* Red LED
* Yellow LED
* Green LED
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
HC-SR04 TRIG	D9
HC-SR04 ECHO	D10
DHT11 Signal	D11
LCD RS	A0
LCD Enable	A1
LCD D4	A2
LCD D5	A3
LCD D6	A4
LCD D7	A5

The DHT11 module is powered using 5V and GND.

The LCD contrast pin (VO) is connected to the middle pin of a potentiometer. The two outer potentiometer pins are connected to 5V and GND.

⸻

📏 Ultrasonic Distance Detection

The HC-SR04 continuously measures the distance between the parking system and an approaching vehicle.

Distance	System Behaviour
More than 30 cm	System ready
21–30 cm	Vehicle approaching
11–20 cm	Slow down warning
6–10 cm	Vehicle should move closer
≤ 5 cm	Gate opens automatically in Auto Mode

The LCD displays the current system state while the LEDs and buzzer provide visual and audible feedback.

Invalid/no-detection ultrasonic readings such as 999 are filtered before being used by the Node-RED chart and statistical calculations.

⸻

🌡️ DHT11 Temperature & Humidity Monitoring

The DHT11 measures the temperature and relative humidity around the Smart Parking System.

Arduino reads the DHT11 approximately every 2 seconds and sends the measurements to Node-RED using structured Serial messages:

TEMP:22.8

HUM:50.0

Node-RED separates these messages using dedicated processing functions:

* temperature logic processes TEMP: messages.
* humidity logic processes HUM: messages.

The processed values are displayed live on the dashboard as:

* Temperature °C
* Humidity %

⸻

💧 Humidity Warning

The project includes a physical humidity warning.

When humidity reaches 60% or higher:

* The red LED turns on.
* The LCD displays a high-humidity warning.
* The warning remains active for a maximum of 10 seconds.

The physical push button can acknowledge and turn off the current humidity warning.

Humidity Alert Cut-Off

Remote key 0 works as a master ON/OFF switch for the humidity alert.

When the alert is disabled:

* Any active humidity warning is cancelled immediately.
* The red LED turns off.
* The humidity warning remains disabled even if humidity is still above 60%.

Pressing key 0 again enables the humidity warning system.

⸻

🚧 Automatic Gate System

The parking barrier is controlled by a servo motor.

When a vehicle reaches the required distance in Auto Mode, the gate opens automatically.

The gate remains open for approximately 10 seconds.

Before closing, Arduino checks the ultrasonic sensor again.

If a vehicle is still detected within the safety zone, the gate remains open and the LCD displays:

CAR IN GATE – PLEASE MOVE

This prevents the gate from closing while a vehicle is in the gate area.

⸻

🔘 Physical Push Button

The physical push button has two functions:

* During an active humidity warning, pressing the button acknowledges and turns off the current warning.
* When no humidity warning is active, the push button provides manual access by opening the parking gate.

⸻

🎮 IR Remote Functions

Key	Function
0	Humidity Alert ON / OFF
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

Arduino communicates with Node-RED through Serial communication at 9600 baud.

Communication is two-way:

* Arduino → Node-RED: sensor readings and system states.
* Node-RED → Arduino: physical gate control commands.

The dashboard is divided into two pages.

Page 1 – Smart Parking Live Monitor

The Live Monitor displays:

* Temperature °C
* Humidity %
* Mode Status
* System Status
* Gate Status
* Parking Status
* Live Distance Gauge
* Distance Over Time Chart

Temperature and humidity are updated from the DHT11 readings sent by Arduino.

The distance gauge and chart display valid ultrasonic measurements in real time.

Page 2 – Statistics & Control

The Statistics & Control page contains:

* Average Distance
* Minimum Distance
* Maximum Distance
* Distance Trend
* Cars Entered Counter
* Adjustable Parking Threshold
* OPEN GATE button
* CLOSE GATE button
* RESET STATISTICS button

⸻

📈 Live Statistics and Why They Are Useful

Node-RED calculates statistics using recent valid ultrasonic measurements.

Average Distance

Average Distance provides a more stable representation of recent vehicle distance than relying on one individual ultrasonic measurement.

Minimum Distance

Minimum Distance shows the closest valid distance detected during the current statistics window.

Maximum Distance

Maximum Distance shows the largest valid distance recorded during the current statistics window.

Distance Trend

Distance Trend compares recent measurements and reports whether the distance is:

* ↑ INCREASING
* ↓ DECREASING
* → STABLE

This helps indicate whether the vehicle is approaching, moving away or remaining approximately stationary.

Invalid/no-detection ultrasonic readings such as 999 are filtered before reaching the chart and statistical calculations.

The RESET STATISTICS control clears the current statistics window and starts a new measurement session.

⸻

🎚 Adjustable Parking Threshold

The dashboard includes an adjustable parking threshold.

For example, when the threshold is set to 30 cm:

* Distance ≤ 30 cm → OCCUPIED
* Distance > 30 cm → FREE

The user can change this threshold from the dashboard while the system is running without modifying the Arduino code.

⸻

🔄 Serial Communication

Arduino sends structured messages including:

Distance: 25.40

TEMP:22.8

HUM:50.0

GATE:OPEN

GATE:CLOSED

CARS:2

SYSTEM:ON

MODE:AUTO

Node-RED Function nodes inspect the incoming messages and only pass relevant values to the appropriate dashboard components.

⸻

↔️ Two-Way Gate Control

Node-RED sends the commands:

OPEN

CLOSE

to Arduino through the Serial output node.

The OPEN GATE dashboard button physically opens the servo-controlled gate.

The CLOSE GATE dashboard button requests the gate to close.

Before closing, Arduino performs an ultrasonic safety check. If a vehicle is detected within the safety zone, the CLOSE request is rejected.

⸻

🛡 Safety Features

The project includes:

* Vehicle detection before gate closing
* Prevention of unsafe gate closing
* Humidity warning
* Manual humidity alert cut-off
* Gate Lock Mode
* Master System ON/OFF
* Invalid ultrasonic reading filtering
* Manual and automatic gate modes
* Safe IR remote gate closing
* Safe Node-RED dashboard gate closing

⸻

🎨 Custom Dashboard Design

The Node-RED Dashboard uses FlowFuse Dashboard 2 with ui-template and custom CSS.

The interface includes:

* Custom dashboard header
* Styled information cards
* Rounded interface elements
* Improved spacing
* Temperature and Humidity displays
* Green OPEN GATE button
* Red CLOSE GATE button
* Orange RESET STATISTICS button
* Separate Live Monitor and Statistics & Control pages

⸻

🔌 Wiring and Physical Setup

The final wiring diagram is stored at:

docs/wiring-diagram.jpeg

The final circuit uses:

* D11 → DHT11 DATA / S
* 5V → DHT11 VCC
* GND → DHT11 GND

The wiring diagram also documents the final Arduino pin configuration, LCD connections, LEDs, ultrasonic sensor, servo motor, IR receiver, buzzer, push button and LCD contrast potentiometer.

Photos of the completed physical Smart Parking System are stored as:

* docs/picture 1.jpeg
* docs/picture2.jpeg
* docs/picture 3.jpeg

The physical setup photos show the completed parking model, Arduino and breadboard wiring, LCD display, ultrasonic vehicle detection and the system operating in real time.

⸻

🧩 Node-RED Dependencies

The additional Node-RED packages used by the project are documented in:

node-red/installed-nodes.txt

Main packages:

* @flowfuse/node-red-dashboard 1.37.0
* node-red-node-serialport 2.0.3

Node-RED version:

* node-red 5.0.10

The final exported Node-RED flow is stored in:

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
    * DHT sensor library by Adafruit
    * Adafruit Unified Sensor
4. Select the correct Arduino board and COM port.
5. Upload the sketch.
6. Keep Arduino connected through USB.
7. Close Arduino Serial Monitor before starting Node-RED so the Serial port is available.

Node-RED

1. Start Node-RED.
2. Install the packages listed in node-red/installed-nodes.txt if required.
3. Import node-red/flows.json.
4. Select the Serial port used by Arduino.
5. Configure Serial communication as:
    * 9600 baud
    * 8 data bits
    * No parity
    * 1 stop bit
6. Deploy the flow.
7. Open the Node-RED Dashboard.
8. Use Smart Parking – Live Monitor for real-time sensor monitoring.
9. Use Statistics & Control for statistics, threshold adjustment and gate control.

The COM port may be different on another computer and should be changed to match the connected Arduino.

⸻

📝 Process & Reflection

Plan vs. What Actually Happened

My original plan was to build an Arduino parking system using distance sensing and a servo-controlled barrier, followed by a simple Node-RED dashboard.

During development, the project became more advanced. I added an LCD, LEDs, buzzer, IR remote, push button, environmental monitoring, automatic and manual modes, vehicle counting, safety logic and two-way communication between Arduino and Node-RED.

The Node-RED dashboard also developed from a basic distance display into two dedicated pages containing live sensor information, a gauge, historical chart, system states, adjustable threshold, gate controls and live statistics.

Biggest Problems and How I Solved Them

One challenge was reliable communication between Arduino and Node-RED while handling several different types of Serial messages.

I solved this by using structured messages such as Distance:, TEMP:, HUM:, GATE:, SYSTEM: and MODE:. Node-RED Function nodes inspect the messages and send each type of information to the appropriate dashboard component.

Another problem was invalid ultrasonic readings represented by 999. These values created unrealistic spikes in the chart and could distort the statistics. Filtering was added so invalid readings are ignored.

The original design also used a tilt switch for security monitoring. During physical testing, the tilt switch was too sensitive to small movements and could interfere with normal operation. I replaced it with a DHT11 temperature and humidity sensor. The DHT11 provided more stable measurements and allowed the project to include environmental monitoring and a humidity-based warning.

Two-way gate control also required additional safety logic. Arduino checks the ultrasonic distance before accepting a request to close the physical gate.

What I Would Do Differently

If I developed the project again, I would design the Serial communication format and repository structure earlier.

I would also test each sensor independently before integrating it into the complete system. This became especially useful when replacing the original tilt switch with the DHT11.

For the physical construction, I would plan the final component positions and cable routing earlier to reduce wiring changes near the end of development.

Overall, the project taught me that testing individual components first and integrating them gradually makes complex hardware and software systems easier to debug.

⸻

🤖 AI Assistance

ChatGPT was used as a learning and debugging assistant during the project, including help with troubleshooting Arduino and Node-RED, Serial communication, dashboard development, and project documentation.

All submitted functionality was tested on the physical system during development.

⸻

🧰 Tools and Technologies

* Arduino IDE
* LiquidCrystal
* Servo
* IRremote
* Adafruit DHT Sensor Library
* Adafruit Unified Sensor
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
│   ├── README.md
│   ├── wiring-diagram.jpeg
│   ├── picture 1.jpeg
│   ├── picture2.jpeg
│   └── picture 3.jpeg
└── README.md

⸻

🎥 Demo

The project demonstration includes:

* Live ultrasonic distance readings
* Live Temperature
* Live Humidity
* Humidity warning and remote cut-off
* Distance gauge
* Distance history chart
* FREE / OCCUPIED parking status
* Adjustable parking threshold
* Average, Minimum and Maximum distance
* Distance Trend
* Statistics reset
* Automatic gate operation
* Manual gate operation
* Dashboard OPEN GATE control
* Dashboard CLOSE GATE control
* Gate safety check
* System / Mode / Gate status
* Two-way Arduino ↔ Node-RED communication

⸻

🎯 Final Result

The Smart Parking System combines vehicle distance sensing, temperature and humidity monitoring, automated gate control, safety logic, real-time data processing, statistics, visualization and two-way communication.

The system monitors approaching vehicles, measures environmental conditions, controls a physical parking barrier, prevents unsafe gate closing and provides real-time monitoring and control through a customized Node-RED Dashboard.
