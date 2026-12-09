The data being stored within the Arduino Sketch Code is that it initiates with a contant buzzer integer data type of 8 along with other instance variables such as
for the alarm and the time of distraction within the StudyAI model. We also declared some methdos for the buzzer that begins the process with the system. The string
data type conveys the message for reading the file with a calling method, as well with if + else selection statements. At the end of the Arduino code the output is 
displayed with printing the parameters for the alarm and consistency of distraction when process is finished with a closing block brace. 


Arduino Sketch Code: 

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
