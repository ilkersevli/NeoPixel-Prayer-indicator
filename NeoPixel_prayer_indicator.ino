
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>
#include <ArduinoJson.h>
#include <WiFiUdp.h>
#include <WiFiClientSecure.h>
#include <NTPClient.h>
#include <Adafruit_NeoPixel.h>

#ifdef __AVR__
  #include <avr/power.h>
#endif
#define PIN 2  //neopixle led pini
#define NUMPIXELS 5 //neopixel led adet

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800); //led sayısı, pini, renk sırası, gecikme süresi
#define DELAYVAL 800 //animasyon geçiş hızı

const char* ssid = "xxxxxxx";
const char* password = "xxxxxx";

const char* data_timings_sabah ;
const char*data_timings_Sunrise ;
const char* data_timings_ogle ;
const char* data_timings_ikindi ;
const char* data_timings_aksam ;
const char* data_timings_yatsı ;
const char* data_timings_Imsak ;
int monthNumber;

WiFiUDP ntpUDP; //ntp server tanımlama
NTPClient timeClient(ntpUDP, "pool.ntp.org"); //ntp server adı tanımlama

//-------------------------------------------------------------
void setup() {
  Serial.begin(115200); //serial haberleşme başladı

  pixels.begin(); //NeoPixel başlatır

  WiFi.begin(ssid, password); // wifi başlatılıyor
  Serial.println("Bağlanılıyor");
  while (WiFi.status() != WL_CONNECTED) { //bağlantı kurma döngüsü
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.print("WiFi ağına bağlandı, IP Adresi: ");
  Serial.println(WiFi.localIP()); //ip adresi seri ekrana yazdırıldı
  timeClient.begin();

  // GMT +1 = 3600
  // GMT +8 = 28800
  // GMT -1 = -3600
  // GMT 0 = 0
  timeClient.setTimeOffset(10800); //zaman ayarlandı

  fetchData(); //fetch parametresi çağrıldı
  ledayari(); //ledayari parametresi çağrıldı
}
//-------------------------------------------------------------
void loop() {
  timeClient.update(); //ntp güncelleniyor
  pixels.setBrightness(5);
  pixels.show();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[WIFI] Bağlantı koptu, yeniden bağlanılıyor...");
    WiFi.reconnect();
    delay(5000);
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("[WIFI] Yeniden bağlanamadı!");
      return;
    }
    Serial.println("[WIFI] Yeniden bağlandı.");
  }  

  int currentHour = timeClient.getHours(); // saat bilgisi alındı ve currenthours atandı
  int currentMinute = timeClient.getMinutes(); // dk bilgisi alındı ve currentminute atandı
  String saat = (String(currentHour).length() == 1 ? "0" + String(currentHour) : String(currentHour)) + ":" + //saati 1.0 ise 01.0 yapar
                (String(currentMinute).length() == 1 ? "0" + String(currentMinute) : String(currentMinute)); //saati 01.0 yerine 01.00 yapar
  
  Serial.println("---Saat: " + saat + " ---"); //saat seri ekrana yazdırıldı
  Serial.print("Sabah: ");  //seri ekrana yazdırılıyor
  Serial.println(data_timings_sabah);
  Serial.print("Güneş: "); 
  Serial.println(data_timings_Sunrise);
  Serial.print("Öğle: ");
  Serial.println(data_timings_ogle);
  Serial.print("İkindi: ");
  Serial.println(data_timings_ikindi);
  Serial.print("Akşam: ");
  Serial.println(data_timings_aksam);
  Serial.print("Yatsı: ");
  Serial.println(data_timings_yatsı);
  Serial.print("Hicri ay: ");
  Serial.println(monthNumber);

  
  if(String(data_timings_sabah) == saat ){ //eğer saat ile vakit eşitse döngüye girer
    Serial.println("Sabah Ezanı okunuyor");
    pixels.setBrightness(100);
    pixels.setPixelColor(1, pixels.Color(0, 255, 0)); // neopixel rengi yeşile ayarlandı
    pixels.setPixelColor(2, pixels.Color(0, 255, 0));
    pixels.setPixelColor(3, pixels.Color(0, 255, 0));
    pixels.setPixelColor(4, pixels.Color(0, 255, 0));
    for (int i = 0; i < 90; i++) { //for döngüsü 90 kez başlatılır(3dk) 
      pixels.setPixelColor(0, pixels.Color(255, 255, 255)); // 
      pixels.show();
      delay(1000); // 1 saniye bekledi
      pixels.setPixelColor(0, pixels.Color(0, 0, 0)); // LED'i kapattı
      pixels.show();
      delay(1000); // 1 saniye bekleyin
    }
    pixels.setBrightness(5);
    pixels.setPixelColor(0, pixels.Color(255, 255, 255)); // neopixel rengi beyaz ayarlandı
    pixels.show();
    delay(1800000); //30dk bekledi
    pixels.setPixelColor(0, pixels.Color(255, 0, 0)); // neopixel rengi kırmızı ayarlandı
    pixels.setBrightness(5);
    pixels.show();
  }
  if(String(data_timings_ogle) == saat ){
    Serial.println("Öğle Ezanı okunuyor");
    pixels.setBrightness(100);
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.setPixelColor(2, pixels.Color(0, 255, 0));
    pixels.setPixelColor(3, pixels.Color(0, 255, 0));
    pixels.setPixelColor(4, pixels.Color(0, 255, 0));
    for (int i = 0; i < 150; i++) {  // for döngüsü 150kez başladı(5dk)
      pixels.setPixelColor(1, pixels.Color(255, 255, 255));
      pixels.show();
      delay(1000);
      pixels.setPixelColor(1, pixels.Color(0, 0, 0));
      pixels.show();
      delay(1000);
    }
    pixels.setBrightness(5);
    pixels.setPixelColor(1, pixels.Color(255, 255, 255));
    pixels.show();
    delay(1800000);
    pixels.setPixelColor(1, pixels.Color(255, 0, 0));
    pixels.show();
  }
  if(String(data_timings_ikindi) == saat ){
    Serial.println("İkindi Ezanı okunuyor");
    pixels.setBrightness(100);
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.setPixelColor(1, pixels.Color(255, 0, 0));
    pixels.setPixelColor(3, pixels.Color(0, 255, 0));
    pixels.setPixelColor(4, pixels.Color(0, 255, 0));
    for (int i = 0; i < 150; i++) {  
      pixels.setPixelColor(2, pixels.Color(255, 255, 255));
      pixels.show();
      delay(1000);
      pixels.setPixelColor(2, pixels.Color(0, 0, 0));
      pixels.show();
      delay(1000);
    }
    pixels.setBrightness(5);
    pixels.setPixelColor(2, pixels.Color(255, 255, 255));
    pixels.show();
    delay(1800000);
    pixels.setPixelColor(2, pixels.Color(255, 0, 0));
    pixels.show();
  }
  if(String(data_timings_aksam) == saat ){
    Serial.println("Akşam Ezanı okunuyor");
    pixels.setBrightness(100);
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.setPixelColor(1, pixels.Color(255, 0, 0));
    pixels.setPixelColor(2, pixels.Color(255, 0, 0));
    pixels.setPixelColor(4, pixels.Color(0, 255, 0));
    for (int i = 0; i < 90; i++) {  
      pixels.setPixelColor(3, pixels.Color(255, 255, 255));
      pixels.show();
      delay(1000);
      pixels.setPixelColor(3, pixels.Color(0, 0, 0));
      pixels.show();
      delay(1000);
    }
    pixels.setBrightness(5);
    pixels.setPixelColor(3, pixels.Color(255, 255, 255));
    pixels.show();
    delay(1800000);
    pixels.setPixelColor(3, pixels.Color(255, 0, 0));
    pixels.show();
  }
  if(String(data_timings_yatsı) == saat ){
    Serial.println("Yatsı Ezanı okunuyor");
    pixels.setBrightness(100);
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.setPixelColor(1, pixels.Color(255, 0, 0));
    pixels.setPixelColor(2, pixels.Color(255, 0, 0));
    pixels.setPixelColor(3, pixels.Color(255, 0, 0));
    for (int i = 0; i < 150; i++) {  
      pixels.setPixelColor(4, pixels.Color(255, 255, 255));
      pixels.show();
      delay(1000);
      pixels.setPixelColor(4, pixels.Color(0, 0, 0));
      pixels.show();
      delay(1000);
    }
    pixels.setBrightness(5);
    pixels.setPixelColor(4, pixels.Color(255, 255, 255));
    pixels.show();
    delay(3600000);
    pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.setPixelColor(1, pixels.Color(0, 0, 0));
    pixels.setPixelColor(2, pixels.Color(0, 0, 0));
    pixels.setPixelColor(3, pixels.Color(0, 0, 0));
    pixels.setPixelColor(4, pixels.Color(0, 0, 0));
    pixels.show();
    
  }

  if(saat == "00:01"){
    fetchData(); //fetch parametresi çağrıldı
    Serial.println("Vakitler güncellendi");
    pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.setPixelColor(1, pixels.Color(0, 0, 0));
    pixels.setPixelColor(2, pixels.Color(0, 0, 0));
    pixels.setPixelColor(3, pixels.Color(0, 0, 0));
    pixels.setPixelColor(4, pixels.Color(0, 0, 0));
    pixels.show();
  }
  for (const String& saatDegiskeni : {data_timings_sabah, data_timings_ogle, data_timings_ikindi, data_timings_aksam, data_timings_yatsı}) {
      if (saatDegiskeni.length() != 5 || saatDegiskeni[2] != ':') {
        Serial.println("[HATA] Saat formatı hatalı!");
        fetchData();
        return;
      }
      int hour = saatDegiskeni.substring(0, 2).toInt();
      int minute = saatDegiskeni.substring(3, 5).toInt();
      if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        Serial.println("[HATA] Saat aralığı hatalı!");
        fetchData();
        return;
      }
    }
  
  delay(5000);  // 5 saniye bekle
}
//-------------------------------------------------------------
void fetchData() {
  if (WiFi.status() == WL_CONNECTED) { // Eğer WiFi bağlıysa
    WiFiClientSecure client; // web isteği gönderme/cevap alma
    client.setInsecure();  // SSL sertifika doğrulamasını kapatır (ESP8266'da HTTPS bağlantının sorunsuz çalışması için kullanılır)
    client.setTimeout(10000); // WiFiClientSecure timeout

    HTTPClient http; // HTTPS bağlantısı için SSL destekli istemci
    http.setTimeout(10000); // 10 saniye timeout
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS); // Sunucudan gelen yönlendirmeleri (301/302) otomatik takip eder, API'nin yeni adrese yönlendirmesi durumunda bağlantının kopmasını engeller
    String url = "https://api.aladhan.com/v1/timingsByCity/:date?city=Burdur&country=Turkey&method=13"; // alternatif link https://api.aladhan.com/v1/timingsByCity?city=Burdur&country=Turkey&method=13

    Serial.print("[HTTP] begin...\n");
    if (http.begin(client, url)) {  // API isteği
      Serial.print("[HTTP] GET...\n");
      int httpCode = http.GET(); // HTTP isteği gönderiliyor
      if (httpCode > 0) { 
        Serial.printf("[HTTP] GET... code: %d\n", httpCode);
        if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) {
          String payload = http.getString();
          DynamicJsonDocument doc(2048);  // JSON verisini ayrıştırmak için bir nesne oluşturuluyor
          DeserializationError error = deserializeJson(doc, payload); // JSON verisi ayrıştırılıyor
          if (error) {
            Serial.print("[JSON] Hata: ");
            Serial.println(error.c_str());
            return;
          }
          JsonObject data = doc["data"];  // JSON verisi içinden "data" bölümü alınıyor
          JsonObject data_timings = data["timings"];  // "data" bölümü içinden "timings" bölümü alınıyor
          JsonObject hijri = data["date"]["hijri"];   // "data" bölümü içinden "data" içindeki "hijri" bölümü alınıyor
          JsonObject month = hijri["month"];
          monthNumber = month["number"];

          data_timings_sabah = data_timings["Fajr"];  // Namaz vakitleri JSON verisi içinden alınıyor ve değişkenlere atılıyor
          data_timings_Sunrise = data_timings["Sunrise"];
          data_timings_ogle = data_timings["Dhuhr"]; 
          data_timings_ikindi = data_timings["Asr"]; 
          data_timings_aksam = data_timings["Maghrib"]; 
          data_timings_yatsı = data_timings["Isha"]; 
          String Imsak = data_timings["Imsak"].as<String>();
          static String imsakStr;
          imsakStr = Imsak;
          data_timings_Imsak = imsakStr.c_str();
          if (!data_timings_Imsak || data_timings_Imsak[0] == '\0' ) {// vakitlerin içeriği boşmu diye kontrol ediyor
            Serial.println("[HATA] Vakitler boş geldi!");
            pixels.setBrightness(5);
            pixels.setPixelColor(3, pixels.Color(0, 0, 255)); //son 2 led ledler mavi
            pixels.setPixelColor(4, pixels.Color(0, 0, 255)); 
            pixels.show();        
            return;
          }
        }
        
      } else {  // Eğer istek başarısızsa
        Serial.printf("[HTTP] GET... başarısız, hata: %s\n", http.errorToString(httpCode).c_str()); // Serial monitöre hata yazdırılıyor
        while(true){ 
          pixels.setBrightness(5);
          pixels.setPixelColor(3, pixels.Color(255, 255, 255));
          pixels.setPixelColor(4, pixels.Color(255, 255, 255));
          pixels.show();
          delay(15000); //15 saniye bekle
          Serial.print("Yeniden Başlatılıyor");
          ESP.reset();

        }
      }
      http.end(); // HTTP bağlantısı kapatılıyor
    } else {
      Serial.printf("[HTTP} Bağlanılamıyor\n");
      while(true){
          pixels.setBrightness(5);
          pixels.setPixelColor(3, pixels.Color(0, 255, 255));
          pixels.setPixelColor(4, pixels.Color(0, 255, 255));
          pixels.show();
          delay(15000); //15 saniye bekle
          Serial.print("Yeniden Başlatılıyor");
          ESP.reset();
      }      
    }
  }
}
//-------------------------------------------------------------
void ledayari() {
  timeClient.update(); // NTP sunucusundan zaman güncellemesi yapılır.
  int currentHour = timeClient.getHours(); 
  int currentMinute = timeClient.getMinutes();
  String saat = (String(currentHour).length() == 1 ? "0" + String(currentHour) : String(currentHour)) + ":" + 
                (String(currentMinute).length() == 1 ? "0" + String(currentMinute) : String(currentMinute));
                
  Serial.println("Güncel Saat: " + saat);

  if (saat > String(data_timings_sabah)) { // Eğer saat sabah vaktinden büyükse kontrol başlar
    // Sabah kontrolü
    if (saat >= String(data_timings_sabah)) {
      Serial.println("Sabah vakti geçti.");
      pixels.setPixelColor(0, pixels.Color(255, 0, 0)); // neopixel rengi kırmızı ayarlandı
    } else {
      Serial.println("Sabah vakti geçmedi.");
      pixels.setPixelColor(0, pixels.Color(0, 255, 0)); // neopixel rengi yeşile ayarlandı
    }

    // Öğle kontrolü
    if (saat >= String(data_timings_ogle)) {
      Serial.println("Öğle vakti geçti.");
      pixels.setPixelColor(1, pixels.Color(255, 0, 0)); // neopixel rengi kırmızı ayarlandı
    } else {
      Serial.println("Öğle vakti geçmedi.");
      pixels.setPixelColor(1, pixels.Color(0, 255, 0)); // neopixel rengi yeşile ayarlandı
    }

    // İkindi kontrolü
    if (saat >= String(data_timings_ikindi)) {
      Serial.println("İkindi vakti geçti.");
      pixels.setPixelColor(2, pixels.Color(255, 0, 0)); // neopixel rengi kırmızı ayarlandı
    } else {
      Serial.println("İkindi vakti geçmedi.");
      pixels.setPixelColor(2, pixels.Color(0, 255, 0)); // neopixel rengi yeşile ayarlandı
    }

    // Akşam kontrolü
    if (saat >= String(data_timings_aksam)) {
      Serial.println("Akşam vakti geçti.");
      pixels.setPixelColor(3, pixels.Color(255, 0, 0)); // neopixel rengi kırmızı ayarlandı
    } else {
      Serial.println("Akşam vakti geçmedi.");
      pixels.setPixelColor(3, pixels.Color(0, 255, 0)); // neopixel rengi yeşile ayarlandı
    }

    // Yatsı kontrolü
    if (saat >= String(data_timings_yatsı)) {
      Serial.println("Yatsı vakti geçti.");
      pixels.setPixelColor(4, pixels.Color(255, 0, 0)); // neopixel rengi kırmızı ayarlandı
    } else {
      Serial.println("Yatsı vakti geçmedi.");
      pixels.setPixelColor(4, pixels.Color(0, 255, 0)); // neopixel rengi yeşile ayarlandı
    }
    pixels.setBrightness(5);
    pixels.show();
  }
}
