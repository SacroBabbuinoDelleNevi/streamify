/**
 * While this code is not subject to any license, it should be treated
 * as under a CC-BY-NoCommercial-ShareAlike license, thank you.
 * Hope you enjoy my little tool!
 *  (\_/)
 *  (._.)
 * /> <3
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define NUMBERS_START 48

void help();
char *streamify(char, int);
bool hasArgument(char *);
int convert(char *);

int main(int argc, char **argv) {
    /******* default configuration */
    char delimiter = ' ';
    FILE *output_stream = stdout;
    int hextreme = 0;
    /******************** */

    // Command reading
    for(char i = 1; i < argc; i += 2) {
        char *command = argv[i];

        // Since all commands require an argument
        if(!hasArgument(argv[i + 1])) {help(); return 3;}

        if(strcmp(command, "-f") == 0 || strcmp(command, "--file") == 0) {
            output_stream = fopen(argv[i + 1], "w");
        }
        
        else if(strcmp(command, "-d") == 0 || strcmp(command, "--delimiter") == 0) {
            delimiter = *argv[i + 1];
        } 
        
        else if(strcmp(command, "-x") == 0 || strcmp(command, "--hextreme") == 0) {
            hextreme = convert(argv[i + 1]);
            if(hextreme < 0) {help(); return 3;}
            // Note: putting hextreme = hextreme + 1 here optimizes the program but reduces readability: input load should be light anyway
        } 
        else {help(); fclose(output_stream); return 2;}
    }

    char *streamified = streamify(delimiter, hextreme);

    // output
    if(streamified) {fputs(streamified, output_stream);}
    else {
        fprintf(stderr, "Error allocating streamified string in memory"); 
        return 1;
    }

    return 0;
}

void help() {
    printf(
        "A C program to reformat wrongly spaced stuff\nUSAGE:\n"
        "\t[INPUT] | streamify [OPTIONS]\n"
        "\tstreamify [OPTIONS] < [FILE]\n"
        "OPTIONS:\n"
        "\t-f --file [FILENAME] (stdout): the file streamify will write to. If it\n\tdoesn't exist it is created, otherwise overwritten\n"
        "\t-x --hextreme [INT <= 255] (0): specify whether streamify should separate\n\tevery n characters with a space\n"
        "\t-d --delimiter [CHAR] (''): specify the character to insert instead of the line feeds.\n"
    );
}

char *streamify(char delimiter, int hextreme) {
    unsigned int len = 20;
    char *streamified = (char *)malloc(len * sizeof(char));
    long int effective_length = 1;

    for(long int i = 1; true; effective_length++, i++) {
        if(effective_length - 1 >= len) { // reallocate string if input is larger than len
            len += len * .3;
            streamified = (char *)realloc(streamified, len);
            if(!streamified) return NULL;
        }

        // If you wanna be nerd
        // eff_len = nk + k + c; with c 0 <= c <= n - 1
        // <=> eff_len = k(n + 1) + c -> the definition of an integer division
        // <=> c = eff_len % (n + 1)
        
        char c = hextreme ? 
                    effective_length % (hextreme + 1) == 0 ? ' ' : getchar() 
            : getchar();
        if(c == EOF) {break;}
        if(c == '\n') {if(hextreme){effective_length--; continue;} else c = delimiter;}
        streamified[effective_length - 1] = c;
    }

    streamified = (char *)realloc(streamified, effective_length);
    streamified[effective_length - 1] = '\0'; // Clean string terminator
    if(streamified) return streamified;
    else return NULL;
}

bool hasArgument(char *str) {
    if(str == NULL || str[0] == '-') {
        return false;
    }
    return true;
}

int convert(char *str) {
    char len = 0;
    for(len; str[len] != EOF && str[len] != ' ' && str[len] != '\0'; len++);

    double number = 0.0; // Read right to left and multipli for 10^i
    for(char i = 0, j = len - 1; j >= 0 && number >= 0; i++, j--) {
        char c = (int)(str[j] - NUMBERS_START);
        number = (c >= 0 && c <= 9) ? number + (double)c * pow(10.0, (double)i) : -1;
    }

    return (int)number;
}
