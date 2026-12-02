# ESP8266 NeoPixel Prayer Times

An **ESP8266** microcontroller project that fetches daily prayer times from the **Aladhan API**, synchronizes accurate local time via **NTP**, and visualizes prayer status and call-to-prayer (Azan) alerts using **5 addressable NeoPixel LEDs** connected to **GPIO2 (PIN 2)**.

---

## How It Works

### 1. Wi-Fi Connection & Auto-Reconnect
- Connects to a configured Wi-Fi network at startup (`WiFi.begin(ssid, password)`).
- Monitors `WiFi.status()` inside `loop()` and attempts automatic reconnection (`WiFi.reconnect()`) if the connection drops.
- Uses `WiFiClientSecure` with `client.setInsecure()` and `http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS)` so HTTPS requests and HTTP redirects work reliably on ESP8266.

### 2. Aladhan API Integration
- Queries Aladhan's city timings endpoint (`https://api.aladhan.com/v1/timingsByCity/...?city=Burdur&country=Turkey&method=13`) to retrieve daily timings (`Fajr`, `Sunrise`, `Dhuhr`, `Asr`, `Maghrib`, `Isha`, and `Imsak`) along with the Hijri month number.
- Parses the JSON response using **ArduinoJson**, validates time formatting (`HH:MM`) and hour/minute ranges, and refreshes daily timings around `00:01`.
- Signals fetch, empty-data, or JSON errors on the NeoPixel LEDs and logs diagnostic messages to the Serial Monitor (`115200` baud).

### 3. NTP Time Synchronization
- Uses `NTPClient` over UDP with `pool.ntp.org` and a timezone offset of `10800` seconds (**UTC+3**).
- Formats hours and minutes into two-digit `HH:MM` strings (`00:00`–`23:59`) to compare against fetched prayer times and trigger LED animations and status updates.

---

## Hardware & Wiring

- **Microcontroller:** ESP8266 (e.g., NodeMCU / Wemos / ESP-01S)
- **LEDs:** 5x Addressable NeoPixel LEDs (`NEO_GRB + NEO_KHZ800`)
- **Data Pin:** `PIN 2` (`GPIO2`)
- **Serial Monitor:** `115200` baud for debugging Wi-Fi, NTP, HTTP, and JSON status

---

## Setup & Usage

1. Install the required Arduino libraries:
   - `ESP8266WiFi` / `ESP8266HTTPClient` / `WiFiClientSecure` (ESP8266 Arduino core)
   - `ArduinoJson`
   - `NTPClient`
   - `Adafruit NeoPixel`
2. Set your `ssid` and `password` in the sketch (replace credentials before publishing publicly if needed).
3. Verify the city, country, calculation `method`, and NTP offset (`10800` for UTC+3) for your location.
4. Upload the sketch to the ESP8266 and open the **Serial Monitor** at `115200` baud to monitor connection and timing logs.
