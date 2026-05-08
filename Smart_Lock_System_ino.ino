
#include <Keypad.h>
#include <Servo.h>

// --- إعدادات الكيبورد ---
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 

// السطر السليم والمطابق للمكتبة بدون أي أخطاء
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// --- إعدادات السيرفو ---
Servo myServo;
const int servoPin = 10; // السلك الأصفر للموتور واصل في دبوس 10

// --- إعدادات اللمبات والجرس ---
const int greenLed = 12;  // اللمبة الخضراء في دبوس 12
const int redLed = 11;    // اللمبة الحمراء في دبوس 11
const int buzzerPin = 13; // الجرس في دبوس 13

// --- إعدادات كلمة المرور ---
const String correctPassword = "1234"; // الباسوورد بتاعك
String inputPassword = "";             

void setup() {
  myServo.attach(servoPin);
  myServo.write(0); // الباب مقفول في البداية
  
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT); // تعريف الجرس كخرج
  
  // إغلاق كل شيء في البداية
  digitalWrite(greenLed, LOW);
  digitalWrite(redLed, LOW);
  digitalWrite(buzzerPin, LOW);
  
  Serial.begin(9600);
}

void loop() {
  char key = keypad.getKey();
  
  if (key) {
    // صوت نقرة خفيفة مع كل زرار بتضغط عليه
    digitalWrite(buzzerPin, HIGH);
    delay(50);
    digitalWrite(buzzerPin, LOW);
    
    if (key == '#') { // زرار الشباك للتأكيد
      if (inputPassword == correctPassword) {
        // لو الباسوورد صح
        digitalWrite(greenLed, HIGH);
        digitalWrite(redLed, LOW);
        
        // صفارة نجاح طويلة
        digitalWrite(buzzerPin, HIGH);
        delay(500);
        digitalWrite(buzzerPin, LOW);
        
        myServo.write(180); // افتح الباب
        delay(2500);        // انتظر 2.5 ثانية
        
        myServo.write(0);   // اقفل الباب
        digitalWrite(greenLed, LOW); // اطفئ اللمبة الخضراء
        
      } else {
        // لو الباسوورد غلط
        digitalWrite(redLed, HIGH);
        digitalWrite(greenLed, LOW);
        
        // 3 صفارات إنذار سريعة
        for (int i = 0; i < 3; i++) {
          digitalWrite(buzzerPin, HIGH);
          delay(150);
          digitalWrite(buzzerPin, LOW);
          delay(100);
        }
        delay(500); 
        digitalWrite(redLed, LOW); // اطفئ اللمبة الحمراء
      }
      inputPassword = ""; // تصفير المحاولة
    } 
    else if (key == '*') { // زرار النجمة للمسح
      inputPassword = "";
    } 
    else { 
      inputPassword += key; // إضافة الرقم المكتوب للباسوورد
    }
  }
}