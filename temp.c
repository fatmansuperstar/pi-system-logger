#include <stdio.h>
#include <time.h>
#include <unistd.h>

double read_temp(void){
	FILE *fptr = fopen("/sys/class/thermal/thermal_zone0/temp", "r");

	//Prints an error if the file can not be opened or found
	if (fptr == NULL) {
		perror("Error opening file");
		return -1000;
	}

	//initializes a variable to hold the temperature  - temp is in millidegrees celsius
	int temp;

	//stores the temperature reading inside temp
	fscanf(fptr, "%d", &temp);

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

	//Formats the timestamp to include the date and 12 hour time
	strftime(timestamp, size, "%F %T", local_time);


}

void log_write(FILE *log, char *timestamp, double temperature){
	fprintf(log, "%s,%.2f\n", timestamp, temperature);
	fflush(log);
}

int main(){

	int size = 30;
	char timestamp[size];
	FILE *csv = fopen("temps.csv", "a");
	if (csv == NULL){
		perror("Error opening file");
		return 1;
	}

	fseek(csv, 0, SEEK_END);
	long file_length = ftell(csv);
	if (file_length == 0){
		fprintf(csv, "%s,%s\n", "Timestamp", "Temperature_C");
	}

	for (int i = 0; i < 10; i++){

		double temperature = read_temp();

		if (temperature < -999){
			return 1;
			fclose(csv);
		}

		create_timestamp(timestamp, size);

		printf("%s %.2f° Celsius\n", timestamp, temperature);

		log_write(csv, timestamp, temperature);

		//waits two seconds before running loop again
		sleep(2);

	}

	fclose(csv);
	return 0;

}
