// Definim pinii utilizati
const int hallSensorPin = 5; // Pinul digital conectat la senzorul Hall
const int ledPin = 6;       // Pinul digital conectat la LED

const int trigPin1 = 8;  
const int echoPin1 = 9; 
const int trigPin2 = 12;  
const int echoPin2 = 13; 

const int verde = 10;   
const int rosu = 11;   
const int buzzerPin = 7; 

long duration1, distance1;
long duration2, distance2;  

unsigned long redLightStartTime = 0;  
boolean isRedLightOn = false;
const unsigned long RED_LIGHT_THRESHOLD = 10000; 

void setup() {
    pinMode(trigPin1, OUTPUT);  
    pinMode(echoPin1, INPUT); 
    pinMode(trigPin2, OUTPUT);  
    pinMode(echoPin2, INPUT);  
    
    pinMode(rosu, OUTPUT); 
    pinMode(verde, OUTPUT); 
    pinMode(buzzerPin, OUTPUT);
    
    pinMode(hallSensorPin, INPUT); // Setam pinul senzorului Hall ca intrare
    pinMode(ledPin, OUTPUT);       // Setam pinul LED-ului ca iesire
    digitalWrite(ledPin, LOW);     // Initial, LED-ul este stins

    digitalWrite(rosu, HIGH);
    digitalWrite(verde, LOW);
    digitalWrite(buzzerPin, LOW);
    
    Serial.begin(9600);  
}

void loop() {
    
    distance1 = measureDistance(trigPin1, echoPin1);
    
    
    delay(10);
    
    
    distance2 = measureDistance(trigPin2, echoPin2);
    
   
    Serial.print("Distance_1: ");  
    Serial.print(distance1);  
    Serial.print("  ");  
    Serial.print("Distance_2: ");  
    Serial.println(distance2);  

    // LED control logic for distances
    if (distance1 <= 10 && distance2 <= 10) {
        digitalWrite(rosu, LOW);
        digitalWrite(verde, HIGH);
        digitalWrite(buzzerPin, LOW);  
        isRedLightOn = false;
    } else {
        digitalWrite(rosu, HIGH);
        digitalWrite(verde, LOW);
        
        
        if (!isRedLightOn) {
            redLightStartTime = millis();
            isRedLightOn = true;
        }
        
      
        if (isRedLightOn && (millis() - redLightStartTime >= RED_LIGHT_THRESHOLD)) {
            digitalWrite(buzzerPin, HIGH);
        }
    }

    // Hall sensor and LED logic
    int hallState = digitalRead(hallSensorPin); // Citim starea senzorului Hall

    if (hallState == LOW) {
        // Magnet detectat
        digitalWrite(ledPin, LOW); // Stingem LED-ul
    } else {
        // Magnet absent
        digitalWrite(ledPin, HIGH); // Aprindem LED-ul
    }
    
    delay(100);
}

long measureDistance(int trigPin, int echoPin) {
    
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    
    
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
   
    long duration = pulseIn(echoPin, HIGH);
    
    
    return (duration * 0.0343) / 2;
}
