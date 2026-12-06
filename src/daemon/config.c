#define XINI_IMPLEMENTATION
#include "config.h"
#include "server.h"
#include "utils.h"

// color handlers
bool xini_user_parse_color(xini_user_color *dest, const char *src, bool reparse) {

  // color string: #RRGGBB

  (void)reparse;

  if (strlen(src) != 7 || *src != '#')
    return false;

  if (!utils_parse_ul(src + 1, dest, 16))
    return false;

  return true;
}

void xini_user_print_color(FILE *file, xini_user_color value) {

  (void)file;
  (void)value;
  assert(0 && "Not implemented");
}

void xini_user_free_color(xini_user_color *s) { (void)s; }

// address handlers
bool xini_user_parse_address(xini_user_address *dest, const char *src, bool reparse) {

  if (reparse)
    free((void *)dest->address);

  // UNIX domain socket path (/path/to/sock)
  if (src[0] == '/')
    return (dest->address = xini_strdup(src, -1));

  // INET socket address (address:port)
  const char *colon = strchr(src, ':');
  if (colon && colon != src && colon - src <= 15 && colon[1] && utils_parse_u16(colon + 1, &dest->port, 10))
    return (dest->address = xini_strdup(src, colon - src));

  return false;
}

void xini_user_print_address(FILE *file, xini_user_address value) {

  (void)file;
  (void)value;
  assert(0 && "Not implemented");
}

void xini_user_free_address(xini_user_address *s) { xini__free_str(&s->address); }

// indicators handler
bool xini_indicators_entry_handler(xini_context *ctx) {

  ServerCtx *sctx = ctx->userdata;
  const char *key = ctx->entry.key;
  const char *value = ctx->entry.value;

  if (!indicator_validate_cust_str(value)) {
    fprintf(stderr,
            "[unotd:config] WARN: ignored malformed indicator string '%s' "
            "at line no: %zu\n",
            key, ctx->line);
    return true; // ignore malformed indicators instead of hard error.
  }

  if (sctx->indicators.count >= sctx->indicators.capacity) {

    sctx->indicators.capacity = sctx->indicators.capacity == 0 ? 10 : sctx->indicators.capacity * 2;
    sctx->indicators.items = realloc(sctx->indicators.items, sctx->indicators.capacity * sizeof(char *));
    assert(sctx->indicators.items && "xini_indicators_entry_handler: failed reallocating");
  }

  size_t name_len = strlen(key) + 1;
  size_t istr_len = strlen(value) + 1;
  size_t idx = sctx->indicators.count;
  sctx->indicators.items[idx] = malloc(name_len + istr_len);

  assert(sctx->indicators.items[idx] && "xini_indicators_entry_handler: malloc failed");

  memcpy(sctx->indicators.items[idx], key, name_len);
  memcpy(sctx->indicators.items[idx] + name_len, value, istr_len);
  sctx->indicators.count++;

  return true;
}
