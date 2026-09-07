# ESP32 Weather Station

A weather monitoring and visualization system built around an ESP32.

The project measures environmental data using a DHT22 sensor, displays live measurements and graphs on an ILI9341 TFT display, and sends measurements to a Python program over serial for logging and historical visualization.

<img width="4000" height="3000" alt="PXL_20260907_161230441 MP" src="https://github.com/user-attachments/assets/70c80969-6ee0-4c17-8764-2721c6377118" />

## Features

* Temperature and humidity measurement
* Real-time TFT visualization
* Live temperature and humidity graphs
* Serial communication between ESP32 and PC
* Python-based data collection
* SQLite data storage
* Historical data visualization with Matplotlib

## Hardware

* ESP32
* DHT22 temperature and humidity sensor
* ILI9341 2.8" TFT display

## Software

### ESP32

* C++
* Arduino framework
* Adafruit GFX
* Adafruit ILI9341
* DHT sensor library

### PC

* Python
* PySerial
* SQLite
* NumPy
* Matplotlib

## System Architecture

```text
DHT22 Sensor
     │
     ▼
   ESP32
     │
     ├────────► ILI9341 TFT
     │           Live graph
     │
     ▼
USB Serial
     │
     ▼
  Python
     │
     ├────────► SQLite database
     │
     └────────► Matplotlib visualization
```

## Project Structure

```text
esp32-weather-station/
├── esp32/
│   └── weather_station.ino
├── python/
│   └── weather_station.py
├── images/
├── README.md
├── requirements.txt
└── .gitignore
```

## Running the Python Program

Create a virtual environment:

```bash
python -m venv .venv
```

Activate it:

```bash
source .venv/bin/activate
```

Install the required packages:

```bash
pip install -r requirements.txt
```

Then run:

```bash
python python/weather_station.py
```

## What I Learned

This project was built to explore the connection between embedded hardware and software.

Some of the main concepts I practiced were:

* Reading sensor data with a microcontroller
* Embedded C++
* SPI communication
* Real-time graphics on a TFT display
* Serial communication between an ESP32 and Linux computer
* Processing sensor data using Python
* Storing time-series measurements using SQLite
* Visualizing historical data with Matplotlib
* Debugging hardware and software as one connected system

## Future Improvements

Possible future additions include:

* Atmospheric pressure sensing
* Improved graph scaling
* Longer-term environmental data analysis
* Wireless data transmission over Wi-Fi
* Web-based dashboard
* Additional environmental sensors
