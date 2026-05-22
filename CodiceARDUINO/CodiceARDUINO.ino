// CONFIGURAZIONE PIN LED
const int red1 = 20;   const int green1 = 3;   const int blue1 = 4; 
const int red2 = 5;   const int green2 = 6;   const int blue2 = 7;
const int red3 = 8;   const int green3 = 9;   const int blue3 = 10;
const int red4 = 11;  const int green4 = 12;  const int blue4 = 13; 
const int red5 = 44;  const int green5 = 45;  const int blue5 = 46;

//controllo motore 
const int motorPin = 21; 

const int enB = 2;    // Pin PWM per la velocità
const int in3 = 22;   // Direzione 1
const int in4 = 23;   // Direzione 2

byte targetR = 0, targetG = 0, targetB = 0;
byte currentBPM = 0;
bool isPlaying = false;

// Gestione del tempo
unsigned long lastUpdate = 0;
float rainbowPhase = 0.0;

void setup() {
  Serial.begin(9600);

  // Setup PIN LED
  pinMode(red1, OUTPUT); pinMode(green1, OUTPUT); pinMode(blue1, OUTPUT);
  pinMode(red2, OUTPUT); pinMode(green2, OUTPUT); pinMode(blue2, OUTPUT);
  pinMode(red3, OUTPUT); pinMode(green3, OUTPUT); pinMode(blue3, OUTPUT);
  pinMode(red4, OUTPUT); pinMode(green4, OUTPUT); pinMode(blue4, OUTPUT);
  pinMode(red5, OUTPUT); pinMode(green5, OUTPUT); pinMode(blue5, OUTPUT);
  
  // Setup vecchi e nuovi motori
  pinMode(motorPin, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  spegniTutto();
}

void loop() {
  if (Serial.available() >= 4) {
    targetR = Serial.read();
    targetG = Serial.read();
    targetB = Serial.read();
    currentBPM = Serial.read();

    if (targetR == 0 && targetG == 0 && targetB == 0) {
      isPlaying = false;
      spegniTutto();
    } else {
      isPlaying = true;
    }
  }

  if (isPlaying) {
    // Calcolo della velocità in base ai BPM
    int motorSpeed = map(currentBPM, 40, 220, 50, 255); 
    motorSpeed = constrain(motorSpeed, 0, 255); 
    
    // Controllo vecchio motore
    analogWrite(motorPin, motorSpeed);

    // Controllo NUOVO MOTORE (L298N Canale B)
    // Impostiamo la direzione in avanti (IN3 HIGH e IN4 LOW)
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    // Mandiamo il segnale PWM per regolare la velocità su ENB
    analogWrite(enB, motorSpeed);

    unsigned long now = millis();
    if (now - lastUpdate > 20) { 
      lastUpdate = now;
      
      float speedFactor = (currentBPM / 60.0) * 0.05; 
      rainbowPhase += speedFactor;
      if (rainbowPhase > 2.0 * PI) rainbowPhase -= 2.0 * PI;

      aggiornaLED(1, red1, green1, blue1, 0.0);
      aggiornaLED(2, red2, green2, blue2, 0.5);
      aggiornaLED(3, red3, green3, blue3, 1.0);
      aggiornaLED(4, red4, green4, blue4, 1.5);
      aggiornaLED(5, red5, green5, blue5, 2.0);
    }
  }
}

void aggiornaLED(int id, int rPin, int gPin, int bPin, float offset) {
  float wave = sin(rainbowPhase + offset);

  int rOut = targetR + (wave * 40);
  int gOut = targetG + (sin(rainbowPhase + offset + 2.0) * 40); 
  int bOut = targetB + (sin(rainbowPhase + offset + 4.0) * 40);

  rOut = constrain(rOut, 0, 255);
  gOut = constrain(gOut, 0, 255);
  bOut = constrain(bOut, 0, 255);

  if (targetR == 0) rOut = 0;
  if (targetG == 0) gOut = 0;
  if (targetB == 0) bOut = 0;

  analogWrite(rPin, rOut);
  analogWrite(gPin, gOut);
  analogWrite(bPin, bOut);
}

void spegniTutto() {
  analogWrite(motorPin, 0);
  
  // Spegnimento L298N
  analogWrite(enB, 0);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  
  analogWrite(red1, 0); analogWrite(green1, 0); analogWrite(blue1, 0);
  analogWrite(red2, 0); analogWrite(green2, 0); analogWrite(blue2, 0);
  analogWrite(red3, 0); analogWrite(green3, 0); analogWrite(blue3, 0);
  analogWrite(red4, 0); analogWrite(green4, 0); analogWrite(blue4, 0);
  analogWrite(red5, 0); analogWrite(green5, 0); analogWrite(blue5, 0);
}
