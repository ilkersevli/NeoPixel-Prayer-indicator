# NeoPixel prayer indicator

An **ESP8266** microcontroller project that fetches daily prayer times from the **Aladhan API**, synchronizes accurate local time via **NTP**, and displays prayer progression and call-to-prayer (Azan) alerts using **5 addressable NeoPixel LEDs** connected to **PIN 2 (GPIO2)**.

---

## How It Works

### 1. Wi-Fi Connection & Auto-Reconnect
- Connects to the configured Wi-Fi network at startup (`WiFi.begin(ssid, password)`) and prints the assigned IP address to the Serial Monitor (`115200` baud).
- Checks `WiFi.status()` in `loop()` and attempts automatic reconnection (`WiFi.reconnect()`) if the connection drops.
- Uses `WiFiClientSecure` with `client.setInsecure()` and `http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS)` so HTTPS requests and server redirects work on ESP8266.

### 2. Aladhan API Integration
- Fetches daily timings (`Fajr`, `Sunrise`, `Dhuhr`, `Asr`, `Maghrib`, `Isha`, and `Imsak`) plus the Hijri month number from the Aladhan API (`city=Burdur`, `country=Turkey`, `method=13`).
- Parses JSON payloads with **ArduinoJson**, validates `HH:MM` formatting and hour/minute ranges, and refreshes daily timings at `00:01`.
- Indicates fetch, empty-payload, or JSON parsing errors via NeoPixel status colors and Serial Monitor logs.

### 3. NTP Time Synchronization
- Syncs current time using `NTPClient` over UDP with `pool.ntp.org` and a timezone offset of `10800` seconds (**UTC+3**).
- Formats hours and minutes as two-digit `HH:MM` strings to match prayer times, update LED states, and trigger daily refreshes.

---

## Hardware & Setup

- **Microcontroller:** ESP8266
- **LEDs:** 5x NeoPixel LEDs (`NEO_GRB + NEO_KHZ800`) on `PIN 2` (`GPIO2`)
- **Libraries:** ESP8266 WiFi/HTTP/Secure client libraries, `ArduinoJson`, `NTPClient`, `Adafruit NeoPixel`
- **Usage:** Configure Wi-Fi credentials and location/time offset parameters as needed, upload the sketch to the ESP8266, and monitor output at `115200` baud.
