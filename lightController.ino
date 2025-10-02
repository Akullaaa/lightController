// Более плавное "дыхание" с использованием нелинейной функции

const int mosfetPin = 9;
const int cycleTime = 1000; // 1 секунда на полный цикл

unsigned long previousTime = 0;
const long interval = 10; // Обновление каждые 10мс (100 Гц)
float phase = 0.0;

void setup() {
  pinMode(mosfetPin, OUTPUT);
  setPwmFrequency(mosfetPin, 500);
  Serial.begin(9600);
  Serial.println("Плавное дыхание запущено");
}

void loop() {
  unsigned long currentTime = millis();
  
  if (currentTime - previousTime >= interval) {
    previousTime = currentTime;
    
    // Вычисляем фазу от 0 до 2*PI
    phase += (2 * PI * interval) / cycleTime;
    if (phase >= 2 * PI) {
      phase = 0;
    }
    
    // Синусоидальное изменение яркости (более естественное)
    float sineValue = (sin(phase) + 1) / 2; // От 0 до 1
    
    // Преобразуем в значение ШИМ (0-255) с инверсией для P-MOSFET
    int pwmValue = 255 - (int)(sineValue * 255);
    
    analogWrite(mosfetPin, pwmValue);
    
    // Вывод отладочной информации (опционально)
    static int lastPrint = 0;
    if (millis() - lastPrint > 500) {
      lastPrint = millis();
      Serial.print("Яркость: "); 
      Serial.print((int)(sineValue * 100)); 
      Serial.println("%");
    }
  }
}

void setPwmFrequency(int pin, float frequency) {
  if (pin == 9 || pin == 10) {
    TCCR1B = (TCCR1B & 0b11111000) | 0x03; // ~490 Гц
  }
}