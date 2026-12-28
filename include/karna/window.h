#pragma once

#include <karna/math.h>

typedef struct KnWindow KnWindow;

u32           kn_window_get_id(const KnWindow *window);
const char*   kn_window_get_title(const KnWindow *window);
KnSize        kn_window_get_size(const KnWindow *window);
KnSize        kn_window_get_pixel_size(const KnWindow *window);
f32           kn_window_get_opacity(const KnWindow *window);

void          kn_window_set_title(KnWindow *window, const char *title);
void          kn_window_set_size(KnWindow *window, KnSize size);
void          kn_window_set_windowed(KnWindow *window, bool windowed);
void          kn_window_set_maximized(KnWindow *window, bool maximized);
void          kn_window_set_minimized(KnWindow *window, bool minimized);
void          kn_window_set_fullscreen(KnWindow *window, bool fullscreen);
void          kn_window_set_hidden(KnWindow *window, bool hidden);
void          kn_window_set_focusable(KnWindow *window, bool focusable);
void          kn_window_set_resizable(KnWindow *window, bool resizable);
void          kn_window_set_decorated(KnWindow *window, bool decorated);
void          kn_window_set_always_on_top(KnWindow *window, bool always_on_top);
void          kn_window_set_mouse_grabbed(KnWindow *window, bool grabbed);
void          kn_window_set_keyboard_grabbed(KnWindow *window, bool grabbed);
void          kn_window_set_relative_mouse(KnWindow *window, bool relative);

bool          kn_window_is_windowed(const KnWindow *window);
bool          kn_window_is_maximized(const KnWindow *window);
bool          kn_window_is_minimized(const KnWindow *window);
bool          kn_window_is_fullscreen(const KnWindow *window);
bool          kn_window_is_hidden(const KnWindow *window);
bool          kn_window_is_focusable(const KnWindow *window);
bool          kn_window_is_resizable(const KnWindow *window);
bool          kn_window_is_decorated(const KnWindow *window);
bool          kn_window_is_always_on_top(const KnWindow *window);
bool          kn_window_is_utility(const KnWindow *window);
bool          kn_window_is_transparent(const KnWindow *window);
bool          kn_window_is_high_pixel_density(const KnWindow *window);
bool          kn_window_is_mouse_grabbed(const KnWindow *window);
bool          kn_window_is_keyboard_grabbed(const KnWindow *window);
bool          kn_window_is_relative_mouse(const KnWindow *window);
