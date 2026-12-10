#include <stdio.h>
#include <time.h>
#include <unistd.h>
#define TIMESTAMP_SIZE 30 //used to pass the size of the timestamp array

double read_temp(void){
	FILE *fptr = fopen("/sys/class/thermal/thermal_zone0/temp", "r");

	//Prints an error if the file can not be opened or found
	if (fptr == NULL) {
		perror("Error opening file");
		return -1000;
	}

	//initializes a variable to hold the temperature  - temp is in millidegrees celsius
	int temp;
	int temp_reading;

	//stores the temperature reading inside temp
	temp_reading = fscanf(fptr, "%d", &temp);

	if (temp_reading != 1 ){
		fprintf(stderr, "Incorrect temperature reading found\n");
		fclose(fptr);
		return -2000;
	}

	//converts the millidegrees celsius to degrees celsius and stores as a double
	double temp_double = temp/1000.0;

	fclose(fptr);

	return temp_double;

}

void create_timestamp(char timestamp[], int size){

	time_t now;
	struct tm *local_time;

	//gets the current time and stores it in the variable now - time is the seconds since Jan 1, 1970 (Unix time)
	time(&now);

	//Converts the Unix time to local time and stores it in local_time variable
	local_time = localtime(&now);

	//Formats the timestamp to include the date and 24 hour time
	strftime(timestamp, size, "%F %T", local_time);


}

//writes one row to the CSV and the flushes it
void log_write(FILE *log, char *timestamp, double temperature){
	fprintf(log, "%s,%.2f\n", timestamp, temperature);
	fflush(log);
}

int main(){
	char timestamp[TIMESTAMP_SIZE];
	FILE *csv = fopen("temps.csv", "a"); //Opening in append mode so that data can is added to it, not replaced
	if (csv == NULL){
		perror("Error opening file");
		return 1;
	}

	//Writes a header to the CSV only if it does not already have data in it
	fseek(csv, 0, SEEK_END);
	long file_length = ftell(csv);
	if (file_length == 0){
		fprintf(csv, "%s,%s\n", "Timestamp", "Temperature_C");
	}

	//infinite loop until user exits or the device is powered off
	while (1){

		double temperature = read_temp();

		if (temperature < -999){
			fclose(csv);
			return 1;
		}

		create_timestamp(timestamp, TIMESTAMP_SIZE);

		printf("%s %.2f° Celsius\n", timestamp, temperature);

		log_write(csv, timestamp, temperature);

		//waits 5 seconds before running loop again
		sleep(5);

	}

	fclose(csv);
	return 0;

}
