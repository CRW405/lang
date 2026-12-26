#ifndef FILE_H
#define FILE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	char  *data; // null-terminated file contents
	size_t size; // number of bytes, excluding the terminator
} Source;

// Read the whole file at path into source. On failure, prints an error to
// stderr and leaves source zeroed.
bool read_file(const char *path, Source *source);

bool read_file(const char *path, Source *source) {
	*source      = (Source){ 0 };
	FILE *file_p = fopen(path, "rb");
	if (!file_p) {
		perror(path);
		return false;
	}

	if (fseek(file_p, 0, SEEK_END) != 0) {
		perror("fseek");
		fclose(file_p);
		return false;
	}

	long end = ftell(file_p);
	if (end < 0) {
		perror("ftell");
		fclose(file_p);
		return false;
	}
	rewind(file_p);

	size_t file_s = (size_t)end;
	char  *data_p = malloc(file_s + 1); // +1 for null terminator
	if (!data_p) {
		perror("malloc");
		fclose(file_p);
		return false;
	}

	size_t read_s = fread(data_p, 1, file_s, file_p);
	if (read_s != file_s) {
		perror("fread");
		free(data_p);
		fclose(file_p);
		return false;
	}
	data_p[read_s] = '\0';
	fclose(file_p);

	source->data = data_p;
	source->size = read_s;
	return true;
}

#endif // !FILE_H
