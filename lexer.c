/**
 * LEXER CODE DOCUMENTATION
 * 
 * 1. New token definition:
 *    The TOKEN_HEX type is utilized here to return valid hexadecimal tokens
 *    identified by the DFA.
 * 
 * 2. DFA modifications:
 *    Implemented the STATE_ZERO, STATE_HEX_PREFIX, and STATE_HEX states in the
 *    switch statement of getNextToken(). This handles the `0` -> `x` -> `HexDigits`
 *    path.
 * 
 * 3. Transition table updates:
 *    The character-by-character scanning process reflects the updated transition
 *    table. E.g., from STATE_ZERO, an 'x' sets the state to STATE_HEX_PREFIX.
 * 
 * 4. Changes made to the lexer:
 *    - Added isHexDigit() function.
 *    - Updated getNextToken() to correctly differentiate between integers (e.g., 123) 
 *      and hex strings (e.g., 0x123). 
 *    - Handled invalid cases like 0x, 0xG1, 0xZ9 by routing them to STATE_ERROR
 *      for robust error recovery.
 */

#include "lexer.h"
#include <string.h>

/**
 * Checks if a character is a letter (A-Z, a-z).
 */
int isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/**
 * Checks if a character is a decimal digit (0-9).
 */
int isDigit(char c) {
    return (c >= '0' && c <= '9');
}

/**
 * Checks if a character is a hexadecimal digit (0-9, A-F, a-f).
 */
int isHexDigit(char c) {
    return isDigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

/**
 * Checks if a character is a valid starting character for an operator.
 */
int isOperator(char c) {
    char ops[] = "+-*/<>=!%&|";
    for (int i = 0; ops[i] != '\0'; i++) {
        if (c == ops[i]) return 1;
    }
    return 0;
}

/**
 * Checks if a character is a valid delimiter.
 */
int isDelimiter(char c) {
    if (c == '(' || c == ')' || c == '{' || c == '}' || 
        c == '[' || c == ']' || c == ',' || c == ';') {
        return 1;
    }
    return 0;
}

/**
 * Checks if a character is whitespace (space, tab, newline, carriage return).
 */
int isWhitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

/**
 * Formats and prints a token based on its type.
 */
void printToken(Token t) {
    switch (t.type) {
        case TOKEN_IDENTIFIER:
            printf("IDENTIFIER(%s)\n", t.lexeme);
            break;
        case TOKEN_INTEGER:
            printf("INTEGER(%s)\n", t.lexeme);
            break;
        case TOKEN_HEX:
            printf("HEX(%s)\n", t.lexeme);
            break;
        case TOKEN_OPERATOR:
            printf("OPERATOR(%s)\n", t.lexeme);
            break;
        case TOKEN_DELIMITER:
            printf("DELIMITER(%s)\n", t.lexeme);
            break;
        case TOKEN_ERROR:
            printf("LEXICAL_ERROR(%s)\n", t.lexeme);
            break;
        case TOKEN_EOF:
            break;
    }
}

/**
 * The core lexer function that implements the DFA.
 * Scans the input string character by character and constructs a single token.
 * Uses the longest-match rule for error recovery.
 */
Token getNextToken(const char **input) {
    Token token;
    token.type = TOKEN_EOF;
    token.lexeme[0] = '\0';
    
    // Skip whitespace
    while (isWhitespace(**input)) {
        (*input)++;
    }

    if (**input == '\0') {
        return token;
    }

    DfaState state = STATE_START;
    int lexemeIdx = 0;
    
    while (1) {
        char c = **input;
        
        // Prevent buffer overflow (leave space for null terminator)
        if (lexemeIdx >= 254) {
            token.type = TOKEN_ERROR;
            token.lexeme[lexemeIdx] = '\0';
            return token;
        }

        switch (state) {
            case STATE_START:
                if (c == '\0') {
                    token.type = TOKEN_EOF;
                    return token;
                } else if (isLetter(c) || c == '_') {
                    state = STATE_IDENTIFIER;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (c == '0') {
                    state = STATE_ZERO;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isDigit(c)) {
                    state = STATE_INTEGER;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isOperator(c)) {
                    state = STATE_OPERATOR;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isDelimiter(c)) {
                    token.type = TOKEN_DELIMITER;
                    token.lexeme[lexemeIdx++] = c;
                    token.lexeme[lexemeIdx] = '\0';
                    (*input)++;
                    return token;
                } else {
                    // Unknown symbol at start
                    state = STATE_ERROR;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                }
                break;

            case STATE_IDENTIFIER:
                if (isLetter(c) || isDigit(c) || c == '_') {
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else {
                    token.type = TOKEN_IDENTIFIER;
                    token.lexeme[lexemeIdx] = '\0';
                    return token;
                }
                break;

            case STATE_INTEGER:
                if (isDigit(c)) {
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isLetter(c) || c == '_') {
                    // Invalid sequence starting with integer (e.g. 123a)
                    state = STATE_ERROR;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else {
                    token.type = TOKEN_INTEGER;
                    token.lexeme[lexemeIdx] = '\0';
                    return token;
                }
                break;

            case STATE_ZERO:
                if (c == 'x' || c == 'X') {
                    state = STATE_HEX_PREFIX;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isDigit(c)) {
                    // Continuing as decimal integer
                    state = STATE_INTEGER;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isLetter(c) || c == '_') {
                    // Invalid sequence
                    state = STATE_ERROR;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else {
                    token.type = TOKEN_INTEGER;
                    token.lexeme[lexemeIdx] = '\0';
                    return token;
                }
                break;

            case STATE_HEX_PREFIX:
                if (isHexDigit(c)) {
                    state = STATE_HEX;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isLetter(c) || isDigit(c) || c == '_') {
                    // Malformed hex starts correctly but has invalid alphanumeric characters (e.g. 0xG1)
                    state = STATE_ERROR;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else {
                    // e.g., 0x followed by space, operator, or delimiter. 
                    // Emits '0x' as LEXICAL_ERROR and does NOT consume 'c'
                    token.type = TOKEN_ERROR;
                    token.lexeme[lexemeIdx] = '\0';
                    return token;
                }
                break;

            case STATE_HEX:
                if (isHexDigit(c)) {
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else if (isLetter(c) || c == '_') {
                    // Invalid hex (e.g. 0x1G)
                    state = STATE_ERROR;
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else {
                    token.type = TOKEN_HEX;
                    token.lexeme[lexemeIdx] = '\0';
                    return token;
                }
                break;

            case STATE_OPERATOR:
                // Check if it's a valid two-character operator
                if (c != '\0') {
                    char prev = token.lexeme[lexemeIdx - 1];
                    int isTwoChar = 0;
                    if ((prev == '=' && c == '=') ||
                        (prev == '!' && c == '=') ||
                        (prev == '<' && c == '=') ||
                        (prev == '>' && c == '=') ||
                        (prev == '&' && c == '&') ||
                        (prev == '|' && c == '|')) {
                        isTwoChar = 1;
                    }
                    if (isTwoChar) {
                        token.lexeme[lexemeIdx++] = c;
                        (*input)++;
                    }
                }
                token.type = TOKEN_OPERATOR;
                token.lexeme[lexemeIdx] = '\0';
                return token;

            case STATE_ERROR:
                // Longest-match error recovery: absorb until whitespace, operator, or delimiter 
                // to consume the full invalid lexeme.
                if (c != '\0' && !isWhitespace(c) && !isOperator(c) && !isDelimiter(c)) {
                    token.lexeme[lexemeIdx++] = c;
                    (*input)++;
                } else {
                    token.type = TOKEN_ERROR;
                    token.lexeme[lexemeIdx] = '\0';
                    return token;
                }
                break;
        }
    }
}

/**
 * Helper function that iterates through an input string 
 * and extracts all tokens until EOF is reached.
 */
void lexer(const char *input) {
    const char *ptr = input;
    while (1) {
        Token t = getNextToken(&ptr);
        if (t.type == TOKEN_EOF) {
            break;
        }
        printToken(t);
    }
}
