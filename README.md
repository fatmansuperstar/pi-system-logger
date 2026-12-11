# Pi System Logger

## What It Is
This program takes the temperature reading of a Raspberry Pi 3 CPU every 5 seconds until stopped with Ctrl+C, timestamps it, and stores it in a CSV. It is written in C, and I built it to start learning C and embedded Linux for 
firmware work.

## Hardware and Software
- Raspberry Pi 3
- Raspberry Pi OS (64-bit)
- gcc compiler

## How to Build and Run
- Clone the repo from GitHub. The command is `git clone` followed by https://github.com/fatmansuperstar/pi-system-logger
- Go into the folder with `cd pi-system-logger`
- Compile it with `gcc temp.c -o temp`
- Run it with `./temp`
- Stop it with Ctrl+C

## Output
The timestamped temperature readings are saved to `temps.csv` in the folder you run the program from. Each run adds to the end of the file, and the header line is only 
written when the file is new. Each row contains a timestamp in year-month-day 24-hour format, and the CPU temperature in degrees Celsius. 

```
Timestamp,Temperature_C
2026-12-11 08:36:55,46.16
2026-12-11 08:37:00,47.24
2026-12-11 08:37:05,45.62
2026-12-11 08:37:10,46.16
2026-12-11 08:37:15,46.70
```

## How It Works
### Functions

`read_temp`: Opens the Pi's CPU temperature file in a read-only mode and prints an error message if there is an issue opening or finding the file. -1000 is returned if the file can't be opened, and -2000 is for a bad read. It reads the temperature in millidegrees, and then converts it to degrees and returns the temperature as a double.

`create_timestamp`: Gets the time in UNIX time and then converts it to the local 24-hour date and time. It then uses `strftime()` to format it to the timestamp string that is printed to the file. 

`log_write`: Prints the timestamp created in `create_timestamp` and the temperature read in `read_temp` to the file and then flushes it.

`main`: Starts by opening `temps.csv` in append mode so that timestamps that are already written are not deleted. It checks to see if `temps.csv` contains data, or if it is just now being created. If it has no data, the header is printed. It then enters an infinite loop utilizing `read_temp`, `create_timestamp`, and `log_write` in that order. If it receives a value below -999, the program is stopped as it indicates an issue with what is being read. The timestamps are also printed to the console. `sleep(5)` is used to wait 5 seconds before running the loop again, essentially taking a temperature reading and timestamping it to `temps.csv` every 5 seconds.

### Design Choices
- Append mode is used for opening `temps.csv` so that data that is already written to the file is not deleted, and adds new data to the next row.
- `fseek()` and `ftell()` are used before entering the loop to do the check to see if the file is empty and a header needs to be added to the top. `fseek()` moves the cursor to the end of the file and `ftell()` returns how many bytes are before it. A return of 0 indicates that the file is empty and the header should be printed.
- `fflush` ensures that the timestamp and temperature gets pushed and written right away to `temps.csv` rather than sitting in a buffer. Because the program never reaches `fclose()` due to it being an infinite loop, without flushing all of the rows in the buffer would be discarded upon exiting the program.
- `fscanf()` is utilized to ensure that a correct single temperature reading is read before writing to `temps.csv`. It returns how many values were read and stored, so in this case, the returned value should be 1. If the returned value is not 1, we know that an incorrect reading was recorded and it prints an error with the value of -2000.
```c
temp_reading = fscanf(fptr, "%d", &temp);

	if (temp_reading != 1 ){
		fprintf(stderr, "Incorrect temperature reading found\n");
		fclose(fptr);
		return -2000;
	}
```
- Every `TIMESTAMP_SIZE` is swapped with the integer value `30` before compiling using `#define` at the top of the program. This gives the array a fixed size at compile time and avoids a variable-length array, which embedded coding standards discourage.

## What I Learned / Next Steps

This project taught me some of the fundamentals of C programming as well as gave me experience and practice working in a command line. I learned about file pointers (`FILE *`), and how they are utilized to act as a handle that tracks an open file, as you can not use the file directly. I also learned that unlike other languages, C does not "throw" errors and that I must construct my code in a way that prints errors that can be used for debugging. I also learned how to utilize Git and GitHub from a command line. My next step is to utilize an INA219 with the Pi to learn I2C, and then move to a microcontroller and rebuild the logger in bare-metal C.