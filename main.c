#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <argp.h>

#define PATH_MAX 4096
#define COMMENT_SIZE 10
#define LINE_SIZE 1024
#define FILENAME_SIZE 255
#define NEWLINE_SYM '\n'
#define DEFAULT_OUT_NAME "doner.out\0"

// TODO: Recursive flag for folders
// TODO: Line removal from src
// TODO: Multiple file handle
// TODO: Fix -o flag file name.
// TODO: Error handling
// TODO: Macroses for other systems
// TODO: Remake flushname thingy?
// TODO: Check if file provided is a link

enum e_linestate
{
  LINE_OUT = 0,
  LINE_IN  = 1,
};

void argparse(int argc, char *argv[]);
void printhelp();
int  parsefile(char *fileloc, FILE *fileout, char *comment);
void flushname(char *filename, FILE *ofp);
void flushline(char *linebuf, int *linebufi, FILE *ofp);

char g_filelocation[PATH_MAX];
char g_commentstring[COMMENT_SIZE];
char g_outfilename[FILENAME_SIZE] = DEFAULT_OUT_NAME;
bool g_removeline = false;

int
main (int argc, char *argv[])
{
  argparse(argc, argv);

  FILE *ofp;

  // TODO: Check if file exists (access()). If true - name = doner(n+1).out
  ofp = fopen(g_outfilename, "w");
  if (ofp == NULL)
  {
    fprintf(stderr, "Error: can't create/open output file.\n");
    exit(errno);
  }

  flushname(g_filelocation, ofp);
  parsefile(g_filelocation, ofp, g_commentstring);

  fclose(ofp);
  exit(0);
}

void
printhelp()
{
  printf("Doner\n");
  printf("Usage:\n");
  printf("\t-c [COMMENT_STRING] - required: string that defines a comment.\n");
  printf("\t-r - optional: remove comment lines from original file.\n");
  printf("\t-o [OUTOUT_NAME] - optional: output filename.\n");

  exit(1);
}

void
argparse(int argc, char *argv[])
{
// arguments:
//  -c COMMENT_STRING : Comment string to lookup. Since this tool is language
//    agnostic you should include this argument this way: `// DONE:` for C/C++,
//    `# DONE:` for python, etc.
//  -r : Removes comment line if specified.
//  -o FILE_NAME : Name of the output file. File is saved as plaintext. Creates
//  file with current date if no name specified. //SGSTN: Redirects to stdout if
//  not specified.

  if (argc == 1)
  {
    printhelp();
    exit(1);
  }

  int c;

  while ((c = getopt(argc, argv, ":c:o:r")) != -1)
    switch (c)
    {
        case 'c':
          strncpy(g_commentstring, optarg, sizeof(g_commentstring));
          break;
        case 'r':
          g_removeline = 1;
          break;
        case 'o':
          memset(g_outfilename, 0, FILENAME_SIZE);
          strncpy(g_outfilename, optarg, strlen(optarg));
          break;
        case '?':
            fprintf(stderr, "Unknown option '-%c'.\n", optopt);
        case ':':
            fprintf(stderr, "Missing argument for '-%c'\n", optopt);
        default:
          printhelp();
    }

  if (strlen(g_commentstring) < 0)
  {
    //throw error
    exit(1);
  }

  if (optind < argc)
  {
    strncpy(g_filelocation, argv[optind], sizeof(g_filelocation));
  }
}

int
parsefile(char *fileloc, FILE *fileout, char *comment)
{
// Input:
// fileloc - char pointer, file location string
// fileout - FILE pointer, file descriptor of output file
// comment - char pointer, string to look for
// Returns:
// 0  - Success
// -1 - Error

  FILE *fp, *tfp;

  // TODO: When line removal implemented - replace with ? "r+" : "r"
  fp = fopen(fileloc, "r");
  if (fp == NULL)
  {
    fprintf(stderr, "Error: can't open file.\n");
    exit(errno);
  }

  // TODO: if (fileloc + .tmp + \0) exceeds PATH_MAX -> throw an error
  char tempname[PATH_MAX];

  strcpy(tempname, fileloc);
  strcat(tempname, ".tmp");

  tfp = fopen(tempname, "w");
  if (tfp == NULL)
  {
    fprintf(stderr, "Error: can't create temp file.\n");
    exit(errno);
  }

  char ch;
  int linestate = LINE_OUT;
  int ch_commentstr_i = 0;
  int linec = 0; // TODO: Implement
  char linebuf[LINE_SIZE] = {0};
  int linebufi = 0;

  while ((ch = fgetc(fp)) != EOF)
  {
    switch (linestate)
    {
      case LINE_OUT:
        if (ch == comment[ch_commentstr_i])
        {
          ch_commentstr_i++;
          if (ch_commentstr_i == strlen(comment))
          {
            linestate = LINE_IN;
            ch_commentstr_i = 0;
            break;
          }
        }
        else
        {
          if (ch == comment[0])
          {
            ch_commentstr_i = 1;
          }
          else
          {
            ch_commentstr_i = 0;
          }
        }
        break;
      case LINE_IN:
        if (ch == NEWLINE_SYM)
        {
          linestate = LINE_OUT;
          if (linebufi > 0)
          {
            linebuf[linebufi] = NEWLINE_SYM;
            linebufi++;
            flushline(linebuf, &linebufi, fileout);
          }
          break;
        }

        if (linebufi >= LINE_SIZE)
        {
          // TODO: Throw warning about stripped line.
          linebuf[LINE_SIZE - 1] = '\n';
          flushline(linebuf, &linebufi, fileout);
          break;
        }

        linebuf[linebufi] = ch;
        linebufi++;
        break;
      default:
        exit(1);
        break;
    }
  }

  fclose(fp);
  fclose(tfp);

  return 0;
}

void
flushname(char *n, FILE *f)
{
  fprintf(f, "%s:\n", n);
}

void
flushline(char *l, int *i, FILE *f)
{
  fprintf(f, "\t%s", l);
  *i = 0;
  memset(l, 0, LINE_SIZE);
}
