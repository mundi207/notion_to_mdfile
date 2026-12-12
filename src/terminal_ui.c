#include "../include/terminal_ui.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

struct controlpanel {
  bool do_draw_log;
  bool do_draw_progressbar;
};

struct log {
  char time[32];
  char *content;
};

struct controlpanel ui_control = {true, true};

static const char *logo =
    "    _   __      __  _                ______\n"
    "   / | / /___  / /_(_)___  ____     /_  __/___\n"
    "  /  |/ / __ \\/ __/ / __ \\/ __ \\     / / / __ \\\n"
    " / /|  / /_/ / /_/ / /_/ / / / /    / / / /_/ /\n"
    "/_/ |_/\\____/\\__/_/\\____/_/ /_/    /_/  \\____/\n"
    "\n"
    "    __  ___           __       __\n"
    "   /  |/  /___ ______/ /______/ /___ _      ______\n"
    "  / /|_/ / __ `/ ___/ //_/ __  / __ \\ | /| / / __ \\\n"
    " / /  / / /_/ / /  / ,< / /_/ / /_/ / |/ |/ / / / /\n"
    "/_/  /_/\\__,_/_/  /_/|_|\\__,_/\\____/|__/|__/_/ /_/\n";

void draw_logo() {
  system("clear");
  printf("%s", logo);
}

void draw_progressbar(int curcnt, int maxcnt, int bar_width) {
  if (ui_control.do_draw_progressbar == false)
    return;

  int pct = curcnt * 100 / maxcnt;
  int bar_cnt = bar_width * pct / 100;

  char bar[bar_width];

  for (int i = 0; i < bar_width; i++) {
    bar[i] = ' ';
  }
  bar[bar_width] = '\0';

  for (int i = 0; i < bar_cnt; i++) {
    bar[i] = '#';
  }

  printf("\r[%s]", bar);
  fflush(stdout);
}

void draw_log(char *content) {
  if (ui_control.do_draw_log == false)
    return;

  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  struct log l;
  snprintf(l.time, sizeof(l.time), "%02d:%02d:%02d:", t->tm_hour, t->tm_min,
           t->tm_sec);

  l.content = content;

  printf("%s%s\n", l.time, l.content);
}

int main(void) {
  draw_logo();
  return 0;
}
