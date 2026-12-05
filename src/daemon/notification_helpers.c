#include "notification_helpers.h"
#include "utils.h"

void _calculate_layout_woi(Display *dpy, Config *config, Notification *target) {

  int x_padding = config->global.x_padding;
  int y_padding = config->global.y_padding;

  XftFont *txt_font = target->txt_font;
  int txt_descent = txt_font->descent;
  int txt_height = txt_font->height;

  XGlyphInfo extents;
  XftTextExtentsUtf8(dpy, txt_font, (FcChar8 *)target->txt, strlen(target->txt), &extents);

  target->txt_x = x_padding;
  target->txt_y = y_padding + (txt_height - txt_descent);

  target->win_w = x_padding * 2 + extents.xOff;
  target->win_h = txt_height + y_padding * 2;
}

void _calculate_layout_ind(Display *dpy, Config *config, Notification *target) {

  int x_padding = config->global.x_padding;
  int y_padding = config->global.y_padding;
  int spacing = config->global.spacing;

  XftFont *ind_font = target->ind.font;
  XftFont *txt_font = target->txt_font;
  int txt_descent = txt_font->descent;
  int txt_height = txt_font->height;

  unsigned short ind_max_width = 0;
  unsigned short ind_max_height = 0;
  short ind_max_y = INT16_MIN;

  const char delim = *target->ind.str;
  const char *p = target->ind.str + 1;
  const char *end;
  while ((end = strchr(p, delim)) != NULL) {
    XGlyphInfo temp;
    XftTextExtentsUtf8(dpy, ind_font, (FcChar8 *)p, (size_t)(end - p), &temp);
    if (ind_max_width < temp.xOff)
      ind_max_width = temp.xOff;
    if (ind_max_height < temp.height)
      ind_max_height = temp.height;
    if (ind_max_y < temp.y)
      ind_max_y = temp.y;
    p = end + 1;
  }

  XGlyphInfo extents;
  XftTextExtentsUtf8(dpy, txt_font, (FcChar8 *)target->txt, strlen(target->txt), &extents);

  int content_h = MAX(txt_height, ind_max_height);

  target->ind.x = x_padding;
  target->ind.y = y_padding + (content_h - ind_max_height) / 2 + ind_max_y;

  target->txt_x = x_padding + spacing + ind_max_width;
  target->txt_y = y_padding + (content_h - txt_height) / 2 + (txt_height - txt_descent);

  target->win_w = x_padding * 2 + ind_max_width + spacing + extents.xOff;
  target->win_h = content_h + y_padding * 2;
}

void nhelp_calculate_layout(Display *dpy, Config *config, Notification *target) {

  if (indicator_exists(&target->ind))
    _calculate_layout_ind(dpy, config, target);
  else
    _calculate_layout_woi(dpy, config, target);
}

void nhelp_calculate_position(Display *dpy, Config *config, Notification *prev, Notification *target) {

  Screen *screen = DefaultScreenOfDisplay(dpy);

  const int bor = config->global.border_size;
  const int gap = config->global.gap_size;
  const int x_off = config->global.x_offset;
  const int y_off = config->global.y_offset;
  const int bw = 2 * bor;

  /* horizontal placement */
  if (config->global.origin == UNOT_ORIGIN_TOP_RIGHT || config->global.origin == UNOT_ORIGIN_BOTTOM_RIGHT) {
    target->win_x = screen->width - target->win_w - bw - x_off;
  } else {
    target->win_x = x_off;
  }

  /* vertical placement */
  switch (config->global.origin) {

  case UNOT_ORIGIN_TOP_RIGHT:
  case UNOT_ORIGIN_TOP_LEFT:
    target->win_y = prev ? prev->win_y + prev->win_h + bw + gap : y_off;
    break;

  case UNOT_ORIGIN_BOTTOM_RIGHT:
  case UNOT_ORIGIN_BOTTOM_LEFT:
    target->win_y = prev ? prev->win_y - gap - target->win_h - bw : screen->height - target->win_h - bw - y_off;
    break;
  }
}
