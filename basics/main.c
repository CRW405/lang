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

	Source src;
	if (!read_file(argv[1], &src)) {
		return EXIT_FAILURE;
	}

	// for (size_t i = 0; i < src.size; i++) {
	// 	putc(src.data[i], stdout);
	// }

	Lexer  lex = lexer(src.data, src.size);
	Lexeme cur_lex;
	while (true) {
		cur_lex = next_lexeme(&lex);
		if (cur_lex.token == TOK_EOF) {
			break;
		}
		printf("%.*s | %s\n",
		       (int)cur_lex.length,
		       src.data + cur_lex.pos,
		       token_name(cur_lex.token));
	}

	free(src.data);
	return EXIT_SUCCESS;
}
