// Copy this file to secret.h (ignored by Git) and fill in your local Wi-Fi and AWS IoT Core credentials.
#ifndef SECRET_H
#define SECRET_H

#include <pgmspace.h>

// Wi-Fi credentials
static const char SECRET_SSID[] = "YOUR_WIFI_SSID";
static const char SECRET_PASS[] = "YOUR_WIFI_PASSWORD";

// AWS IoT Core configuration
static const char SECRET_THINGNAME[]    = "esp32-multisensor-node";
static const char SECRET_AWS_ENDPOINT[] = "your-ats-endpoint.iot.us-east-1.amazonaws.com";

// Amazon Root CA 1 (PEM)
static const char SECRET_CERT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
REPLACE_WITH_AMAZON_ROOT_CA_1_CERTIFICATE
-----END CERTIFICATE-----
)EOF";

// Device Certificate (PEM)
static const char SECRET_CERT_CRT[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
REPLACE_WITH_AWS_IOT_DEVICE_CERTIFICATE
-----END CERTIFICATE-----
)EOF";

// Device Private Key (PEM) — paste full PEM block here locally
static const char SECRET_CERT_PRIVATE[] PROGMEM = R"EOF(
<PASTE_YOUR_AWS_IOT_DEVICE_PRIVATE_KEY_PEM_HERE>
)EOF";

#endif // SECRET_H
