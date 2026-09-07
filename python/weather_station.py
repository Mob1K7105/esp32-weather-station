import serial as serial
import time
import sqlite3
from datetime import datetime
import numpy as np
import matplotlib.pyplot as plt

esp32 = serial.Serial(port='/dev/ttyUSB0', baudrate=115200, timeout=.1)
time.sleep(2)
esp32.reset_input_buffer()
print("Bytes waiting:", esp32.in_waiting)

def write_read(x):
    esp32.write(bytes(x,   'utf-8'))
    time.sleep(0.05)
    data = esp32.readline()
    return data

def not_main():
    while True:
        num = input("Enter a number: ")
        value   = write_read(num)
        print(value)

def read_data():
    raw_data = esp32.readline()
    if not raw_data:
        return None
    
    return raw_data.decode('utf-8', errors='ignore')

def pass_values(x, y, z):
    connect = sqlite3.connect("temperature.db")
    cursor = connect.cursor()

    cursor.execute(""" CREATE TABLE IF NOT EXISTS log (
    time STR,
    humidity FLOAT,
    celsius FLOAT,
    fahrenheit FLOAT
    );
    """)

    connect.commit()

    time = datetime.now()

    if x and y and z:

        cursor.execute(""" INSERT INTO log (time, humidity, celsius, fahrenheit) 
        VALUES (?, ?, ?, ?)
        """, (time, x, y, z))

        connect.commit()
        connect.close()

def liveplot(y):
    connect = sqlite3.connect("temperature.db")
    cursor = connect.cursor()

    cursor.execute(""" SELECT * FROM log; """)
    rows = cursor.fetchall()
    connect.close()

    times = [datetime.strptime(row[0], '%Y-%m-%d %H:%M:%S.%f') for row in rows]
    humidity = [row[1] for row in rows]
    celsius = [row[2] for row in rows]
    fahrenheit = [row[3] for row in rows]

    plt.ion()

    thisdict = {1: humidity, 2: celsius, 3: fahrenheit}

    fig, ax = plt.subplots()
    line, = ax.plot(times, thisdict[y])

    start = time.time()
    while True:
        data = read_data()

        if not data:
            continue

        parts = data.split()

        if len(parts) <= 3:
            continue

        hum = float(parts[0])
        cel = float(parts[1])
        fah = float(parts[2])
        millis = float(parts[3])
        print(f'PM | {datetime.now()} | {hum} % | {cel} c | {fah} f | Elapse: {millis} ms')

        appenddict = {1: hum, 2: cel, 3: fah}

        pass_values(hum, cel, fah)

        times.append(datetime.now())
        thisdict[y].append(appenddict[y])

        line.set_data(times, thisdict[y])

        xaxisdict = {1: 'Humidity (%)', 2: 'Temperature (℃)', 3: 'Temperature (°F)'}

        ax.set(xlabel='Time', ylabel=xaxisdict[y])
        #ax.grid()

        ax.relim()
        ax.autoscale_view()
        plt.show()   

        plt.pause(0.05)

    

    

def plot(y):  
    connect = sqlite3.connect("temperature.db")
    cursor = connect.cursor()

    cursor.execute(""" SELECT * FROM log; """)
    rows = cursor.fetchall()
    connect.close()

    time = np.array([datetime.strptime(row[0], '%Y-%m-%d %H:%M:%S.%f') for row in rows])
    humidity = [row[1] for row in rows]
    celsius = [row[2] for row in rows]
    fahrenheit = [row[3] for row in rows]

    thisdict = {1: humidity, 2: celsius, 3: fahrenheit}

    fig, ax = plt.subplots()
    ax.plot(time, thisdict[y])

    xaxisdict = {1: 'Humidity (%)', 2: 'Temperature (℃)', 3: 'Temperature (°F)'}

    ax.set(xlabel='Time', ylabel=xaxisdict[y])
    ax.grid()

    plt.show()   


def main():
    a = int(input('1) Log 2) Plot 3) See data 4) Live plot\n'))

    if a == 1:
        while True:
            time.sleep(0)
            data = read_data()
            if data:
                parts = data.split()
                if parts:
                    hum = float(parts[0])
                    celsius = float(parts[1])
                    fahrenheit = float(parts[2])
                    print(f'{datetime.now()} | {hum} % | {celsius} c | {fahrenheit} f')

                    pass_values(hum, celsius, fahrenheit)
                    
    elif a == 2:
        a = int(input("Which one do you wanna plot? \n1) Humidity \n2) Celsius \n3) Fahrenheit \n"))
        plot(a)
    elif a == 3:
        while True:
            data = read_data()
            if data:
                parts = data.split()
                if parts:
                    hum = parts[0]
                    celsius = parts[1]
                    fahrenheit = parts[2]
                    

    elif a == 4:
        a = int(input("Which one do you wanna plot? \n1) Humidity \n2) Celsius \n3) Fahrenheit \n"))
        liveplot(a)
    else:
        print('Please input a valid option')
        main()


main()