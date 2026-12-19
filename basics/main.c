#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	if (argc < 1) { // if no arg, error
		printf("Not enough args\n");
		return EXIT_FAILURE;
	}

	FILE *file_p = fopen(argv[1], "r"); // open path at arg
	if (file_p == NULL) {               // if no file, error
		printf("File cannot be opened. Does it exist?\n");
		return EXIT_FAILURE;
	}

	// read line by line
	int  line_w = 100;
	char line_b[line_w];
	int  line_num = 0;
	while (fgets(line_b, line_w, file_p) != NULL) {
		printf("line %d: %s", line_num, line_b);
		line_num++;
	}

	fclose(file_p);
	return EXIT_SUCCESS;
}
