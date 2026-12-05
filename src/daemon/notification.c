#include "notification.h"
#include "utils.h"
#include <assert.h>
#include <time.h>

static Window _create_window(Display *dpy, u_int16_t win_x, u_int16_t win_y, u_int16_t win_w, u_int16_t win_h,
                             u_int16_t bor_w, unsigned long bg_color, unsigned long bor_color) {

  Screen *screen = DefaultScreenOfDisplay(dpy);

  u_int32_t mask = CWBackPixel | CWBorderPixel | CWOverrideRedirect | CWEventMask;
  XSetWindowAttributes attrs;
  attrs.background_pixel = bg_color;
  attrs.border_pixel = bor_color;
  attrs.event_mask = ButtonPressMask;
  attrs.override_redirect = 1;

  Window window = XCreateWindow(dpy, XRootWindowOfScreen(screen), win_x, win_y, win_w, win_h, bor_w, CopyFromParent,
                                InputOutput, CopyFromParent, mask, &attrs);

  assert(window && "_create_notification_window: failed to create window.");

  XSelectInput(dpy, window, ButtonPressMask);

  return window;
}

void notification_draw(Display *dpy, Notification *notif) {

  XClearWindow(dpy, notif->window);

  XftDrawStringUtf8(notif->draw, notif->txt_color, notif->txt_font, notif->txt_x, notif->txt_y, (FcChar8 *)notif->txt,
                    strlen(notif->txt));

  if (indicator_exists(&notif->ind)) {

    XftDrawStringUtf8(notif->draw, notif->ind.color, notif->ind.font, notif->ind.x, notif->ind.y,
                      (FcChar8 *)notif->ind.frame, notif->ind.frame_size);

    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);

    unsigned long elapsed_ms =
        (now.tv_sec - notif->last_time.tv_sec) * 1000 + (now.tv_nsec - notif->last_time.tv_nsec) / 1000000;

    if (elapsed_ms >= notif->ind.ms_per_frame) {
      indicator_step_frame(&notif->ind);
      notif->last_time = now;
    }
  }
}

void notification_open(Display *dpy, Config *config, Notification *notif) {

  assert(notification->txt && "notification_open: text not set");
  assert(notification->txt_font && "notification_open: txt_font not set");
  assert(notification->txt_color && "notification_open: txt_color not set");

  notif->window = _create_window(dpy, notif->win_x, notif->win_y, notif->win_w, notif->win_h,
                                 config->global.border_size, config->global.bg_color, config->global.border_color);

  int scr_nbr = DefaultScreen(dpy);

  notif->draw = XftDrawCreate(dpy, notif->window, DefaultVisual(dpy, scr_nbr), DefaultColormap(dpy, scr_nbr));

  clock_gettime(CLOCK_MONOTONIC, &notif->start_time);

  notification_map(dpy, notif);
  notification_draw(dpy, notif);
}

void notification_map(Display *dpy, Notification *notif) { XMapWindow(dpy, notif->window); }

void notification_move(Display *dpy, Notification *notif) {

  XMoveWindow(dpy, notif->window, notif->win_x, notif->win_y);
}

void notification_resize(Display *dpy, Notification *notif) {

  XResizeWindow(dpy, notif->window, notif->win_w, notif->win_h);
}

void notification_move_resize(Display *dpy, Notification *notif) {

  XMoveResizeWindow(dpy, notif->window, notif->win_x, notif->win_y, notif->win_w, notif->win_h);
}

void notification_free(Display *dpy, Notification *notif) {

  XftDrawDestroy(notif->draw);
  XDestroyWindow(dpy, notif->window);

  free(notif->txt);
  indicator_free_str(dpy, &notif->ind);

  if (notif->custom_txt_font)
    XftFontClose(dpy, notif->txt_font);

  if (notif->custom_txt_color)
    utils_deallocate_color(dpy, notif->txt_color);

  if (notif->ind.custom_color)
    utils_deallocate_color(dpy, notif->ind.color);
}

bool notification_update(Display *dpy, Notification *notif) {

  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  unsigned long elapsed_ms =
      (now.tv_sec - notif->start_time.tv_sec) * 1000 + (now.tv_nsec - notif->start_time.tv_nsec) / 1000000;

  XEvent e;
  if (XCheckWindowEvent(dpy, notif->window, ButtonPressMask, &e)) {
    if (e.xbutton.button == Button1) {
      XUnmapWindow(dpy, notif->window);
      return false;
    }
  }

  if (notif->timeout > 0 && elapsed_ms >= notif->timeout * 1000) {
    XUnmapWindow(dpy, notif->window);
    return false;
  }

  if (indicator_exists(&notif->ind) && notif->ind.frame_count > 1) {

    elapsed_ms = (now.tv_sec - notif->last_time.tv_sec) * 1000 + (now.tv_nsec - notif->last_time.tv_nsec) / 1000000;

    if (elapsed_ms >= notif->ind.ms_per_frame) {

      XClearArea(dpy, notif->window, 0, 0, notif->txt_x, 0, False);

      XftDrawStringUtf8(notif->draw, notif->ind.color, notif->ind.font, notif->ind.x, notif->ind.y,
                        (FcChar8 *)notif->ind.frame, notif->ind.frame_size);

      indicator_step_frame(&notif->ind);
      notif->last_time = now;
    }
  }

  return true;
}
