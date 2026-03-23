#include "head.h"

static int add_pattern(const char* pattern, const char*** patterns, int* count,
                       int* cap) {
  int err = 0;

  if (*count >= *cap) {
    int new_cap = (*cap) * 2;
    const char** tmp = realloc(*patterns, new_cap * sizeof(*tmp));
    if (tmp == NULL) {
      err = 1;
    } else {
      *patterns = tmp;
      *cap = new_cap;
    }
  }

  if (err == 0) {
    (*patterns)[*count] = pattern;
    (*count)++;
  }

  return err;
}

static int ensure_default_pattern(int argc, char* argv[], int* patterns_count,
                                  const char*** patterns) {
  int err = 0;

  if (*patterns_count == 0) {
    if (optind < argc) {
      (*patterns)[0] = argv[optind];
      *patterns_count = 1;
      optind++;
    } else {
      err = 1;
    }
  }

  return err;
}
static int parse_flags(int argc, char* argv[], grep_flags* flags,
                       int* patterns_count, int* patterns_cap,
                       const char*** patterns) {
  int err = 0;
  int opt = 0;

  optind = 1;
  while ((opt = getopt(argc, argv, "e:ivcln")) != -1 && err == 0) {
    switch (opt) {
      case 'e':
        flags->flag_for_e = true;
        if (add_pattern(optarg, patterns, patterns_count, patterns_cap))
          err = 1;
        break;

      case 'i':
        flags->flag_for_i = true;
        break;

      case 'v':
        flags->flag_for_v = true;
        break;

      case 'c':
        flags->flag_for_c = true;
        break;

      case 'l':
        flags->flag_for_l = true;
        break;

      case 'n':
        flags->flag_for_n = true;
        break;

      case '?':
      default:
        err = 1;
        break;
    }
  }

  if (err == 0) {
    if (ensure_default_pattern(argc, argv, patterns_count, patterns)) err = 1;
  }

  return err;
}

static size_t calc_union_len(const char** patterns, int count) {
  size_t total = 1;
  for (int i = 0; i < count; i++) total += strlen(patterns[i]) + 4;
  return total;
}

static char* build_union_pattern(const char** patterns, int count) {
  char* out = NULL;
  size_t need = calc_union_len(patterns, count);

  out = (char*)malloc(need);
  if (out != NULL) {
    out[0] = '\0';
    for (int i = 0; i < count; i++) {
      strcat(out, "(");
      strcat(out, patterns[i]);
      strcat(out, ")");
      if (i + 1 < count) strcat(out, "|");
    }
  }

  return out;
}

static int compile_regex(regex_t* re, const grep_flags* flags,
                         const char** patterns, int patterns_count,
                         char** union_pat, int* re_ready) {
  int err = 0;
  int cflags = REG_EXTENDED;

  *re_ready = 0;
  *union_pat = build_union_pattern(patterns, patterns_count);

  if (*union_pat == NULL) {
    err = 1;
  } else {
    if (flags->flag_for_i) cflags |= REG_ICASE;
    if (regcomp(re, *union_pat, cflags) != 0) err = 1;
    if (err == 0) *re_ready = 1;
  }

  return err;
}

static int is_match(regex_t* re, const grep_flags* flags, const char* line) {
  int matched = 0;
  int rc = regexec(re, line, 0, NULL, 0);

  matched = (rc == 0);
  if (flags->flag_for_v) matched = !matched;

  return matched;
}

static void print_line(const char* fname, int print_fname,
                       const grep_flags* flags, long line_no,
                       const char* line) {
  size_t len = 0;

  if (print_fname && fname != NULL) printf("%s:", fname);
  if (flags->flag_for_n) printf("%ld:", line_no);

  fputs(line, stdout);

  len = strlen(line);
  if (len == 0 || line[len - 1] != '\n') putchar('\n');
}

static int process_stream(FILE* in, const char* fname, regex_t* re,
                          const grep_flags* flags, int print_fname,
                          int* matched_any) {
  int err = 0;
  char* line = NULL;
  size_t cap = 0;
  long line_no = 0;
  long match_lines = 0;
  int printed_l = 0;

  while (getline(&line, &cap, in) != -1) {
    line_no++;
    if (is_match(re, flags, line)) {
      *matched_any = 1;
      match_lines++;

      if (flags->flag_for_l) {
        printed_l = 1;
        break;
      }
      if (!flags->flag_for_c) {
        print_line(fname, print_fname, flags, line_no, line);
      }
    }
  }
  if (flags->flag_for_l) {
    if (printed_l && fname != NULL) {
      printf("%s\n", fname);
    }
  } else if (flags->flag_for_c) {
    if (print_fname && fname != NULL) printf("%s:", fname);
    printf("%ld\n", match_lines);
  }

  if (line != NULL) free(line);

  return err;
}

static int process_file(const char* path, regex_t* re, const grep_flags* flags,
                        int print_fname, int* matched_any, int* had_error) {
  int err = 0;
  FILE* f = fopen(path, "rb");

  if (f == NULL) {
    fprintf(stderr, "s21_grep: %s: No such file or directory\n", path);
    *had_error = 1;
  } else {
    err = process_stream(f, path, re, flags, print_fname, matched_any);
    fclose(f);
  }

  return err;
}

int main(int argc, char* argv[]) {
  int exit_code = 2;
  int ok = 1;
  int patterns_cap = 4;
  int patterns_count = 0;
  const char** patterns =
      (const char**)malloc(patterns_cap * sizeof(*patterns));
  grep_flags flags = (grep_flags){0};
  int parse_err = 0;
  regex_t re;
  int re_ready = 0;
  char* union_pat = NULL;
  int matched_any = 0;
  int had_error = 0;
  if (patterns == NULL) ok = 0;
  if (ok) {
    parse_err = parse_flags(argc, argv, &flags, &patterns_count, &patterns_cap,
                            &patterns);
    if (parse_err) ok = 0;
  }
  if (ok) {
    if (compile_regex(&re, &flags, patterns, patterns_count, &union_pat,
                      &re_ready))
      ok = 0;
  }
  if (ok) {
    int files_count = argc - optind;
    int print_fname = (files_count > 1);
    if (files_count <= 0) {
      process_stream(stdin, NULL, &re, &flags, 0, &matched_any);
    } else {
      for (int i = optind; i < argc; i++) {
        process_file(argv[i], &re, &flags, print_fname, &matched_any,
                     &had_error);
      }
    }
    if (had_error)
      exit_code = 2;
    else
      exit_code = matched_any ? 0 : 1;
  } else {
    fprintf(stderr, "usage: s21_grep [OPTIONS] PATTERN [FILE...]\n");
    exit_code = 2;
  }
  if (re_ready) regfree(&re);
  if (union_pat != NULL) free(union_pat);
  if (patterns != NULL) free(patterns);
  return exit_code;
}