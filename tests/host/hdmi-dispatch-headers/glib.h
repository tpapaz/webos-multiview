#pragma once
#include "../context-dispatch-headers/glib.h"
#include <cstdint>
using gint64 = int64_t;
extern "C" {
gint64 g_get_monotonic_time();
GSource* g_timeout_source_new(unsigned int);
void g_source_destroy(GSource*);
int g_main_context_is_owner(GMainContext*);
}
