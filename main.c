#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <argp.h>

#define PATH_MAX 4096 // TODO: Other systems?
#define COMMENT_SIZE 10
#define LINE_SIZE 1024
#define FILENAME_SIZE 255
#define NEWLINE_SYM '\n'
#define DEFAULT_OUT_NAME "doner.out"

// TODO: Line removal from src
// TODO: Multiple file handle
// TODO: Error handling
// TODO: Remake flushname thingy?
// TODO: Recursive flag for folders

enum e_linestate
{
  LINE_OUT = 0,
  LINE_IN  = 1,
};

void argparse(int argc, char *argv[]);
void printhelp();
int parsefile(char *fileloc);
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

  FILE *fp, *ofp;

  // TODO: When line removal implemented - replace with ? "r+" : "r"
  fp = fopen(g_filelocation, "r");
  if (fp == NULL)
  {
    fprintf(stderr, "Error: can't open file.\n");
    exit(errno);
  }

  if (g_removeline)
  {
    // TODO: if (fileloc + .tmp + \0) exceeds PATH_MAX -> throw an error
    FILE *tfp;
    char tempname[PATH_MAX];

    strcpy(g_filelocation, tempname);
    strcat(tempname, ".tmp\0");

    tfp = fopen(tempname, "w");
    if (tfp == NULL)
    {
      fprintf(stderr, "Error: can't create temp file.\n");
      exit(errno);
    }
  }

  // TODO: Check if file exists (access()). If true - name = doner(n+1).out
  ofp = fopen(g_outfilename, "w");
  if (ofp == NULL)
  {
    fprintf(stderr, "Error: can't create/open output file.\n");
    exit(errno);
  }
  flushname(g_filelocation, ofp);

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
        if (ch == g_commentstring[ch_commentstr_i])
        {
          ch_commentstr_i++;
          if (ch_commentstr_i == strlen(g_commentstring))
          {
            linestate = LINE_IN;
            ch_commentstr_i = 0;
            break;
          }
        }
        else
        {
          if (ch == g_commentstring[0])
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
            flushline(linebuf, &linebufi, ofp);
          }
          break;
        }

        if (linebufi >= LINE_SIZE)
        {
          // TODO: Throw warning about stripped line.
          linebuf[LINE_SIZE - 1] = '\n';
          flushline(linebuf, &linebufi, ofp);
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
  fclose(ofp);

  exit(0);
}

void
printHelp()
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
    printHelp();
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
          bzero(g_outfilename, sizeof(FILENAME_SIZE));
          strncpy(g_outfilename, optarg, sizeof(FILENAME_SIZE));
          break;
        case '?':
            fprintf(stderr, "Unknown option '-%c'.\n", optopt);
        case ':':
            fprintf(stderr, "Missing argument for '-%c'\n", optopt);
        default:
          printHelp();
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
parsefile(char *fileloc)
{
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
