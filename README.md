[python_code (1).py](https://github.com/user-attachments/files/36068415/python_code.1.py)StudyAI

A study-focus assistant. A Raspberry Pi watches the desk with a camera, detects a person and a phone with Ultralytics YOLO11n or YOLO26n, and tells an Arduino to show the result with LEDs and a buzzer.

State	Meaning	Arduino output
FOCUSED	Person visible, no phone	Green LED
DISTRACTED	Phone visible	Red LED and beep
AWAY	No person visible	Yellow LED

A visible phone is only a proxy for distraction. StudyAI does not measure attention.

Downloads: StudyAI documents (ZIP, Google Drive)



Contents: 

1. Architecture
2. Hardware & Wiring with Breadboard, Arduino Kit, and Power Cables
3. Repository Layout
4. Raspberry Pi Setup
5. Main Python Code + Raspberry Compatible Coding File
6. Arduino Sketch Program Document 
7. AI Models: Yolo11nano, & Yolo26nano
8. StudyAI desktop + sessions model
9. StudyAI GUI Python Design
10. Imported Yolo Ultralytics Platform in Package File
11. StudyAI Running Log
12. OpenCV WebCamera device feature
13. Final Project Google Drive Zip File
14. Troubleshooting
15. Privacy and License 



1. Architecture 
How everything operates: 
flowchart LR
    C[USB webcam] --> Y[YOLO11n] --> O{Phone box overlaps<br/>person box?}
    O --> T[Distraction timer] -- "serial: alarm,seconds" --> A[Arduino] --> B[Buzzer]
    T --> W[OpenCV window and session summary]


2a. Hardware & Wiring 
Raspberry Pi with 64-bit Raspberry Pi OS, or a Windows PC
USB webcam
Arduino board connected by USB
Buzzer: signal to D8, ground to GND


2b. Files
File	Purpose
studyai_pi.py	Raspberry Pi version
studyai_pc.py	Windows version
A.S.S_arduino/A.S.S_arduino.ino	Buzzer sketch

3. Repository Layout
   StudyAI/
├── README.md
├── requirements.txt
├── export_models.py
├── studyai.py
├── make_zip.py
├── arduino/
│   └── studyai_indicator/
│       └── studyai_indicator.ino
├── docs/              # architecture notes, GUI mockups
└── logs/              # created at run time


4. Setup
   a. Open the sketch in the Arduino IDE, select the board and port, and upload. Close the Serial Monitor afterward.
   b. On the Raspberry Pi:

  py -m venv .venv
  .venv\Scripts\activate
  pip install ultralytics pyserial
  python studyai_pc.py

  c. Enter the number of minutes to study. With the video window selected, press A to silence the alarm or Q to quit.
  
  d. Settings
Setting	Raspberry Pi	Windows
ARDUINO_PORT	/dev/ttyACM0	COM8
DISTRACTION_DELAY_SECONDS	5	2
ALARM_DELAY_SECONDS	25	3
First alarm after continuous overlap	about 30 s	about 5 s

Change ARDUINO_PORT if your board uses a different port.



5. Python + Raspberry Application Instructions:

The data that is stored with this Python/Raspberry coding file basically has imported packages which conveys a timer, OS (Operating System), Serial Communication Protocol,
and an OpenCv Web Camera, and an ultralytics installation derived from the Yolo (You Only Look Once) AI Model. To list each step in chronological order after the 
import package lines The setting feature is declared that displays the YOLO AI Nano 11 Model, and also providing data types for the the Camera's Index, Frame Width/
Height, and the Inference Size for it. The Python/Raspberry Code also stores a COM8 Arduino Serial Port, with a Baud Rate of 9600, as well as delay instance variables for 
a Distraction and the alarm within the study system. Some target class objects that we applied to train our model on was using a person (or one of the students in the group), 
a cell phone, reading book, laptop device, and a tablet. Some other programming classes, and objects were initialized as well, particularly with the format timer in the durations
of seconds, minutes, and hours that was consistent of. What additionally was Initialized was the Hardware, and Timer conventions which declared some exception handling
(Try block), print statements, and also selections like if & else coding keywords. The selection statements were ideally used with the detection for indicating each 
programming objects, and the frequncy of when both distractions occur, and the alarm feature is sounded. We also encoded the Arduino + Alarm code syntax with the serial
communication then the Webcam display representing some more print and selection statements, including a looping technique. Eventually when towards when the algorthims 
reached the finally code keyword, it finished off with exception handlers, leading to the final distraction/elapsed time which ended with printing the output for the
Python/Raspberry Code Project, and the StudyAI model stopping. 


Here is the document file link to the Python Code for the StudyAI model: https://github.com/user-attachments/files/36068415/python_code.1.py

6a. Arduino Sketch Code Instructions:

The data being stored within the Arduino Sketch Code is that it initiates with a contant buzzer integer data type of 8 along with other instance variables such as
for the alarm and the time of distraction within the StudyAI model. We also declared some methdos for the buzzer that begins the process with the system. The string
data type conveys the message for reading the file with a calling method, as well with if + else selection statements. At the end of the Arduino code the output is 
displayed with printing the parameters for the alarm and consistency of distraction when process is finished with a closing block brace. 


6b. Arduino: 
  const int buzzer = 8;

int alarmActive = 0;
int distractionTime = 0;

void setup() {
  Serial.begin(9600);
  pinMode(buzzer, OUTPUT);
  noTone(buzzer);
}

void loop() {
  if (Serial.available() > 0) {

    String message = Serial.readStringUntil('\n');
    message.trim();

    int comma = message.indexOf(',');

    if (comma != -1) {
      alarmActive = message.substring(0, comma).toInt();
      distractionTime = message.substring(comma + 1).toInt();

      if (alarmActive == 1) {
        tone(buzzer, 1000);
      } else {
        noTone(buzzer);
      }

      Serial.print("Alarm: ");
      Serial.print(alarmActive);
      Serial.print(" | Distraction: ");
      Serial.println(distractionTime);
    }
  }
}



7. Yolo nano AI Models:
   a. The code uses yolo11n.pt. To try YOLO26 Nano, set MODEL_PATH = "yolo26n.pt" (needs Ultralytics 8.4.0 or later).
   b. Google Drive Files to both Nano Models:
       yolo11n.pt
       yolo26n.pt


   8. GUI Design:
      ┌──────────────────────────────────────┐
│ StudyAI                        _ □ × │
├──────────────────────────────────────┤
│          FOCUSED  (status bar)       │
├──────────────────────────────────────┤
│                                      │
│    Live camera with detection boxes  │
│                                      │
├──────────────────────────────────────┤
│ FOCUSED 00:00  DISTRACTED 00:00  ... │
│           [ Stop session ]           │
└──────────────────────────────────────┘

Element	Color
Focused	#2e7d32 (green)
Distracted	#c62828 (red)
Away	#f9a825 (amber)
Starting or error	#455a64 (slate)

The status is always written as text, so it does not depend on color alone.



9. Ultralytics Platform: 

Use Ultralytics Platform to upload and annotate desk images, train, and track runs.

Create an account and upload a dataset.
Create an API key under Settings → API Keys.
Set the key on your training machine. Never commit it to GitHub.
bash
export ULTRALYTICS_API_KEY="YOUR_API_KEY"
Train both models, replacing the placeholders:

yolo train model=yolo11n.pt data=ul://YOUR_USERNAME/datasets/YOUR_DATASET epochs=100 imgsz=640 project=YOUR_USERNAME/studyai name=yolo11n-desk
yolo train model=yolo26n.pt data=ul://YOUR_USERNAME/datasets/YOUR_DATASET epochs=100 imgsz=640 project=YOUR_USERNAME/studyai name=yolo26n-desk

Training on a GPU machine or in the cloud is recommended over training on the Pi.

Custom models: class numbers follow your dataset. Update PERSON and PHONE in studyai.py to match, then export your best.pt to NCNN.


10. Running Log:
The program prints a session summary but does not save a file. On the Raspberry Pi, this saves the terminal output:

python -u studyai_pi.py | tee -i run_log.txt


11. OpenCV Webcam screen display: 

The OpenCV window shows detection boxes, status, session and remaining time, current and total distraction, alarm state and FPS.

Status	Meaning
PHONE OVERLAP	Overlap seen, delay still counting
DISTRACTED	Overlap lasted past the delay
UNCERTAIN	No person detected
STUDY SETUP VISIBLE	Person plus a book or laptop
NO PHONE OVERLAP	Person detected, no overlap


12. Google Drive Zip File:

a. Put your documents in docs/. make_zip.py packages them with the code, models and logs based on the link to the file: https://drive.google.com/file/d/1gTFccJLEYxNHUZp-_xlmG3Wd2n0Dpnfz/view
b. The Project File should be analyzed per document and validated for any missing code 
c. Upload the ZIP to Google Drive.
d. Choose Share → General access → Anyone with the link → Viewer.
e. Paste the link into the Downloads line at the top of this README.

  Check the logs and documents for personal information before sharing.



 13. Troubleshooting:

 Problem	Try
Camera does not open	Use --picamera for a Camera Module, or try --camera 1
Arduino port not found	Run ls /dev/ttyACM* /dev/ttyUSB*
Permission denied on the port	sudo usermod -aG dialout $USER, then reboot
ImageTk import error	sudo apt install python3-pil.imagetk
Slow video	Use the NCNN folders, not the .pt files




14. Privacy and License:

StudyAI does not save camera frames. Please tell anyone in view that the camera is running.

Ultralytics YOLO is offered under AGPL-3.0 or a commercial Enterprise license. Check the license terms and add a suitable LICENSE file before publishing.








