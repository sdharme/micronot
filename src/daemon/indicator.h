#ifndef MICRONOT_INDICATOR_H
#define MICRONOT_INDICATOR_H

#include <X11/Xft/Xft.h>
#include <stdbool.h>

#ifdef strstr
#undef strstr
#endif

typedef struct _xini_config Config;
typedef struct _ConfigIndicators ConfigIndicators;

typedef struct _Indicator {

  const char *str;

  const char *frame;
  size_t frame_size;

  XftFont *font;
  XftColor *color;

  u_int16_t frame_count;
  u_int16_t ms_per_frame;

  bool custom_string;
  bool custom_color;

  int x, y;

} Indicator;

static inline bool indicator_exists(Indicator *ind) { return ind->str; }

bool indicator_validate_cust_str(const char *str);
bool indicator_validate_name_str(const char *str);

bool indicator_init_str(Display *dpy, Config *config,
                        ConfigIndicators *indicators, Indicator *ind,
                        const char *str);
void indicator_free_str(Display *dpy, Indicator *ind);

void indicator_step_frame(Indicator *ind);

#endif
