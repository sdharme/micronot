#include "server.h"
#include "utils.h"
#include <locale.h>
#include <poll.h>
#include <pthread.h>

int main() {

  ServerCtx sctx = {0};

  pthread_mutex_init(&sctx.nlist_lock, NULL);
  pthread_cond_init(&sctx.nlist_empty, NULL);
  pthread_cond_init(&sctx.notif_open, NULL);

  setlocale(LC_ALL, "en_US.utf8");
  sctx.display = XOpenDisplay(NULL);

  xini_context xc = xini_context_init("../unotrc", &sctx);
  xini_config_init(&sctx.config);
  if (!xini_config_parse(&xc, &sctx.config)) {
    fprintf(stderr, "[unotd:config] ERROR: error while parsing '%s'\n",
            xc.filepath);
    exit(1);
  }

  sctx.txt_font = XftFontOpenName(sctx.display, DefaultScreen(sctx.display),
                                  sctx.config.global.font);

  utils_allocate_color(sctx.display, sctx.config.global.text_color,
                       &sctx.txt_color);
  utils_allocate_color(sctx.display, sctx.config.global.indicator_color,
                       &sctx.ind_color);

  server_init(&sctx);

  pthread_t poll_thread;
  if (pthread_create(&poll_thread, NULL, server_handle, &sctx) != 0) {
    perror("pthread_create");
    exit(1);
  }

  while (1) {

    pthread_mutex_lock(&sctx.nlist_lock);

    while (nlist_empty(&sctx.open)) {
      pthread_cond_wait(&sctx.nlist_empty, &sctx.nlist_lock);
    }
    server_update_notifications(&sctx);
    XSync(sctx.display, False);

    pthread_mutex_unlock(&sctx.nlist_lock);

    nanosleep(&(struct timespec){0, 50 * 1000 * 1000}, NULL);
  }
}
