int redLED = 5;
int greenLED = 6;
int buzzer = 4;

int threshold = 512;

void setup() {
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  Serial.println("SAFAIGUARD SYSTEM");
  Serial.println("Enter a value between 0 and 1023:");
}

void loop() {

  if (Serial.available() > 0) {

    int inputValue = Serial.parseInt();

    // Clear remaining input characters
    while (Serial.available() > 0) {
      Serial.read();
    }

    if (inputValue < 0 || inputValue > 1023) {
      Serial.println("Invalid input! Enter 0 to 1023.");
      return;
    }

    Serial.print("Entered value: ");
    Serial.println(inputValue);

    if (inputValue > threshold) {

      digitalWrite(redLED, HIGH);
      digitalWrite(greenLED, LOW);

      tone(buzzer, 2000);

      Serial.println("DANGER! Threshold exceeded.");
      Serial.println("RED LED ON - BUZZER ON");

    }
    else {

      digitalWrite(redLED, LOW);
      digitalWrite(greenLED, HIGH);

      noTone(buzzer);

      Serial.println("NORMAL! Below threshold.");
      Serial.println("GREEN LED ON - BUZZER OFF");
    }

    Serial.println("-------------------------");
    Serial.println("Enter the next value:");
  }
}
