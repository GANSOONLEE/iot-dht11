#include "AxunDHT11HttpClient.h"

AxunDHT11HttpClient::AxunDHT11HttpClient(const String& url, const String& token) 
    : _url(url), _token(token) {
}

AxunDHT11HttpClient::~AxunDHT11HttpClient() {
}

int AxunDHT11HttpClient::sendPostJson(const String& sensorId, float temperature, float humidity) {
    HTTPClient http;
    
    http.begin(_url); 
    
    http.addHeader("Content-Type", "application/json");

    JsonDocument doc;
    doc["ID"] = sensorId;
    doc["T"] = temperature;
    doc["H"] = humidity;
    doc["TOKEN"] = _token;

    String requestBody;
    serializeJson(doc, requestBody);

    int httpResponseCode = http.POST(requestBody);
    
    http.end();
    return httpResponseCode;
}