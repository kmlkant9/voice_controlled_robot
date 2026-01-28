# voice_controlled_robot
Arduino UNO R3 project to use voice/text commands to control a robot in basic movements.

While similar projects are available for sale around the globe, they do not explain the basics of the script for new inventors and students exploring the space of micro-controllers.
This project tackles both blockers of curiosity in this space; i.e., public access and code explanation.

# Bluetooth-Controlled 4WD Robot Car

This project uses an Arduino and an Adafruit Motor Shield to control a 4-wheel drive robot. The car can be controlled via Bluetooth using either a keypad (single characters) or voice commands (full words).
🛠 Hardware Components

    Arduino Uno (or compatible board)

    L293D Motor Shield (using the AFMotor library)

    HC-05 or HC-06 Bluetooth Module

    4 DC Motors

🔌 Connection Map

The Bluetooth module (HC-05) connects to the Arduino to receive wireless instructions:

    HC-05 TX → Arduino Pin 0 (RX)

    HC-05 RX → Arduino Pin 1 (TX)

    VCC → 5V

    GND → GND

    Note: Because the code uses Pins 0 and 1 for Bluetooth, you should unplug the Bluetooth module's TX/RX wires while uploading code to the Arduino to avoid conflicts with the USB cable!

💻 Code Breakdown
1. The Libraries (#include)

    AFMotor.h: This is a "rulebook" that tells the Arduino how to talk to the Motor Shield.

    SoftwareSerial.h: This allows the Arduino to communicate with the Bluetooth module using digital pins.

2. The Setup (void setup)

This runs once. It sets the initial speed of the motors (0–255 scale) and starts the "listening" process for both the Computer (Serial) and the Bluetooth module (BTSerial) at a speed of 9600 baud.
3. The Brains (void loop)

The loop constantly asks: "Is there a new message from Bluetooth?" If yes, it sorts the message into two categories:

    Numbers (1-5): Used for simple button presses on a phone app.

    Words (Forward, Backward, etc.): Used for voice commands. It even handles complex phrases like "Move Forward" by moving for a short time and then stopping.

4. Movement Functions

At the bottom of the script, we defined "shortcuts" for movement:

    forward() / backward(): All motors spin the same way.

    turnRight() / turnLeft(): Motors on one side spin forward while the other side spins backward (this is called "tank steering").

    Stop(): This uses RELEASE, which cuts power to the motors so they coast to a stop.

🚦 How to Use

    Install the Library: You must have the Adafruit Motor Shield library installed in your Arduino IDE.

    Upload: Upload the .ino file to your board.

    Connect: Open a Bluetooth Terminal app on your phone and pair with the HC-05 module.

    Command: * Send 1 or "forward" to move.

        Send a number between 10 and 255 to change how fast the robot moves!
