#include "globals.h"
#include "util.h"
#include "scan.h"

/* allocate global variables */
int lineno = 0;
FILE *source;
FILE *listing;
FILE *code;

/* allocate and set tracing flags */
int EchoSource = TRUE;
int TraceScan = TRUE;

int main(int argc, char *argv[])
{
    TreeNode *syntaxTree;
    char pgm[120]; /* source code file name */

    if (argc != 2)
    {
        fprintf(stderr, "usage: %s <filename.cm>\n", argv[0]);
        exit(1);
    }

    strcpy(pgm, argv[1]);
    if (strchr(pgm, '.') == NULL)
        strcat(pgm, ".cm");

    source = fopen(pgm, "r");
    if (source == NULL)
    {
        fprintf(stderr, "File %s not found\n", pgm);
        exit(1);
    }

    listing = stdout; /* send listing to screen */
    fprintf(listing, "\nC-Minus COMPILATION: %s\n", pgm);

    while (getToken() != ENDFILE)
        ;

    fclose(source);
    return 0;
}