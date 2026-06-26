import sys

def isLetter(c):
    return ('a' <= c <= 'z') or ('A' <= c <= 'Z')

def isDigit(c):
    return '0' <= c <= '9'

def isHexDigit(c):
    return isDigit(c) or ('a' <= c <= 'f') or ('A' <= c <= 'F')

def isOperator(c):
    return c in "+-*/<>=!%&|"

def isDelimiter(c):
    return c in "(){}[]comma;,"

def isWhitespace(c):
    return c in " \t\n\r"

def getNextToken(input_str, idx):
    while idx < len(input_str) and isWhitespace(input_str[idx]):
        idx += 1
    
    if idx >= len(input_str):
        return None, idx
        
    state = "STATE_START"
    lexeme = ""
    
    while True:
        c = input_str[idx] if idx < len(input_str) else '\0'
        
        if state == "STATE_START":
            if c == '\0':
                return None, idx
            elif isLetter(c) or c == '_':
                state = "STATE_IDENTIFIER"
                lexeme += c
                idx += 1
            elif c == '0':
                state = "STATE_ZERO"
                lexeme += c
                idx += 1
            elif isDigit(c):
                state = "STATE_INTEGER"
                lexeme += c
                idx += 1
            elif isOperator(c):
                state = "STATE_OPERATOR"
                lexeme += c
                idx += 1
            elif isDelimiter(c):
                lexeme += c
                idx += 1
                return ("DELIMITER", lexeme), idx
            else:
                state = "STATE_ERROR"
                lexeme += c
                idx += 1
        
        elif state == "STATE_IDENTIFIER":
            if isLetter(c) or isDigit(c) or c == '_':
                lexeme += c
                idx += 1
            else:
                return ("IDENTIFIER", lexeme), idx
                
        elif state == "STATE_INTEGER":
            if isDigit(c):
                lexeme += c
                idx += 1
            elif isLetter(c) or c == '_':
                state = "STATE_ERROR"
                lexeme += c
                idx += 1
            else:
                return ("INTEGER", lexeme), idx
                
        elif state == "STATE_ZERO":
            if c == 'x' or c == 'X':
                state = "STATE_HEX_PREFIX"
                lexeme += c
                idx += 1
            elif isDigit(c):
                state = "STATE_INTEGER"
                lexeme += c
                idx += 1
            elif isLetter(c) or c == '_':
                state = "STATE_ERROR"
                lexeme += c
                idx += 1
            else:
                return ("INTEGER", lexeme), idx
                
        elif state == "STATE_HEX_PREFIX":
            if isHexDigit(c):
                state = "STATE_HEX"
                lexeme += c
                idx += 1
            elif isLetter(c) or isDigit(c) or c == '_':
                state = "STATE_ERROR"
                lexeme += c
                idx += 1
            else:
                return ("LEXICAL_ERROR", lexeme), idx
                
        elif state == "STATE_HEX":
            if isHexDigit(c):
                lexeme += c
                idx += 1
            elif isLetter(c) or c == '_':
                state = "STATE_ERROR"
                lexeme += c
                idx += 1
            else:
                return ("HEX", lexeme), idx
                
        elif state == "STATE_OPERATOR":
            if c != '\0':
                prev = lexeme[-1]
                isTwoChar = False
                if ((prev == '=' and c == '=') or
                    (prev == '!' and c == '=') or
                    (prev == '<' and c == '=') or
                    (prev == '>' and c == '=') or
                    (prev == '&' and c == '&') or
                    (prev == '|' and c == '|')):
                    isTwoChar = True
                if isTwoChar:
                    lexeme += c
                    idx += 1
            return ("OPERATOR", lexeme), idx
            
        elif state == "STATE_ERROR":
            if c != '\0' and not isWhitespace(c) and not isOperator(c) and not isDelimiter(c):
                lexeme += c
                idx += 1
            else:
                return ("LEXICAL_ERROR", lexeme), idx

def lexer(line):
    idx = 0
    while True:
        token, idx = getNextToken(line, idx)
        if token is None:
            break
        print(f"{token[0]}({token[1]})")

with open("input.txt", "r") as f:
    lines = f.readlines()

with open("output.txt", "w") as f:
    sys.stdout = f
    print("=== Lexical Analyzer Output ===\n")
    caseNum = 1
    for line in lines:
        stripped_line = line.strip()
        if not stripped_line: continue
        print(f"Test Case {caseNum}:")
        print(f"Input: {stripped_line}")
        print("Output:")
        lexer(stripped_line)
        print("----------------------------------------")
        caseNum += 1
