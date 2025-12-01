#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <argp.h>

#ifndef PATH_MAX
  #define PATH_MAX 4096
#endif
#define COMMENT_SIZE 10
#define LINE_SIZE 1024
#define FILE_NAME_SIZE 1024 // TODO: Replace

void argparse(int argc, char *argv[]);
void printHelp();

char comment_string[COMMENT_SIZE];
char file_location[PATH_MAX];
char new_file_name[FILE_NAME_SIZE]
bool remove_line = false;

int
main (int argc, char *argv[])
{
  // arguments:
  //  -c COMMENT_STRING : Comment string to lookup. Since this tool is language
  //    agnostic you should include this argument this way: `// DONE:` for C/C++,
  //    `# DONE:` for python, etc.
  //  -r : Removes comment line if specified.
  //  -o FILE_NAME : Name of the output file. File is saved as plaintext. Doesn't
  //    create file if not specified.

  // REQ -c CMNT_STR NULL
  // NRQ -r (BOOL)   false
  // NRQ -o FILE_NME NULL

  FILE *fp, *ofp;
  char *line[LINE_SIZE];

  argparse(argc, argv);

  fp = fopen(file_location, remove_line ? "r+" : "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: can't open file.\n");
    exit(errno);
  }

  // TODO: if n_f_n == NULL -> file_name.done
  ofp = fopen(new_file_name, "a");
  if (ofp == NULL) {
    fprintf(stderr, "Error: can't create/open output file.\n");
    exit(errno);
  }

  // TODO: Replace getline with custom one?
  while (getline(line, ###, fp) > 0) {
    // if comment in line
      // append line without a comment to an ofp
      // if remove
        // remove line from original file
  }

  fclose(fp);
  fclose(ofp);

  exit(0);
}

void
printHelp() {
  // TODO: Finish
  printf("Doner\n");
  printf("Usage:");
}

void
argparse(int argc, char *argv[]) {
  if (argc == 1) {
    printHelp();
    exit(1);
  }

  int c;
  while (--argc > 0 && (*++argv)[0] == '-') {
    while ((c = *++argv[0]))
      switch (c) {
        case 'c':
          printf("Got c argument.\n");
          break;
        case 'r':
          printf("Got r argument.\n");
          remove_line = true;
          break;
        case 'o':
          printf("Got o argument.\n");
          break;
        default:
          printf("Illegal argument: %c,\n", c);
          exit(1);
          break;
      }
  }
}


