#ifndef MICRONOT_NOTIF_HELPERS_H
#define MICRONOT_NOTIF_HELPERS_H

#include "notification.h"

void nh_calculate_layout(Display *dpy, Config *config, Notification *target);
void nh_calculate_position(Display *dpy, Config *config, Notification *prev, Notification *target);

#endif // MICRONOT_NOTIF_HELPERS_H
