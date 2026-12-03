#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main(){

	char timestamp[30];
	time_t now;
	struct tm *local_time;

	for (int i = 0; i < 10; i++){

		FILE *fptr = fopen("/sys/class/thermal/thermal_zone0/temp", "r");

		//Prints an error if the file can not be opened or found
        	if (fptr == NULL) {
                	perror("Error opening file");
                	return 1;
        	}

		//initilizes a variable to hold the temperature  - temp is in millidegrees celsius
        	int temp;

		//stores the temperature reading inside temp
        	fscanf(fptr, "%d", &temp);

		//converts the millidegress cecsius to degrees celsius and stores as a double
        	double temp_double = temp/1000.0;

		fclose(fptr);

		//gets the current time and stores it in the variable now - time is the seconds since Jan 1, 1970 (Unix time)
		time(&now);

		//Converts the Unix time to local time and stores it in local_time variable
		local_time = localtime(&now);

		//Formats the timestamp to include the date and 12 hour time
		strftime(timestamp, sizeof(timestamp), "%x - %r: ", local_time);

		//Prints the temperature at the current timestamp
		printf("%s Temperature: %.2f C\n", timestamp, temp_double);

		//waits two seconds before running loop again
		sleep(2);

	}

	return 0;

}
