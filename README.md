# Sensor Data Model Training

This project contains a simple sensor data logger and a model training script for controlling an automated system with pump, fans, and light outputs.

## Repository Contents

- `train_model.py`: trains three `DecisionTreeClassifier` models using `sensor_data.csv` and prints the learned rules for `pump`, `fans`, and `light` outputs.
- `logger.py`: reads comma-separated sensor values from a serial port and appends them to `sensor_data.csv`.
- `sensor_data.csv`: dataset containing recorded sensor readings and corresponding control signals.
- `Project/Project.ino`: Arduino sketch folder (likely related to sensor/actuator hardware used to generate serial data).

## Dataset Format

The CSV file `sensor_data.csv` uses the following columns:

- `soil`: soil moisture value
- `temp`: temperature value
- `humidity`: humidity value
- `hour`: hour of day (24-hour format)
- `pump`: pump on/off output label
- `fans`: fans on/off output label
- `light`: light on/off output label

Example row:

```
350,28,60,14,1,1,1
```

This means:
- soil = 350
- temp = 28
- humidity = 60
- hour = 14
- pump = 1 (on)
- fans = 1 (on)
- light = 1 (on)

## Requirements

Install the required Python packages before running the scripts.

```powershell
python -m pip install pandas scikit-learn pyserial
```

## Running the Logger

`logger.py` reads sensor data from a serial port and appends it to `sensor_data.csv`.

```powershell
python logger.py
```

Notes:
- The script currently opens `COM5` at `9600` baud.
- Update the port if your device uses a different COM port.
- The script writes the CSV header only when `sensor_data.csv` is empty.
- It expects each serial line to contain exactly 7 comma-separated values.

## Training the Model

`train_model.py` loads `sensor_data.csv`, trains decision tree models, and prints the rules.

```powershell
python train_model.py
```

The script:
- loads the CSV dataset with `pandas`
- uses columns `soil`, `temp`, `humidity`, and `hour` as inputs
- trains separate decision tree classifiers for `pump`, `fans`, and `light`
- prints the decision rules for each model


---

## 🔧 Components and Connections

### Hardware Components
- **Arduino Uno** → Central microcontroller  
- **Sensors** → DHT22 (Temp/Humidity), Soil Moisture Sensor, LDR (Light)  
- **Actuators** → Cooling Fan, Peltier Module, LED Strips  
- **RTC Module** → Real‑time scheduling  
- **Power Supply** → 12V 20A with MOSFETs for safe switching  

---

### Block Diagram (ASCII Representation)

                +-------------------+
                |   Sensors Layer   |
                |-------------------|
                | DHT22  | Soil     |
                | LDR    | Moisture |
                +-------------------+
                         |
                         v
                +-------------------+
                |   Arduino Uno     |
                |-------------------|
                | Data Processing   |
                | Serial Comm       |
                +-------------------+
                         |
         ----------------|----------------
         |                               |
         v                               v
+----------------+              +----------------+
| Cooling Fan    |              | LED Strips     |
| + Peltier (PWM)|              | (RTC Control)  |
+----------------+              +----------------+
                         |
                         v
                +-------------------+
                |   Power Supply    |
                |  12V 20A + MOSFET |
                +-------------------+

---

### Component Table

| Component        | Function                                | Connection Pin (Arduino Uno) |
|------------------|-----------------------------------------|------------------------------|
| **DHT22 Sensor** | Measures temperature & humidity         | Digital Pin (e.g., D2)       |
| **Soil Moisture**| Detects soil water content              | Analog Pin (e.g., A0)        |
| **LDR Sensor**   | Monitors light intensity                | Analog Pin (e.g., A1)        |
| **Cooling Fan**  | Controls airflow for temperature        | Digital PWM Pin (via MOSFET) |
| **Peltier Module**| Provides active cooling/heating        | Digital PWM Pin (via MOSFET) |
| **LED Strips**   | Photoperiod lighting (RTC controlled)   | Digital Pin (e.g., D6)       |
| **RTC Module**   | Maintains accurate timing               | I2C Pins (SDA, SCL)          |
| **Power Supply** | 12V 20A with MOSFETs for safe switching | External + MOSFET interface  |

---

### Data Flow
- **Sensors → Arduino Uno** → Serial Communication → Python Logger  
- **Python Scripts** → CSV Logging + AI Analytics → Predictive Actuation  
- **Manual Override** → Dashboard interface for farmer control  

---

## Notes

- The model is trained on the existing data in `sensor_data.csv`; add more representative data if you want better behavior.
- If you want to persist the trained models instead of only printing the rules, you can extend `train_model.py` with `joblib` or `pickle`.
- `Project/Project.ino` appears to be Arduino firmware that may be generating the serial output used by `logger.py`.
