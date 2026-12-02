#include <stdio.h>

int main(){
	FILE *fptr = fopen("/sys/class/thermal/thermal_zone0/temp", "r");

	if (fptr == NULL) {
		perror("Error opening file");
		return 1;
	}

	int temp;

	fscanf(fptr, "%d", &temp);

	fclose(fptr);

	double temp_double = temp/1000.0;

	printf("Temperature: %.2f \n", temp_double);

	return 0;

}
