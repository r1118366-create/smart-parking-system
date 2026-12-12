🚗 Smart Parking System

Concept

The Smart Parking System is an Arduino UNO and Node-RED parking assistant designed for drivers and parking operators. An ultrasonic sensor measures the distance of approaching vehicles, while a DHT11 monitors temperature and humidity. A servo operates a model parking barrier, and LEDs, an LCD and a buzzer provide feedback. Obstacle checks help reduce unsafe closing in the prototype. Drivers can use a push button or IR remote, while operators can monitor live readings, review statistics, adjust thresholds and control the gate through a two-way dashboard. The project demonstrates how embedded hardware and real-time data analysis can support parking management.

🎯 Target Tier

Tier 2 – Advanced / Full Project

This project targets Tier 2. The IR receiver and remote are the proposed additional input component; confirm that they were not used in class.

Tier 1 Requirements
- [x] Clear Smart Parking concept
- [x] At least two different measuring sensors: HC-SR04 and DHT11
- [x] Physical outputs and actuators react to sensor data
- [x] Arduino sends sensor and system data over Serial
- [x] Node-RED processes and validates incoming messages
- [x] Invalid ultrasonic readings are filtered
- [x] Real-time dashboard monitoring
- [x] Distance history chart
- [x] Distance gauge
- [x] Live statistics
- [x] Threshold-based parking status and humidity warning
- [x] Structured and commented Arduino code using functions
      
Tier 2 Requirements
- [x] At least three input components: Ultrasonic sensor, DHT11 sensor, IR receiver and push button
- [x] Two-way Arduino ↔ Node-RED communication
- [x] OPEN GATE dashboard control changes the physical servo
- [x] CLOSE GATE dashboard control changes the physical servo
- [x] Safety logic prevents unsafe gate closing
- [x] Adjustable parking threshold from the dashboard
- [x] Moving average of the last 20 valid distance readings
- [x] Warning and danger event counters
- [x] Cumulative time above the humidity threshold
- [x] Minimum and maximum distance with timestamps
- [x] LCD text control and automatic display reset
- [x] Distance Trend: INCREASING / DECREASING / STABLE
- [x] RESET STATISTICS control
- [x] Dashboard divided into two pages with different purposes
- [x] Custom Dashboard styling using ui-template and CSS

🛠 Hardware Components
The project uses:
- Arduino UNO
- HC-SR04 Ultrasonic Sensor
- DHT11 Temperature and Humidity Sensor
- Servo Motor
- 16×2 LCD Display
- IR Receiver and Remote Control
- Push Button
- Active Buzzer
- Red LED
- Yellow LED
- Green LED
- Potentiometer for LCD contrast
- Breadboard
- Resistors
- Jumper Wires
- USB connection to the computer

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


🌡️ DHT11 Temperature & Humidity Monitoring

The DHT11 measures the temperature and relative humidity around the Smart Parking System.

Arduino reads the DHT11 approximately every 2 seconds and sends the measurements to Node-RED using structured Serial messages:

TEMP:22.8

HUM:50.0

Node-RED separates these messages using dedicated processing functions:
- temperature logic processes TEMP: messages.
- humidity logic processes HUM: messages.
The processed values are displayed live on the dashboard as:
- Temperature °C
- Humidity %

💧 Humidity Warning
The project includes a physical humidity warning.

When humidity reaches the adjustable limit (60% by default):
- The red LED turns on.
- The LCD displays a high-humidity warning.
- The warning remains active for a configurable duration (10 seconds by default).
The physical push button can acknowledge and turn off the current humidity warning.
Humidity Alert Cut-Off
Remote key 0 works as a master ON/OFF switch for the humidity alert.

When the alert is disabled:
- Any active humidity warning is cancelled immediately.
- The red LED turns off.
- The humidity warning remains disabled even if humidity is still above the configured limit.
Pressing key 0 again enables the humidity warning system.

🚧 Automatic Gate System

The parking barrier is controlled by a servo motor.

When a vehicle reaches the required distance in Auto Mode, the gate opens automatically.

The gate remains open for the configured opening time (10 seconds by default).

Before closing, Arduino checks the ultrasonic sensor again.

If a vehicle is still detected within the safety zone, the gate remains open and the LCD displays:

CAR IN GATE – PLEASE MOVE

This is a prototype obstacle-detection safeguard, not a certified safety system.


🔘 Physical Push Button

The physical push button has two functions:
- During an active humidity warning, pressing the button acknowledges and turns off the current warning.
- When no humidity warning is active, the push button provides manual access by opening the parking gate.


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


📊 Node-RED Dashboard

Arduino communicates with Node-RED through Serial communication at 9600 baud.

Communication is two-way:
- Arduino → Node-RED: sensor readings and system states.
- Node-RED → Arduino: gate, mode, system, LCD and settings commands.
The dashboard is divided into two pages.
Page 1 – Smart Parking Live Monitor
The Live Monitor displays:
- Temperature °C
- Humidity %
- Mode Status
- System Status
- Gate Status
- Parking Status
- Temperature and humidity gauges
- Distance Over Time Chart
- Temperature and humidity history charts
- Colour-coded distance alert (SAFE, WARNING, DANGER, NO ECHO)
Temperature and humidity are updated from the DHT11 readings sent by Arduino.

The distance chart displays valid ultrasonic measurements in real time. The distance gauge is on the Statistics & Control page.
Page 2 – Statistics & Control
The Statistics & Control page contains:
- Average Distance
- Minimum Distance
- Maximum Distance
- Distance Trend
- Cars Entered Counter
- Distance gauge
- Warning and Danger Events
- Minimum and Maximum Recorded At
- Time Above Humidity Limit
- Seven adjustable settings
- System power, automatic mode, buzzer, gate lock and humidity alert switches
- Run Demo, Show Distance, Show Cars and Reset Humidity Alert buttons
- LCD Line 1, LCD Line 2 and RESET LCD
- OPEN GATE button
- CLOSE GATE button
- RESET STATISTICS button

📈 Live Statistics and Why They Are Useful

Node-RED calculates statistics using valid ultrasonic measurements and humidity readings.
Average Distance
Average Distance is the arithmetic mean of the last 20 valid readings (or fewer at startup) and provides a more stable representation of recent vehicle distance than relying on one individual ultrasonic measurement.
Minimum Distance
Minimum Distance shows the closest valid distance detected since the last statistics reset, with the time it was recorded.
Maximum Distance
Maximum Distance shows the largest valid distance recorded since the last statistics reset, with the time it was recorded.
Distance Trend
Distance Trend compares recent measurements and reports whether the distance is:
- ↑ INCREASING
- ↓ DECREASING
- → STABLE
This helps indicate whether the vehicle is approaching, moving away or remaining approximately stationary.

Invalid/no-detection ultrasonic readings such as 999 are filtered before reaching the chart and statistical calculations.
Threshold events
Warning Events and Danger Events count confirmed entries into the respective distance zones. A candidate state must remain unchanged across received readings for at least 300 ms before it is counted. This reduces rapid threshold oscillation and helps operators identify repeated close approaches; it is not a unique-vehicle counter.
Time above humidity limit
The duration counter accumulates elapsed time between humidity readings when the preceding reading exceeded the configured limit. Gaps longer than five seconds are excluded. The displayed HH:MM:SS value is an estimate based on sampled data, not a continuous measurement. It helps operators assess prolonged exposure to high humidity.
Reset
RESET STATISTICS clears the distance chart, trend state, warning/danger counters and humidity duration. The moving average and extrema restart on the next valid distance reading. The Arduino vehicle counter and environmental charts are not reset by this button.

🎚 Adjustable Parking Threshold

The dashboard includes seven adjustable settings. Values are submitted with Enter and validated before being sent to Arduino. Arduino checks the relative ordering of distance thresholds and reports confirmed settings back to the dashboard.
Setting	Default	Command
Detection distance	30 cm	SET_DETECT
Warning distance	20 cm	SET_WARNING
Danger distance	10 cm	SET_DANGER
Gate opening distance	5 cm	SET_OPEN
Humidity limit	60%	SET_HUMIDITY
Gate open time	10 s	SET_OPEN_TIME
Humidity alert time	10 s	SET_ALERT_TIME


Distance settings must maintain 2 <= open < danger < warning < detect <= 400. Humidity accepts 0–100%; gate time accepts 5–60 seconds and alert time 1–60 seconds, both whole numbers.

For example, when the threshold is set to 30 cm:
- Distance ≤ 30 cm → OCCUPIED
- Distance > 30 cm → FREE
The user can change this threshold from the dashboard while the system is running without modifying the Arduino code.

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
Protocol and validation
Messages are ASCII text terminated by a newline (\n), using 9600 baud, 8 data bits, no parity and one stop bit. Telemetry and settings use a name/value format separated by a colon; simple commands use a single keyword.
Direction	Example	Purpose
Arduino → Node-RED	Distance: 25.40	Distance in cm
Arduino → Node-RED	TEMP:22.8, HUM:50.0	Environmental readings
Arduino → Node-RED	WARNING_LIMIT:20.0	Confirmed setting
Node-RED → Arduino	SET_WARNING:20	Change warning threshold
Node-RED → Arduino	STATUS	Request current settings and states
Node-RED → Arduino	OPEN, CLOSE	Gate control
Node-RED → Arduino	AUTO, MANUAL, SYSTEM_ON, SYSTEM_OFF	Operating mode and power
Node-RED → Arduino	SOUND_ON, SOUND_OFF, LOCK, UNLOCK	Sound and gate lock
Node-RED → Arduino	HUM_ON, HUM_OFF, HUM_RESET	Humidity warning controls
Node-RED → Arduino	DEMO, SHOW_CARS, SHOW_DISTANCE	Demonstration and LCD display
Node-RED → Arduino	LCD1:Welcome, LCD2:Smart Parking, LCD_AUTO	LCD control


The distance parser uses:
/^Distance:\s*(\d+(?:\.\d+)?)$/
The anchors require a complete matching message; the capture group extracts a numeric value with an optional decimal part. Number() converts it to a number, and the range check accepts only 2–400 cm. Temperature and humidity have dedicated format and range checks (0–50 °C and 0–100%).

Arduino calculates distance from echo duration in microseconds using distance = duration * 0.0343 / 2; the division by two accounts for the outward and return journey of sound. DHT11 values are already in °C and percent. Time settings in seconds are converted to milliseconds on Arduino.
No Echo handling
A separate No Echo Handler recognises Distance: 999 (including decimal zeros). It updates the alert to NO ECHO without sending 999 into the gauge, chart or statistics. The gauge retains its last valid reading. The prototype currently treats no echo as FREE in its parking logic; absence of an echo is not proof of a clear path.
LCD control
Each line accepts up to 16 printable ASCII characters. The LCD Commands function validates the topic and text before sending the command. RESET LCD sends LCD_AUTO and clears both dashboard input fields, restoring the automatic display.


↔️ Two-Way Gate Control

Node-RED sends the commands:

OPEN

CLOSE

to Arduino through the Serial output node.

The OPEN GATE dashboard button physically opens the servo-controlled gate.

The CLOSE GATE dashboard button requests the gate to close.

Before closing, Arduino performs an ultrasonic safety check. If a vehicle is detected within the safety zone, the CLOSE request is rejected.
🛡 Safety Features
The project includes:
- Vehicle detection before gate closing
- Prevention of unsafe gate closing
- Humidity warning
- Manual humidity alert cut-off
- Gate Lock Mode
- Master System ON/OFF
- Invalid ultrasonic reading filtering
- Manual and automatic gate modes
- Safe IR remote gate closing
- Safe Node-RED dashboard gate closing

🎨 Custom Dashboard Design

The Node-RED Dashboard uses FlowFuse Dashboard 2 with ui-template and custom CSS.

The interface includes:
- Custom HTML distance-alert widget with dynamic background colour
- Orange warning, red danger and blue humidity-duration statistics cards
- Custom dashboard header
- Styled information cards
- Rounded interface elements
- Improved spacing
- Temperature and Humidity displays
- Green OPEN GATE button
- Red CLOSE GATE button
- Orange RESET STATISTICS button
- Separate Live Monitor and Statistics & Control pages

🔌 Wiring and Physical Setup

The final wiring diagram is stored at:

docs/wiring-diagram.jpeg

The final circuit uses:
- D11 → DHT11 DATA / S
- 5V → DHT11 VCC
- GND → DHT11 GND
The wiring diagram also documents the final Arduino pin configuration, LCD connections, LEDs, ultrasonic sensor, servo motor, IR receiver, buzzer, push button and LCD contrast potentiometer.

Photos of the completed physical Smart Parking System are stored as:
- docs/picture 1.jpeg
- docs/picture2.jpeg
- docs/picture 3.jpeg
The physical setup photos show the completed parking model, Arduino and breadboard wiring, LCD display, ultrasonic vehicle detection and the system operating in real time.

🧩 Node-RED Dependencies

The additional Node-RED packages used by the project are documented in:

node-red/installed-nodes.txt

Main packages:
- @flowfuse/node-red-dashboard 1.37.0
- node-red-node-serialport 2.0.3
Node-RED version:
- node-red 5.0.10
The final exported Node-RED flow is stored in:

node-red/flows.json

▶️ How to Run the Project

Arduino
1. Connect the Smart Parking hardware to the Arduino UNO.
2. Open arduino/SmartParking_Memory/SmartParking_Memory.ino in Arduino IDE.
3. Install the required libraries:
   - LiquidCrystal
   - Servo
   - IRremote
   - DHT sensor library by Adafruit
   - Adafruit Unified Sensor
4. Select the correct Arduino board and COM port.
5. Upload the sketch.
6. Keep Arduino connected through USB.
7. Close Arduino Serial Monitor before starting Node-RED so the Serial port is available.
Node-RED
1. Start Node-RED.
2. Install the packages listed in node-red/installed-nodes.txt if required.
3. Import node-red/flows.json.
4. Select the Serial port used by Arduino (COM3 on my computer). Use the same port for Serial In and Serial Out.
5. Configure Serial communication as:
   - 9600 baud
   - 8 data bits
   - No parity
   - 1 stop bit
6. Deploy the flow.
7. Open the Node-RED Dashboard.
8. Use Smart Parking – Live Monitor for real-time sensor monitoring.
9. Use Statistics & Control for statistics, threshold adjustment and gate control.
The COM port may be different on another computer and should be changed to match the connected Arduino.

📝 Process & Reflection

Plan vs. What Actually Happened
My original plan was to build a distance-based parking assistant with a servo barrier and a simple dashboard. During development, I added an LCD, LEDs, buzzer, remote control, push button, environmental monitoring and two-way communication. The dashboard evolved into two pages with adjustable settings and advanced statistics.
Biggest Problem and How I Solved It
The biggest challenge was reliable Serial communication and data processing. I used structured messages, regular expressions and range checks to separate valid readings from other messages. The ultrasonic no-echo value (999) originally distorted the chart and statistics, so I filtered it from numeric calculations and created a separate handler for the status display. I also replaced an overly sensitive tilt switch with a DHT11. Finally, moving fixed strings into Flash reduced SRAM usage from 83% to 70%, and I tested the optimized sketch on the prototype.
What I Would Do Differently
I would define the communication protocol and repository structure earlier, test each component independently before integration, and plan component placement and cable routing before assembling the model. This project taught me the importance of incremental testing and clear communication between hardware and software.
Sources and Tools Used
I used Arduino IDE, Arduino libraries (LiquidCrystal, Servo, IRremote and Adafruit DHT), Node-RED, FlowFuse Dashboard 2, Tinkercad Circuits and GitHub. ChatGPT assisted with code development, debugging, dashboard design and documentation. I tested the resulting functionality on the physical prototype.
Arduino Memory Optimization
The final sketch uses millis() for the main timing tasks and separates sensor reading, gate control, command handling and rendering into functions. The ultrasonic pulseIn() call can still block for up to 30 ms.

Fixed strings are stored in Flash using F() and PSTR(). AVR functions such as strcmp_P() and snprintf_P() allow comparisons and formatting without keeping all fixed strings in SRAM.
Arduino IDE compilation result	Before	After
Flash used	26,954 bytes (83%)	27,002 bytes (83%)
SRAM used	1,718 bytes (83%)	1,434 bytes (70%)
SRAM available for local variables	330 bytes	614 bytes


The optimized sketch saves 284 bytes of SRAM. It compiled successfully and was uploaded and tested on the prototype.

Known limitations: no echo is not a reliable indication of an empty path; gauge colour bands are fixed and do not follow adjustable thresholds; the vehicle counter is based on gate-cycle detection rather than independent confirmation of vehicle passage. The prototype is intended for educational demonstration.

🤖 AI Assistance

ChatGPT was used as a learning and debugging assistant during the project, including help with troubleshooting Arduino and Node-RED, Serial communication, dashboard development, and project documentation.

The physical system was tested during development, including dashboard controls, statistics, no-echo handling and the optimized Arduino sketch. These tests do not establish production-level reliability.

🧰 Tools and Technologies

- Arduino IDE
- LiquidCrystal
- Servo
- IRremote
- Adafruit DHT Sensor Library
- Adafruit Unified Sensor
- Node-RED
- FlowFuse Dashboard 2
- Node-RED Serial Port nodes
- Tinkercad Circuits
- GitHub

📁 Repository Structure

smart-parking-system/
├── arduino/
│       └── SmartParking_Memory.ino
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
│
└── demo video smart parking.mp4


🎥 Demo
[Download the Demo Video](https://raw.githubusercontent.com/r1118366-create/smart-parking-system/main/demo%20video%20smart%20parking.mp4)

The project demonstration includes:
- Live ultrasonic distance readings
- Live Temperature
- Live Humidity
- Humidity warning and remote cut-off
- Distance gauge
- Distance history chart
- FREE / OCCUPIED parking status
- Adjustable parking threshold
- Average, Minimum and Maximum distance
- Distance Trend
- Statistics reset
- Warning and danger event counters
- Minimum and maximum timestamps
- Time above humidity limit
- LCD text control and reset
- No Echo handling
- Automatic gate operation
- Manual gate operation
- Dashboard OPEN GATE control
- Dashboard CLOSE GATE control
- Gate safety check
- System / Mode / Gate status
- Two-way Arduino ↔ Node-RED communication
  
🎯 Final Result

The Smart Parking System combines vehicle distance sensing, temperature and humidity monitoring, automated gate control, safety logic, real-time data processing, statistics, visualization and two-way communication.

The system monitors approaching vehicles, measures environmental conditions, controls a physical parking barrier, checks for detected obstacles during gate operation and provides real-time monitoring and control through a customized Node-RED Dashboard.
