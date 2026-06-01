// ==========================================
// PROYECTO: PROTOTIPO DE INCUBADORA NEONATAL
// INGENIERÍA BIOMÉDICA
// ==========================================

#include <Wire.h>               
#include <LiquidCrystal_I2C.h>  
#include <DHT.h>               

#define DHTPIN 4          
#define DHTTYPE DHT11    
#define BUTTON_PIN 12     
#define BUZZER_PIN 14      
#define LED_GREEN 25       
#define LED_YELLOW 26      
#define LED_RED 27         

LiquidCrystal_I2C lcd(0x27, 16, 2); 
DHT dht(DHTPIN, DHTTYPE);           

bool sistemaActivo = false;         
bool estadoBotonAnterior = HIGH;    
unsigned long tiempoUltimaLectura = 0; 
unsigned long tiempoUltimoBeep = 0;    
bool estadoBuzzer = false;          

void setup() {
  Serial.begin(115200); 
  pinMode(BUTTON_PIN, INPUT_PULLUP); 
  pinMode(BUZZER_PIN, OUTPUT);       
  pinMode(LED_GREEN, OUTPUT);        
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  dht.begin();       
  lcd.init();        
  lcd.backlight();   
  lcd.clear();                 
  lcd.setCursor(0, 0);         
  lcd.print("Incubadora Lista"); 
  lcd.setCursor(0, 1);         
  lcd.print("Presiona el boton");
}

void loop() {
  bool estadoBoton = digitalRead(BUTTON_PIN); 
  
  if (estadoBoton == LOW && estadoBotonAnterior == HIGH) {
    sistemaActivo = !sistemaActivo; 
    lcd.clear(); 
    
    if(!sistemaActivo){ 
      lcd.setCursor(0, 0);
      lcd.print("Monitoreo");
      lcd.setCursor(0, 1);
      lcd.print("Pausado...");
      apagarAlertas(); 
    }
    delay(200); 
  }
  estadoBotonAnterior = estadoBoton; 
  
  if (sistemaActivo) {
    if (millis() - tiempoUltimaLectura > 2000) {
      tiempoUltimaLectura = millis(); 
      
      float humedad = dht.readHumidity();      
      float temp = dht.readTemperature();      
      
      if (isnan(humedad) || isnan(temp)) {
        lcd.setCursor(0, 0);
        lcd.print("Error de Sensor!");
        return; 
      }
      
      lcd.setCursor(0, 0);
      lcd.print("Temp: "); lcd.print(temp, 1); lcd.print(" C    ");
      lcd.setCursor(0, 1);
      lcd.print("Hum:  "); lcd.print(humedad, 1); lcd.print(" %    ");
      
      if (temp >= 36.5 && temp <= 37.5) {
        estadoNormal(); 
      }
      else if ((temp >= 36.0 && temp < 36.5) || (temp > 37.5 && temp <= 38.0)) {
        estadoAlerta(); 
      }
      else {
        estadoPeligro(); 
      }
    }
  }
}

void apagarAlertas() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);
  noTone(BUZZER_PIN); 
}

void estadoNormal() {
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);
  noTone(BUZZER_PIN); 
}

void estadoAlerta() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, HIGH);
  digitalWrite(LED_RED, LOW);
  
  if (millis() - tiempoUltimoBeep > 1000) {
    tiempoUltimoBeep = millis();
    estadoBuzzer = !estadoBuzzer;
    
    if (estadoBuzzer) {
      tone(BUZZER_PIN, 1000); 
    } else {
      noTone(BUZZER_PIN);     
    }
  }
}

void estadoPeligro() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, HIGH);
  
  if (millis() - tiempoUltimoBeep > 300) {
    tiempoUltimoBeep = millis();
    estadoBuzzer = !estadoBuzzer;
    
    if (estadoBuzzer) {
      tone(BUZZER_PIN, 2000); 
    } else {
      noTone(BUZZER_PIN);  
    }
  }
}