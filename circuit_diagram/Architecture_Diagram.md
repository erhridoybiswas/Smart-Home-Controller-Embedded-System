┌─────────────────────────────────────────────────────┐
│                      INPUTS                         │
├─────────────────────────────────────────────────────┤
│                                                     │
│  PIR Motion Sensor  ──────────┐                     │
│  LDR Light Sensor   ──────────┤                     │
│  DHT11 Temperature  ──────────┤                     │
│  Manual Light Switch──────────┤                     │
│  Manual Fan Switch  ──────────┤                     │
│  Manual Override    ──────────┤                     │
│  Security Mode      ──────────┤                     │
│                               ↓                     │
│                     Arduino UNO / ESP32             │
│                               ↓                     │
│                     Control Algorithm               │
│                  (Threshold + Priority Logic)        │
│                    ↓      ↓      ↓                  │
│                  Light   Fan   Security             │
│                    ↓      ↓      ↓                  │
│                  Relay  Relay  Buzzer + Red LED     │
│                    ↓      ↓      ↓                  │
│                 LCD/OLED  ← Status Display          │
│                                                     │
└─────────────────────────────────────────────────────┘