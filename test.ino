#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <LedControl.h>
#include <DHT.h>

// --- إعدادات الحساس ---
#define DHTPIN A3          // طرف الداتا متصل بـ D2
#define DHTTYPE DHT11     // غيرها إلى DHT22 لو الحساس عندك أبيض (DHT22)
DHT dht(DHTPIN, DHTTYPE);

// --- إعدادات شاشة LCD I2C ---
// العنوان غالباً 0x27 أو 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- إعدادات LED Matrix MAX7219 ---
// (DIN = D11, CLK = D13, CS = D10, عدد الشاشات = 1)
LedControl lc = LedControl(11, 13, 10, 1);

// --- حدود درجات الحرارة (يمكنك تعديلها حسب رغبتك) ---
const float HIGH_TEMP_LIMIT = 30.0; // أعلى من 30 = حرارة عالية
const float LOW_TEMP_LIMIT  = 20.0; // أقل من 20 = حرارة منخفضة

// --- الرسومات (8x8 Bitmaps) ---
// 1. وجه مبتسم (درجة حرارة طبيعية)
byte smileFace[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

// 2. سهم لأعلى / إنذار حرارة عالية
byte highTempIcon[8] = {
  B00011000,
  B00111100,
  B01111110,
  B11011011,
  B00011000,
  B00011000,
  B00011000,
  B00011000
};

// 3. سهم لأسفل / إنذار برودة
byte lowTempIcon[8] = {
  B00011000,
  B00011000,
  B00011000,
  B00011000,
  B11011011,
  B01111110,
  B00111100,
  B00011000
};

// 4. علامة خطأ في القراءة (X)
byte errorIcon[8] = {
  B10000001,
  B01000010,
  B00100100,
  B00011000,
  B00011000,
  B00100100,
  B01000010,
  B10000001
};

void drawIcon(byte icon[8]) {
  for (int row = 0; row < 8; row++) {
    lc.setRow(0, row, icon[row]);
  }
}

void setup() {
  dht.begin();
  
  lcd.init();
  lcd.backlight();
  
  lc.shutdown(0, false); // تفعيل شاشة الماتريكس
  lc.setIntensity(0, 6); // درجة السطوع (من 0 إلى 15)
  lc.clearDisplay(0);

  lcd.setCursor(0, 0);
  lcd.print("Climate Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);
  lcd.clear();
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // قراءة الحرارة بالسيليزيوس

  // التحقق من صحة قراءة الحساس
  if (isnan(h) || isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    lcd.setCursor(0, 1);
    lcd.print("Check DHT Pin D2");
    drawIcon(errorIcon);
    delay(1000);
    return;
  }

  // عرض درجة الحرارة والرطوبة على السطر الأول في LCD
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(t, 1);
  lcd.print((char)223); // رمز الدرجة °
  lcd.print("C H:");
  lcd.print((int)h);
  lcd.print("%  ");

  // تحديد الحالة وعرضها على السطر الثاني + LED Matrix
  lcd.setCursor(0, 1);
  if (t > HIGH_TEMP_LIMIT) {
    lcd.print("HIGH TEMP ALERT!");
    drawIcon(highTempIcon);
    delay(400);
    lc.clearDisplay(0); // تأثير وميض (Blinking) للتحذير
    delay(300);
  } 
  else if (t < LOW_TEMP_LIMIT) {
    lcd.print("LOW TEMP ALERT! ");
    drawIcon(lowTempIcon);
    delay(400);
    lc.clearDisplay(0);
    delay(300);
  } 
  else {
    lcd.print("Status: NORMAL  ");
    drawIcon(smileFace);
    delay(1000);
  }
}
