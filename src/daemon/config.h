#ifndef MICRONOT_CONFIG_H
#define MICRONOT_CONFIG_H

#define XINI_ENUMS XINI_ENUM(origin, ORIGIN_VALUES)

#define ORIGIN_VALUES                                                                                                  \
  XINI_ENUM_VAL(UNOT_ORIGIN_TOP_RIGHT, "top-right")                                                                    \
  XINI_ENUM_VAL(UNOT_ORIGIN_TOP_LEFT, "top-left")                                                                      \
  XINI_ENUM_VAL(UNOT_ORIGIN_BOTTOM_RIGHT, "bottom-right")                                                              \
  XINI_ENUM_VAL(UNOT_ORIGIN_BOTTOM_LEFT, "bottom-left")

#define XINI_USER_TYPES                                                                                                \
  XINI_USER_TYPE(unsigned long, color)                                                                                 \
  XINI_USER_TYPE(                                                                                                      \
      struct {                                                                                                         \
        const char *address;                                                                                           \
        uint16_t port;                                                                                                 \
      },                                                                                                               \
      address)

#define XINI_SECTIONS                                                                                                  \
  XINI_STATIC_SECTION(global, GLOBAL_ENTRIES)                                                                          \
  XINI_DYNAMIC_SECTION(indicators)

#define GLOBAL_ENTRIES(S)                                                                                              \
  XINI_ENTRY(S, xini_enum_origin, origin, UNOT_ORIGIN_BOTTOM_RIGHT)                                                    \
  XINI_ENTRY(S, xini_int, x_padding, 2)                                                                                \
  XINI_ENTRY(S, xini_int, y_padding, 2)                                                                                \
  XINI_ENTRY(S, xini_int, x_offset, 5)                                                                                 \
  XINI_ENTRY(S, xini_int, y_offset, 5)                                                                                 \
  XINI_ENTRY(S, xini_int, spacing, 2)                                                                                  \
  XINI_ENTRY(S, xini_int, border_size, 2)                                                                              \
  XINI_ENTRY(S, xini_int, gap_size, 5)                                                                                 \
  XINI_ENTRY(S, xini_int, timeout, 5)                                                                                  \
  XINI_ENTRY(S, xini_dbl, indicator_size, 10.0)                                                                        \
  XINI_ENTRY(S, xini_str, font, "monospace:size=9")                                                                    \
  XINI_ENTRY(S, xini_user_color, bg_color, 0x000000)                                                                   \
  XINI_ENTRY(S, xini_user_color, text_color, 0xFFFFFF)                                                                 \
  XINI_ENTRY(S, xini_user_color, indicator_color, 0xFFFFFF)                                                            \
  XINI_ENTRY(S, xini_user_color, border_color, 0xFFFFFF)                                                               \
  XINI_ENTRY(S, xini_user_address, bind_to_address, ((xini_user_address){"/tmp/unot.sock", 0}))

#include <xini.h>

typedef struct _xini_config Config;

#endif
