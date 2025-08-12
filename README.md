# WateringPlantArduino
WateringPlant code for KZ-0069 Plant Watering Kit 
https://docs.52pi.com/md/kz-0069/package_includes/

This is an adapted version from the demo codes in the official documentation.

With this code, the watering kit:
1. Start the Display with a message and turns off.
2. Waits for an ON signal from the remote to turn on the display and show Temperature and Humidity of all sensors.
3. At the second ON signal turns on all pumps
4. When OFF signal is received turns off display and pumps.
Checks at every loop the humidity, if its value is larger than 500 (dry), turns on the corresponding pump for 30s. This check is off during the next two hours.
