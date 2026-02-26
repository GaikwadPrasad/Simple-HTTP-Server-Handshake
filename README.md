# 📡 ESP32 WiFi HTTP Server with Web Dashboard

## 📌 Project Description

This project demonstrates how to:

- Connect ESP32 to WiFi in Station Mode
- Handle WiFi events using ESP-IDF
- Automatically reconnect on WiFi disconnection
- Start an HTTP Web Server
- Serve HTML Web Dashboard
- Provide a JSON API endpoint
- Fetch data dynamically using JavaScript

The project is built using:

- ESP-IDF
- FreeRTOS
- ESP HTTP Server Component

---

## 🧠 Project Flow

```
ESP32 Boot
     ↓
Initialize NVS
     ↓
Initialize WiFi (STA Mode)
     ↓
Get IP Address
     ↓
Start HTTP Server
     ↓
Handle HTTP Requests
```

---

## 🌐 Available Endpoints

| Endpoint | Method | Description |
|-----------|--------|-------------|
| `/` | GET | Serves HTML Dashboard |
| `/hello` | GET | Returns simple text message |
| `/sensor` | GET | Returns temperature in JSON format |

---

## 🔹 Example JSON Response

```json
{
  "temperature": 28
}
```

---

## 📊 Web Dashboard Features

The root endpoint `/` serves an interactive webpage with:

- Connect button
- Message button
- Get Temperature button
- Dynamic temperature display using Fetch API
- Basic HTML + CSS styling

---

## ⚙️ WiFi Configuration

Update WiFi credentials in the code:

```c
#define WIFI_SSID      "YOUR_WIFI_NAME"
#define WIFI_PASS      "YOUR_WIFI_PASSWORD"
```

---

## 🛠️ Build & Flash Instructions (ESP-IDF)

### 1️⃣ Set Target

```bash
idf.py set-target esp32
```

### 2️⃣ Build Project

```bash
idf.py build
```

### 3️⃣ Flash & Monitor

```bash
idf.py -p /dev/ttyUSB0 flash monitor
```

Replace `/dev/ttyUSB0` with your serial port.

---

## 📡 Serial Monitor Output

After successful WiFi connection:

```
WiFi Connected!
IP Address: 192.168.X.X
```

Open browser:

```
http://192.168.X.X
```

---

## 🧩 Code Structure Overview

### 1️⃣ WiFi Initialization
- Configures ESP32 in Station Mode
- Registers event handlers
- Connects automatically
- Retries if disconnected

### 2️⃣ HTTP Server
- Uses `httpd_start()`
- Registers URI handlers
- Sends text, HTML, and JSON responses

### 3️⃣ Root HTML Page
- Embedded directly inside firmware
- Uses JavaScript `fetch()` to call `/sensor`
- Updates temperature dynamically

---

## 🔍 Important Components Used

- `esp_wifi.h`
- `esp_event.h`
- `esp_netif.h`
- `esp_http_server.h`
- `nvs_flash.h`
- FreeRTOS Task Management

---

## 🚀 Future Improvements

- Integrate real temperature sensor (DHT11 / DS18B20)
- Add HTTP POST request support
- Add WebSocket communication
- Add OTA firmware update
- Store WiFi credentials in NVS
- Add authentication system

---

## 📚 Learning Outcomes

This project helps understand:

- ESP32 WiFi Station Mode
- Event-driven programming in ESP-IDF
- TCP/IP stack basics
- HTTP protocol fundamentals
- REST API design in embedded systems
- Integration of embedded systems with web technologies

---

## 👨‍💻 Author

Prasad Gaikwad  
Electronics & Telecommunication Engineer  
Embedded Systems | IoT | ESP32 Development

---

## 📄 License

This project is open-source and free to use for learning and development purposes.
