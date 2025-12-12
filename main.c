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
#define RETURN_SYM '\n' // TODO: Change to NEWLINE_SYM

#define DEFAULT_OUT_NAME "doner.out"

#define DEBUG

// TODO: ? rename
enum line_state {
  LINE_OUT = 0,
  LINE_IN  = 1,
};

void argparse(int argc, char *argv[]);
void printHelp();

// TODO: Add prefix to names
char file_location[PATH_MAX];
char comment_string[COMMENT_SIZE];
char new_file_name[FILENAME_SIZE] = DEFAULT_OUT_NAME;
bool remove_line = false;

// TODO: Error handling
int
main (int argc, char *argv[])
{
  argparse(argc, argv);

  // TODO:if c arg is 0 length (?)

  #ifdef DEBUG
  printf("FileLoc: %s, Comment_opt: %s, Remove_flag: %d, Newfile_opt: %s\n",
         file_location, comment_string, remove_line, new_file_name);
  #endif

  FILE *fp, *ofp;

  fp = fopen(file_location, remove_line ? "r+" : "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: can't open file.\n");
    exit(errno);
  }

  // TODO: Move elsewhere since it creates the file even if everything fails
  // TODO: Check if file exists (access()). If true - name = doner(n+1).out
  ofp = fopen(new_file_name, "a");
  if (ofp == NULL) {
    fprintf(stderr, "Error: can't create/open output file.\n");
    exit(errno);
  }

  char ch;
  int line_state = LINE_OUT;
  int ch_c_i = 0;
  char linebuf[1024];

  while ((ch = fgetc(fp)) != EOF)
  {
    switch (line_state)
    {
      case LINE_OUT:
        if (ch == comment_string[ch_c_i])
        {
          ch_c_i++;
          if (ch_c_i == strlen(comment_string))
          {
            line_state = LINE_IN;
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
        if (ch == RETURN_SYM) {
          line_state = LINE_OUT;
          break;
        }
        //collect until newline
        //create out file if not exists
        //flush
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
          strncpy(comment_string, optarg, sizeof(comment_string));
          break;
        case 'r':
          remove_line = 1;
          break;
        case 'o':
          bzero(new_file_name, sizeof(new_file_name));
          strncpy(new_file_name, optarg, sizeof(new_file_name));
          break;
        case '?':
            fprintf(stderr, "Unknown option '-%c'.\n", optopt);
        case ':':
            fprintf(stderr, "Missing argument for '-%c'\n", optopt);
        default:
          printHelp();
    }

  if (optind < argc) {
    strncpy(file_location, argv[optind], sizeof(file_location));
  }

  // TODO: Argcheck
  //if -c is 0 -> YO! WHERE IS THE COMMENT?
}


