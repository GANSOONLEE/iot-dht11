#ifndef AXUN_DHT11_HTTP_CLIENT
#define AXUN_DHT11_HTTP_CLIENT

#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

class AxunDHT11HttpClient {
public:
    AxunDHT11HttpClient(const String& url, const String& token);
    ~AxunDHT11HttpClient();

    int sendPostJson(const String& sensorId, float temperature, float humidity);

private:
    String _url;
    String _token;
};

#endif