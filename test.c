#include <curl/curl.h>
#include <curl/easy.h>
#include <curl/typecheck-gcc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct MemoryStruct {
  char *memory;
  size_t size;
};

int linux_command(char *cmd) {
  int ret_code = 0;
  ret_code = system(cmd);

  if (ret_code < 0) {
    perror("cmd error");
    return ret_code;
  }
  return ret_code;
}

void progress_bar(int cur_work, int max_work) {
  int pct = cur_work * 100 / max_work;

  int bar_maxcnt = 30;
  int bar_curcnt = bar_maxcnt * pct / 100;

  char bar[bar_maxcnt];

  for (int i = 0; i < bar_maxcnt; i++) {
    bar[i] = ' ';
  }

  for (int i = 0; i < bar_curcnt; i++) {
    bar[i] = '#';
  }

  bar[bar_maxcnt] = '\0';
  printf("\r[%s]", bar);
  fflush(stdout);
}

static size_t callback_response_mdfile(char *contents, size_t size,
                                       size_t nmemb, void *userp) {
  size_t realsize = size * nmemb;
  struct MemoryStruct *mem = (struct MemoryStruct *)userp;

  char *ptr = realloc(mem->memory, mem->size + realsize + 1);
  if (!ptr) {
    printf("not enough memory");
    return 0;
  }

  mem->memory = ptr;
  memcpy(&mem->memory[mem->size], contents, realsize);
  mem->size += realsize;
  mem->memory[mem->size] = 0;

  printf("recv_data_size : %zu\n", realsize);
  printf("content : %s\n", contents);

  return realsize;
}

void get_notion_markdown(char *page_id) {
  CURL *curl = curl_easy_init();
  char url[256];

  struct MemoryStruct chunk;

  chunk.memory = malloc(1);
  chunk.size = 0;

  if (!curl) {
    perror("curl init failed");
    exit(1);
  }

  struct curl_slist *headers = NULL;
  headers = curl_slist_append(headers, "Notion-Version: 2026-12-01");
  headers = curl_slist_append(headers, "Authorization: Bearer "
                                       "");

  snprintf(url, sizeof(url), "https://api.notion.com/v1/pages/%s/markdown",
           page_id);
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, callback_response_mdfile);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

  CURLcode response = curl_easy_perform(curl);
  if (response != CURLE_OK) {
    perror("request failled");
    exit(1);
  }

  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);
}

int main(void) {
  get_notion_markdown("42b865f32a0081a08035c25b7d6012af");
  return 0;
}
