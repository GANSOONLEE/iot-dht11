#include <WiFi.h>
#include <DHT.h>
#include <AxunDHT11HttpClient.h>

const char* ssid     = "";
const char* password = "";

const String url = "";
const String token = "";
const String sensorId = "; 

#define DHTPIN 12
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
AxunDHT11HttpClient axunHttp(url, token);

unsigned long lastUploadTime = 0;
const unsigned long uploadInterval = 2000; // 上傳間隔，單位為毫秒 (2000ms = 2秒)

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    dht.begin();
    Serial.println("DHT11 感測器已啟動。");

    Serial.print("正在連線至 Wi-Fi: ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWi-Fi 連線成功！");
    Serial.print("IP 位址: ");
    Serial.println(WiFi.localIP());
}

void loop() {
    if (millis() - lastUploadTime >= uploadInterval) {
        lastUploadTime = millis();

        float hum = dht.readHumidity();
        float temp = dht.readTemperature(); 

        if (isnan(temp) || isnan(hum)) {
            Serial.println("錯誤：無法從 DHT11 感測器讀取資料，請檢查線路！");
            return; 
        }

        Serial.print("目前溫度: "); Serial.print(temp);
        Serial.print(" °C, 濕度: "); Serial.print(hum); Serial.println(" %");

        if (WiFi.status() == WL_CONNECTED) {
            Serial.println("正在發送資料到伺服器...");
            int responseCode = axunHttp.sendPostJson(sensorId, temp, hum);

            if (responseCode > 0) {
                Serial.print("發送成功！伺服器回應碼: ");
                Serial.println(responseCode);
            } else {
                Serial.print("發送失敗，HTTP 錯誤代碼: ");
                Serial.println(responseCode);
            }
        } else {
            Serial.println("Wi-Fi 斷線，嘗試重新連線...");
            WiFi.begin(ssid, password);
        }
        Serial.println("------------------------------------");
    }
}