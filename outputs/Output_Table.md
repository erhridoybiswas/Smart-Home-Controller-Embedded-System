Input/Output Table
Type	Component	Pin	Signal	Reading
Input	PIR Sensor	D2	Digital	HIGH/LOW
Input	LDR	A0	Analog	0-1023
Input	DHT11	D3	Digital (1-wire)	Temp/Humidity
Input	Security Switch	D4	Digital	HIGH/LOW
Input	Manual Override	D5	Digital	HIGH/LOW
Input	Manual Light Switch	D6	Digital	HIGH/LOW
Input	Manual Fan Switch	D7	Digital	HIGH/LOW
Output	Light Relay	D8	Digital	HIGH/LOW
Output	Fan Relay	D9	Digital	HIGH/LOW
Output	Buzzer	D10	Digital	HIGH/LOW
Output	Red LED	D11	Digital	HIGH/LOW
Output	Green LED	D12	Digital	HIGH/LOW
Output	LCD	A4/A5 (SDA/SCL)	I2C	Display
Sensor Table
Sensor	Parameter	Range	Threshold	Action
LDR	Light Level	0-1023 (ADC)	< 500 = Dark, > 700 = Bright	Light control
PIR	Motion	0/1 (Digital)	1 = Motion detected	Light + Security
DHT11	Temperature	0-50°C	> 30°C = Hot, < 28°C = Cool	Fan control
Threshold Table
Parameter	Low Threshold	High Threshold	Hysteresis
LDR (Dark)	< 500	> 700	No (simple threshold)
Temperature	28°C (Fan OFF)	30°C (Fan ON)	Yes (2°C band)
Motion Timeout	10 seconds	N/A	No
Control Logic Table
Motion	Room	Temperature	Security Mode	Manual Override	Light	Fan	Alarm
No	Dark	Normal	OFF	OFF	OFF	OFF	OFF
Yes	Dark	Normal	OFF	OFF	ON	OFF	OFF
No	Bright	Normal	OFF	OFF	OFF	OFF	OFF
Yes	Bright	Normal	OFF	OFF	OFF	OFF	OFF
Any	Any	High (>30°C)	OFF	OFF	Auto	ON	OFF
Yes	Any	Any	ON	Any	Auto/Manual	Auto/Manual	ON
Any	Any	Any	Any	ON	Manual	Manual	Security Active