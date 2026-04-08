import serial, csv, time

ser = serial.Serial('COM5', 9600)  # your correct port
time.sleep(2)

with open('sensor_data.csv', 'a', newline='') as f:
    writer = csv.writer(f)
    # Write header only if file is empty
    if f.tell() == 0:
        writer.writerow(['soil','temp','humidity','hour','pump','fans','light'])

    while True:
        line = ser.readline().decode().strip()
        if line and line.count(",") == 6:  # ensure 7 values
            values = line.split(',')
            writer.writerow(values)
            f.flush()   # <-- forces immediate write
            print("Logged:", values)