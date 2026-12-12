#include "../include/filemanager.h"
#include <stdio.h>
#include <time.h>

FILE *create_mdfile(char *filepath, char *notion_page_id, char *buf) {
  FILE *mdfp;
  char fullpath[1028];
  char filename[128];

  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  snprintf(filename, sizeof(filename), "mdfile_%04d_%02d_%02d:%s",
           t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, notion_page_id);
  snprintf(fullpath, sizeof(fullpath), "%s/%s", filepath, filename);

  mdfp = fopen(fullpath, "a");

  if (!mdfp) {
    perror("fp null");
    return NULL;
  }
  return mdfp;
}
