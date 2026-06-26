#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

#define MAX_LINE_LEN 1024

int main(int argc, char *argv[]) {
    FILE *fp;
    
    // Default to reading from input.txt if no file is provided
    const char *filename = (argc > 1) ? argv[1] : "input.txt";
    
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    printf("=== Lexical Analyzer Output ===\n\n");

    char line[MAX_LINE_LEN];
    int caseNum = 1;

    while (fgets(line, sizeof(line), fp)) {
        // Remove trailing newline for cleaner printing
        size_t len = strlen(line);
        while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r')) {
            line[len-1] = '\0';
            len--;
        }
        
        // Skip empty lines or comment lines if we want (we just skip empty lines here)
        int isEmpty = 1;
        for (size_t i = 0; i < len; i++) {
            if (!isWhitespace(line[i])) {
                isEmpty = 0;
                break;
            }
        }
        
        if (isEmpty) {
            continue;
        }

        // Print header for the test case
        printf("Test Case %d:\n", caseNum++);
        printf("Input: %s\n", line);
        printf("Output:\n");
        
        // Run the lexer on the line
        lexer(line);
        
        printf("----------------------------------------\n");
    }

    fclose(fp);
    return 0;
}
