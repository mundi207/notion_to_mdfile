#ifndef TERMINAL_UI_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void draw_logo();
void draw_progressbar(int curcnt, int maxcnt, int bar_width);
void draw_log(char *content);

#endif
