⸻

🎯 Target Tier

Tier 2 – Advanced / Full Project

This project targets Tier 2.

Tier 1 Requirements

* [x]	Clear Smart Parking concept
* [x]	At least two different sensors/inputs
* [x]	Ultrasonic distance sensor
* [x]	Tilt security sensor
* [x]	Physical outputs/actuators react to sensor data
* [x]	Real-time Arduino serial communication
* [x]	Sensor data validation and processing in Node-RED
* [x]	Invalid ultrasonic readings are filtered
* [x]	Live sensor/status monitoring
* [x]	Live chart showing distance over time
* [x]	Distance gauge
* [x]	Live Average, Minimum and Maximum statistics
* [x]	Threshold-based FREE/OCCUPIED parking status
* [x]	Structured and commented Arduino code

Tier 2 Requirements

* [x]	At least three input components: ultrasonic sensor, tilt switch, IR receiver and push button
* [x]	Two-way communication between Node-RED and Arduino
* [x]	OPEN GATE dashboard control changes the physical servo
* [x]	CLOSE GATE dashboard control changes the physical servo
* [x]	Safety check prevents unsafe gate closing
* [x]	Adjustable parking threshold from the dashboard
* [x]	Rolling statistics based on recent valid readings
* [x]	Distance Trend: INCREASING / DECREASING / STABLE
* [x]	RESET STATISTICS control
* [x]	Two dashboard pages
* [x]	Custom Dashboard 2 styling using ui-template and CSS

⸻

📊 Live Statistics and Why They Are Useful

The dashboard uses recent valid ultrasonic readings to calculate live statistics.

Average Distance provides a more stable representation of recent vehicle distance than relying on one ultrasonic reading, which may fluctuate slightly.

Minimum Distance shows the closest valid distance detected during the current statistics window.

Maximum Distance shows the largest valid distance measured during the current statistics window.

Distance Trend compares consecutive readings and indicates whether the vehicle is moving closer, moving farther away, or remaining approximately stable.

Readings representing no valid ultrasonic detection (999) are filtered before they reach the chart and statistics. This prevents invalid measurements from distorting the visualisation and calculations.

The RESET STATISTICS control clears the current statistics window so a new measurement session can begin.

⸻

🔌 Wiring Diagram and Physical Setup

The project wiring diagram is included in:

docs/wiring-diagram.png

An interactive Tinkercad version of the circuit is available here:

https://www.tinkercad.com/things/koToxGrvAsV-cool-snaget/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fall%3Fsort%3Dnewest&sharecode=NJj3Jwv7tVmtEBVsIGpSgM-nShvqynd5fhDwuB1z6Dc

Photos of the completed physical Smart Parking System are included in:

docs/setup-photo-1.jpg

docs/setup-photo-2.jpg

These photos show the final physical construction, Arduino, sensors, parking gate and other hardware components.

⸻

🧩 Node-RED Dependencies

The additional Node-RED packages used by this project are documented in:

node-red/installed-nodes.txt

Main packages:

* @flowfuse/node-red-dashboard 1.37.0
* node-red-node-serialport 2.0.3

Node-RED version:

* node-red 5.0.10

Serial communication is configured at 9600 baud, 8 data bits, no parity and 1 stop bit.

The complete exported Node-RED flow is stored in:

node-red/flows.json

⸻

🔄 Data Processing and Serial Protocol

Arduino sends structured serial messages including:

Distance: 25.40
GATE:OPEN
GATE:CLOSED
CARS:2
SYSTEM:ON
MODE:AUTO
SECURITY:SAFE

Node-RED Function nodes inspect incoming messages and only pass the expected data to the appropriate dashboard components.

For distance readings, the numeric part is extracted and converted to a number. Invalid/no-detection readings such as 999 are filtered before being used by the live chart and statistical calculations.

Communication also works in the opposite direction.

Node-RED sends:

OPEN
CLOSE

to Arduino through the serial output node.

The Arduino validates these commands before changing the physical gate. In particular, a CLOSE request performs a distance safety check before moving the servo.

⸻

🗂 Repository Structure

smart-parking-system/
│
├── arduino/
│   └── smartparking_final2short.ino
│
├── node-red/
│   ├── flows.json
│   └── installed-nodes.txt
│
├── docs/
│   ├── wiring-diagram.png
│   ├── setup-photo-1.jpg
│   └── setup-photo-2.jpg
│
└── README.md

smartparking_final2short.ino is the final Arduino program.

flows.json contains the complete Node-RED flow and dashboard configuration.

installed-nodes.txt documents the additional Node-RED packages used.

The docs folder contains the wiring diagram and photographs of the finished physical system.

⸻

▶️ How to Run the Project

1. Connect the Smart Parking hardware to the Arduino.
2. Open arduino/smartparking_final2short.ino in Arduino IDE.
3. Install the required Arduino libraries:
    * LiquidCrystal
    * Servo
    * IRremote
4. Upload the sketch to the Arduino.
5. Keep the Arduino connected through USB.
6. Close Arduino Serial Monitor before starting Node-RED so the serial port is available.
7. Start Node-RED.
8. Install the Node-RED packages listed in node-red/installed-nodes.txt if required.
9. Import node-red/flows.json.
10. Configure the Arduino serial port at 9600 baud, 8N1.
11. Deploy the flow.
12. Open the Node-RED Dashboard.
13. Use Smart Parking – Live Monitor for real-time monitoring.
14. Use Statistics & Control for statistics, threshold adjustment and gate control.

The COM port number may differ between computers and should be selected according to the connected Arduino.

⸻

📝 Process & Reflection

The project was developed iteratively, beginning with individual Arduino components before integrating them into the complete Smart Parking System.

The first stage involved testing the ultrasonic sensor, LEDs, LCD, active buzzer, servo motor, IR remote, push button and tilt switch. The components were then combined to create automatic and manual parking-gate operation, visual and audible feedback, vehicle detection and a security system.

A major development challenge was establishing reliable serial communication between Arduino and Node-RED. The serial connection was tested independently before the dashboard was expanded. Structured serial messages were then used so Node-RED could distinguish distance measurements, gate state, system state, operating mode, security state and the vehicle counter.

Another challenge was the ultrasonic sensor’s invalid/no-detection value of 999. Initially this produced large spikes in the live chart and would have distorted the statistics. A filtering stage was added so these readings are ignored by the chart and statistical calculations.

The dashboard was developed progressively. It began with live distance monitoring and was expanded with a gauge, historical chart, parking and gate states, system information, Average/Minimum/Maximum calculations, rolling statistics, distance trend and an adjustable parking threshold.

Two-way communication was then implemented. OPEN GATE and CLOSE GATE controls send commands from Node-RED to Arduino and physically control the servo. Safety remained part of the Arduino logic: a dashboard CLOSE request is rejected if a vehicle is detected within the safety zone.

The final dashboard was divided into Live Monitor and Statistics & Control pages and customized using Dashboard 2 ui-template and CSS. This improved usability and made the interface closer to a finished product.

Through this project I learned how embedded hardware, real-time sensing, serial communication, data validation, live statistics and dashboard design can be integrated into one interactive system. I also learned the importance of testing each layer separately before combining the full system.

⸻

🤖 Sources, Tools and AI Assistance

Tools and technologies used during development:

* Arduino IDE
* Arduino LiquidCrystal library
* Arduino Servo library
* Arduino IRremote library
* Node-RED
* FlowFuse Dashboard 2
* Node-RED Serial Port nodes
* Tinkercad Circuits
* GitHub

AI assistance: ChatGPT was used as a learning and debugging assistant during the project. It helped explain Arduino and Node-RED behaviour, troubleshoot serial communication, organise and review code, develop and debug dashboard logic, review assignment requirements, and improve project documentation.

The physical hardware behaviour, Arduino integration, Node-RED communication, dashboard controls, safety behaviour and statistics were tested during development.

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
