#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <argp.h>

#ifndef PATH_MAX
  #define PATH_MAX 4096
#endif
#define COMMENT_SIZE 10
#define LINE_SIZE 1024
#define FILE_NAME_SIZE 255

#define DEFAULT_OUT_NAME "doner.out"

#define DEBUG

ssize_t processLine(char *line);
void argparse(int argc, char *argv[]);
void printHelp();

// TODO: Remove undascores!
char file_location[PATH_MAX];
char comment_string[COMMENT_SIZE];
char new_file_name[FILE_NAME_SIZE] = DEFAULT_OUT_NAME;
bool remove_line = false;

int
main (int argc, char *argv[])
{
  argparse(argc, argv);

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

  ofp = fopen(new_file_name, "a");
  if (ofp == NULL) {
    fprintf(stderr, "Error: can't create/open output file.\n");
    exit(errno);
  }

  // TODO: Replace getline with custom one?
  //while (getline(line, ###, fp) > 0) {
    // if comment in line
      // append line without a comment to an ofp
      // if remove
        // remove line from original file
  //}

  char *line = NULL;
  size_t linelen = 0;
  ssize_t b = 0;

  while ((b = getline(&line, &linelen, fp)) != -1) {
    if (processLine(&line) != -1);
  }

  fclose(fp);
  fclose(ofp);

  exit(0);
}

ssize_t
processLine(char *line) {
  // Get comment, push into a line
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
}


