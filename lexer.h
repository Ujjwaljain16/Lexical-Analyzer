/**
 * LEXER CODE DOCUMENTATION
 * 
 * 1. New token definition:
 *    Added TOKEN_HEX to the TokenType enum to represent valid hexadecimal 
 *    constants (e.g., 0x1A, 0xFF).
 * 
 * 2. DFA modifications:
 *    Added specific states (STATE_ZERO, STATE_HEX_PREFIX, STATE_HEX) to the 
 *    DfaState enum. These states branch off from STATE_START when a '0' is 
 *    encountered, and then specifically check for 'x' or 'X' to enter hex parsing.
 * 
 * 3. Transition table updates:
 *    The state machine transitions were updated so that:
 *    - STATE_START + '0' -> STATE_ZERO
 *    - STATE_ZERO + 'x' or 'X' -> STATE_HEX_PREFIX
 *    - STATE_HEX_PREFIX + HexDigit -> STATE_HEX
 *    - STATE_HEX + HexDigit -> STATE_HEX
 * 
 * 4. Changes made to the lexer:
 *    Integrated a longest-match error recovery strategy inside getNextToken().
 *    If an invalid hex format is detected (like 0xG1), the lexer enters 
 *    STATE_ERROR and absorbs the rest of the alphanumeric characters. 
 *    This ensures that 0xG1 is reported as a single LEXICAL_ERROR rather 
 *    than multiple errors. Added helper isHexDigit() to validate hex characters.
 */

#ifndef LEXER_H
#define LEXER_H

/**
 * Token Types
 * Represents the different categories of tokens the lexer can recognize.
 */
typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_INTEGER,
    TOKEN_HEX,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_ERROR,
    TOKEN_EOF
} TokenType;

/**
 * Token Structure
 * Holds the type of the token and its corresponding lexeme string.
 */
typedef struct {
    TokenType type;
    char lexeme[256];
} Token;

/**
 * DFA States
 * Represents the states of the Deterministic Finite Automaton.
 */
typedef enum {
    STATE_START,
    STATE_IDENTIFIER,
    STATE_INTEGER,
    STATE_ZERO,
    STATE_HEX_PREFIX,
    STATE_HEX,
    STATE_OPERATOR,
    STATE_ERROR
} DfaState;

/* Utility Function Prototypes */
int isLetter(char c);
int isDigit(char c);
int isHexDigit(char c);
int isOperator(char c);
int isDelimiter(char c);
int isWhitespace(char c);

/* Lexer Function Prototypes */
Token getNextToken(const char **input);
void printToken(Token t);
void lexer(const char *input);

#endif // LEXER_H
