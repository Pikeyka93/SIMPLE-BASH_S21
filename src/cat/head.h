#ifndef HEAD_H
#define HEAD_H

#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
typedef struct {
  bool flag_for_b;
  bool flag_for_e;
  bool flag_for_n;
  bool flag_for_s;
  bool flag_for_t;
  bool flag_for_v;
  bool flag_for_T;
  bool flag_for_E;
  bool flag_for_number;
  bool flag_for_squeeze_blank;
} cat_flags;

#endif