#include "utils.h"
#include <errno.h>
#include <stdint.h>
#include <time.h>

bool utils_parse_ul(const char *str, unsigned long *res, int base) {

  assert(str && *str && "utils_parse_ul: str is NULL or empty");
  assert(res && "utils_parse_ul: res is NULL");

  char *endptr = NULL;
  errno = 0;

  unsigned long val = strtoul(str, &endptr, base);

  if (errno == ERANGE || *endptr != '\0')
    return false;

  *res = val;
  return true;
}

bool utils_parse_u16(const char *str, uint16_t *res, int base) {

  assert(res && "utils_parse_u16: res is NULL");

  unsigned long val;
  if (!utils_parse_ul(str, &val, base))
    return false;

  if (val > UINT16_MAX)
    return false;

  *res = (uint16_t)val;
  return true;
}

bool utils_parse_dbl(const char *str, double *res) {

  assert(str && *str && "utils_parse_ul: str is NULL or empty");
  assert(res && "utils_parse_ul: res is NULL");

  char *endptr = NULL;
  errno = 0;

  double val = strtod(str, &endptr);

  if (errno == ERANGE || *endptr != '\0')
    return false;

  *res = val;
  return true;
}

XftColor *utils_allocate_color(Display *dpy, unsigned long color,
                               XftColor *res) {

  XRenderColor xrcolor = {.red = ((color >> 16) & 0xff) * 257,
                          .green = ((color >> 8) & 0xff) * 257,
                          .blue = (color & 0xff) * 257,
                          .alpha = 0xffff};

  int scr_nbr = DefaultScreen(dpy);

  if (!res)
    res = malloc(sizeof(XftColor));

  XftColorAllocValue(dpy, DefaultVisual(dpy, scr_nbr),
                     DefaultColormap(dpy, scr_nbr), &xrcolor, res);

  return res;
}

void utils_deallocate_color(Display *dpy, XftColor *color) {

  XftColorFree(dpy, DefaultVisual(dpy, DefaultScreen(dpy)),
               DefaultColormap(dpy, DefaultScreen(dpy)), color);
  free(color);
}
