#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "file.h"
#include "lexer.h"

int main(int argc, char *argv[]) {
	if (argc < 2) { // no file argument
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		return EXIT_FAILURE;
	}

	Source source;
	if (!read_file(argv[1], &source)) {
		return EXIT_FAILURE;
	}

	for (size_t i = 0; i < source.size; i++) {
		putc(source.data[i], stdout);
	}

	free(source.data);
	return EXIT_SUCCESS;
}
