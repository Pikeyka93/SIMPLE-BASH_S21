#ifndef HEAD_H
#define HEAD_H

#define _GNU_SOURCE

#include <getopt.h>
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
  bool flag_for_e;
  bool flag_for_i;
  bool flag_for_v;
  bool flag_for_c;
  bool flag_for_l;
  bool flag_for_n;
} grep_flags;

#endif