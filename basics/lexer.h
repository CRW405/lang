#ifndef LEXER_H
#define LEXER_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

typedef enum Token_kind {
	TOK_EOF,
	TOK_ERR,
	TOK_EOS,
	TOK_INT,
	TOK_ID,
	TOK_RET,
} Token_kind;

typedef struct Lexeme {
	Token_kind token;
	size_t     length;
	size_t     pos;
	size_t     line;
	size_t     col;
} Lexeme;

typedef struct Lexer {
	const char  *src;
	const size_t size;
	size_t       pos;
	size_t       line;
	size_t       col;
} Lexer;

const char *token_name(Token_kind t) {
	switch (t) {
	case TOK_EOF:
		return "End Of File Token";
	case TOK_ERR:
		return "Error Token";
	case TOK_EOS:
		return "End Of Statement Token";
	case TOK_INT:
		return "Integer Token";
	case TOK_ID:
		return "Identifier Token";
	case TOK_RET:
		return "Return Token";
	default:
		return "Unknown Token";
	}
}

Lexeme lexeme(Token_kind token, size_t length, size_t pos, size_t line, size_t col) {
	return (Lexeme){
		token,
		length,
		pos,
		line,
		col
	};
}

Lexer lexer(const char *src, size_t size) {
	return (Lexer){
		src,
		size,
		0,
		1,
		1
	};
}

bool at_end(const Lexer *l) {
	return l->pos >= l->size;
}

char peek(const Lexer *l) {
	return at_end(l) ? '\0' : l->src[l->pos];
}

char advance(Lexer *l) {
	char next_c = peek(l);

	switch (next_c) {
	case '\n':
		l->line += 1;
		l->col = 1;
		break;
	default:
		l->col += 1;
	}
	l->pos += 1;

	return next_c;
}

bool is_whitespace(char c) {
	return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool is_digit(char c) {
	return c >= '0' && c <= '9';
}

bool is_alpha(char c) {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_');
}

Lexeme next_lexeme(Lexer *l) {
	while (!at_end(l)) {

		while (is_whitespace(peek(l))) {
			advance(l);
			continue;
		}
		if (at_end(l)) {
			break;
		}

		size_t start_pos  = l->pos;
		size_t start_line = l->line;
		size_t start_col  = l->col;

		char c = advance(l);

		if (is_alpha(c)) {
			while (!at_end(l) && (is_alpha(peek(l)) || is_digit(peek(l)))) {
				advance(l);
			}
			size_t len = l->pos - start_pos;
			if (len == 6 && memcmp(l->src + start_pos, "return", 6) == 0) {
				return lexeme(TOK_RET, len, start_pos, start_line, start_col);
			}
			return lexeme(TOK_ID, len, start_pos, start_line, start_col);
		}

		if (is_digit(c)) {
			while (!at_end(l) && is_digit(peek(l))) {
				advance(l);
			}
			if (!at_end(l) && is_alpha(peek(l))) {
				while (!at_end(l) && (is_alpha(peek(l)) || is_digit(peek(l)))) {
					advance(l);
				}
				return lexeme(TOK_ERR, l->pos - start_pos, start_pos, start_line, start_col);
			}
			return lexeme(TOK_INT, l->pos - start_pos, start_pos, start_line, start_col);
		}

		if (c == ';') {
			return lexeme(TOK_EOS, 1, start_pos, start_line, start_col);
		}

		return lexeme(TOK_ERR, 1, start_pos, start_line, start_col);
	}
	return lexeme(TOK_EOF, 0, l->pos, l->line, l->col);
}

#endif // !LEXER_H
