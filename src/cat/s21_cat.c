#include "head.h"
int process_files(const char* path, const cat_flags* flags, int* line_number,
                  bool* at_line_start) {
  int ch;
  int error_flag = 0;
  int empty_lines = 0;
  FILE* pg = fopen(path, "rb");
  if (pg == NULL) {
    fprintf(stderr, "s21_cat: %s: cannot open\n", path);
    error_flag = 1;
  } else {
    while ((ch = fgetc(pg)) != EOF) {
      if ((flags->flag_for_s) && (*at_line_start) && (ch == '\n')) {
        empty_lines++;
        if (empty_lines >= 2) {
          continue;
        }
      } else if ((*at_line_start) && (ch != '\n')) {
        empty_lines = 0;
      }
      if ((*at_line_start) && (flags->flag_for_b) && (ch != '\n')) {
        printf("%6d\t", *line_number);
        (*line_number)++;
      } else if ((*at_line_start) && (flags->flag_for_n) &&
                 (flags->flag_for_b == false)) {
        printf("%6d\t", *line_number);
        (*line_number)++;
      }
      if (ch == '\n' && flags->flag_for_E) {
        putchar('$');
        putchar('\n');
      } else if (ch == '\t' && flags->flag_for_T) {
        putchar('^');
        putchar('I');
      } else if (flags->flag_for_v && ch >= 0 && ch <= 31 && ch != '\n' &&
                 ch != '\t') {
        putchar('^');
        putchar(ch + 64);
      } else if (flags->flag_for_v && ch == 127) {
        putchar('^');
        putchar('?');
      } else {
        putchar(ch);
      }
      (*at_line_start) = (ch == '\n');
    }
    fclose(pg);
  }
  return error_flag;
}

void normalize_long_flags(int argc, char* argv[]) {
  for (int i = 1; i < argc; i++) {
    if (argv[i] == NULL) continue;

    if (strcmp(argv[i], "--number") == 0) {
      argv[i] = "-n";
    } else if (strcmp(argv[i], "--number-nonblank") == 0) {
      argv[i] = "-b";
    } else if (strcmp(argv[i], "--squeeze-blank") == 0) {
      argv[i] = "-s";
    }
  }
}
int check_for_small_flags(int argc, char* argv[], cat_flags* flags) {
  int opt;
  int check_for_error = 0;
  optind = 1;
  while ((opt = getopt(argc, argv, "bnevstET")) != -1) {
    switch (opt) {
      case 'n':
        flags->flag_for_n = true;
        break;
      case 'b':
        flags->flag_for_b = true;
        break;
      case 't':
        flags->flag_for_T = true;
        flags->flag_for_v = true;
        break;
      case 'e':
        flags->flag_for_E = true;
        flags->flag_for_v = true;
        break;
      case 's':
        flags->flag_for_s = true;
        break;
      case 'v':
        flags->flag_for_v = true;
        break;
      case 'E':
        flags->flag_for_E = true;
        break;
      case 'T':
        flags->flag_for_T = true;
        break;
      case '?':
        check_for_error = 1;
        break;
    }
  }
  return check_for_error;
}

int main(int argc, char* argv[]) {
  int flag_for_error = 0;
  normalize_long_flags(argc, argv);
  cat_flags flags = {0};
  int line_number = 1;
  bool at_line_start = true;
  int parss = check_for_small_flags(argc, argv, &flags);
  if (((parss == 0)) && (optind < argc)) {
    for (int i = optind; i < argc; i++) {
      if (process_files(argv[i], &flags, &line_number, &at_line_start) != 0) {
        flag_for_error = 1;
      }
    }
  } else if ((((parss == 0)) && (optind >= argc))) {
    flag_for_error = 1;
    fprintf(stderr, "usage\n");

  } else if (parss != 0) {
    flag_for_error = 1;
    fprintf(stderr, "unknown flag\n");
  }

  return flag_for_error;
}
