# AxunDHT11HttpClient

一個專為 Arduino / ESP32 設計的輕量級擴充庫，用於讀取 **DHT11** 溫濕度感測器數據，並透過 **HTTP POST** 以 JSON 格式將資料上傳至指定伺服器。

## ✨ 功能特點

- **硬體整合**：自動整合 `DHT.h` 讀取溫濕度數據。
- **網路通訊**：支援 Wi-Fi 連線與 HTTP/HTTPS 傳輸（基於 `HTTPClient.h`）。
- **格式封裝**：內建 JSON 格式處理（基於 `ArduinoJson.h`），簡化資料封裝流程。

---

## 📦 必要相依套件 (Dependencies)

使用此擴充庫前，請確保你的 Arduino IDE 已安裝以下第三方程式庫：

1. **DHT sensor library** (by Adafruit)
2. **Adafruit Unified Sensor** (by Adafruit)
3. **ArduinoJson** (by Benoit Blanchon)

---

## 📂 專案架構

```text
IOT-DHT11/
├── src/
│   ├── AxunDHT11HttpClient.h    # 標頭檔（類別定義）
│   └── AxunDHT11HttpClient.cpp  # 實作檔（邏輯編寫）
├── examples/
│   └── Instance/
│       └── Instance.ino         # 完整實作範例
└── library.properties            # 擴充庫元數據
```

---

## 🚀 快速上手範例

以下為 `examples/Instance/Instance.ino` 的核心使用方式：

```cpp
#include <WiFi.h>
#include <DHT.h>
#include <AxunDHT11HttpClient.h>

// 1. Wi-Fi 與伺服器設定
const char* ssid = "你的_Wi-Fi_名稱";
const char* password = "你的_Wi-Fi_密碼";
const String url = "伺服器_API_URL";
const String token = "你的_TOKEN";
const String sensorId = "你的_感測器ID";

// 2. 硬體腳位定義
#define DHTPIN 12
#define DHTTYPE DHT11

DHT dht(DHTPIN, dHTTYPE);
AxunDHT11HttpClient axunHttp(url, token);

unsigned long lastUploadTime = 0;
const unsigned long uploadInterval = 2000; // 每 2 秒上傳一次

void setup() {
  Serial.begin(115200);
  delay(1000);

  dht.begin();
  Serial.println("DHT11 感測器已啟動。");

  // 連接 Wi-Fi
  Serial.print("正在連線至 Wi-Fi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi 已連線！");
}

void loop() {
  // 檢查是否到達上傳間隔
  if (millis() - lastUploadTime >= uploadInterval) {
    lastUploadTime = millis();

    // 讀取溫濕度
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    // 檢查讀取是否失敗
    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("無法從 DHT 感測器讀取數據！");
      return;
    }

    // 發送數據至伺服器
    if (WiFi.status() == WL_CONNECTED) {
      int httpResponseCode = axunHttp.sendPostJson(sensorId, temperature, humidity);
      Serial.print("HTTP 回應碼: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.println("Wi-Fi 連線中斷，無法發送數據。");
    }
  }
}
```

---

## 🛠️ API 說明書

### `AxunDHT11HttpClient` 類別

#### 1. 建構子 (Constructor)

```cpp
AxunDHT11HttpClient(const String& url, const String& token);
```

- **`url`**: 資料接收端的 HTTP/HTTPS API 網址。
- **`token`**: 用於伺服器身份驗證的憑證。

#### 2. 發送數據 (Methods)

```cpp
int sendPostJson(const String& sensorId, float temperature, float humidity);
```

- **參數**:
  - `sensorId`: 區分不同硬體設備的唯一識別碼。
  - `temperature`: 攝氏溫度數值。
  - `humidity`: 相對濕度百分比。
- **回傳值**: 返回 HTTP 狀態碼（例如：`200` 表示成功，`404` 或 `500` 表示伺服器異常，負數表示網路連線失敗）。

---

## 📝 授權條款

本專案採用 **MIT License** 授權。
