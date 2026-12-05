#ifndef MICRONOT_NHELP_H
#define MICRONOT_NHELP_H

#include "notification.h"

void nhelp_calculate_layout(Display *dpy, Config *config, Notification *target);
void nhelp_calculate_position(Display *dpy, Config *config, Notification *prev, Notification *target);

#endif // MICRONOT_NHELP_H
