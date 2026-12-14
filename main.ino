#include <WiFi.h>
#include <WiFiClientSecure.h>

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASS";
const char* host = "example.com";

const char* root_ca = "-----BEGIN CERTIFICATE-----
...
-----END CERTIFICATE-----
";
const char* client_cert = "-----BEGIN CERTIFICATE-----
...
-----END CERTIFICATE-----
";
const char* client_key = "-----BEGIN PRIVATE KEY-----
...
-----END PRIVATE KEY-----
";

WiFiClientSecure client;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  client.setCACert(root_ca);
  client.setCertificate(client_cert);
  client.setPrivateKey(client_key);
  Serial.println("mTLS Client Configured");
}

void loop() {
  if (client.connect(host, 443)) {
    client.println("GET /api/telemetry HTTP/1.1");
    client.stop();
  }
  delay(10000);
}
