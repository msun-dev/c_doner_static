#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <argp.h>

#ifndef PATH_MAX
  #define PATH_MAX 4096 // TODO: Other systems?
#endif
#define COMMENT_SIZE 10
#define LINE_SIZE 1024
#define FILENAME_SIZE 255
#define NEWLINE_SYM '\n'

#define DEFAULT_OUT_NAME "doner.out"

enum e_linestate {
  LINE_OUT = 0,
  LINE_IN  = 1,
};

void argparse(int argc, char *argv[]);
void printHelp();

char g_filelocation[PATH_MAX];
char g_commentstring[COMMENT_SIZE];
char g_outfilename[FILENAME_SIZE] = DEFAULT_OUT_NAME;
bool g_removeline = false;

// TODO: Error handling
int
main (int argc, char *argv[])
{
  argparse(argc, argv);

  FILE *fp, *ofp;

  fp = fopen(g_filelocation, g_removeline ? "r+" : "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: can't open file.\n");
    exit(errno);
  }

  // TODO: Move elsewhere since it creates the file even if everything fails
  // TODO: Check if file exists (access()). If true - name = doner(n+1).out
  ofp = fopen(g_outfilename, "a");
  if (ofp == NULL) {
    fprintf(stderr, "Error: can't create/open output file.\n");
    exit(errno);
  }

  char ch;
  int linestate = LINE_OUT;
  int ch_c_i = 0;
  char linebuf[1024];

  while ((ch = fgetc(fp)) != EOF)
  {
    switch (linestate)
    {
      case LINE_OUT:
        if (ch == g_commentstring[ch_c_i])
        {
          ch_c_i++;
          if (ch_c_i == strlen(g_commentstring))
          {
            linestate = LINE_IN;
            ch_c_i = 0;
            break;
          }
        }
        else
        {
          ch_c_i = 0;
        }
        break;
      case LINE_IN:
        if (ch == NEWLINE_SYM) {
          linestate = LINE_OUT;
          //flush linebuf
          break;
        }
        strcat(linebuf, ch);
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
printHelp() {
  // TODO: Finish
  printf("Doner\n");
  printf("Usage:\n");
  printf("\t-c [COMMENT_STRING] - required: string that defines a comment.\n");
  printf("\t-r - optional: remove comment lines.\n");
  printf("\t-o [OUTOUT_NAME] - optional: output filename.\n");

  exit(1);
}

void
argparse(int argc, char *argv[]) {
// arguments:
//  -c COMMENT_STRING : Comment string to lookup. Since this tool is language
//    agnostic you should include this argument this way: `// DONE:` for C/C++,
//    `# DONE:` for python, etc.
//  -r : Removes comment line if specified.
//  -o FILE_NAME : Name of the output file. File is saved as plaintext. Creates
//  file with current date if no name specified. //SGSTN: Redirects to stdout if
//  not specified.

  if (argc == 1) {
    printHelp();
    exit(1);
  }

  int c;
  while ((c = getopt(argc, argv, ":c:o:r")) != -1)
    switch (c) {
        case 'c':
          strncpy(g_commentstring, optarg, sizeof(comment_string));
          break;
        case 'r':
          g_removeline = 1;
          break;
        case 'o':
          bzero(g_outfilename, sizeof(new_file_name));
          strncpy(g_outfilename, optarg, sizeof(new_file_name));
          break;
        case '?':
            fprintf(stderr, "Unknown option '-%c'.\n", optopt);
        case ':':
            fprintf(stderr, "Missing argument for '-%c'\n", optopt);
        default:
          printHelp();
    }

  if (strlen(c) < 0) {
    //Throw error
    exit(1);
  }

  if (optind < argc) {
    strncpy(g_filelocation, argv[optind], sizeof(file_location));
  }
}


