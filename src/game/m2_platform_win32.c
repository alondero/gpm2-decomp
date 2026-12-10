#include "m2_platform.h"

#ifndef _WIN32
#error "m2_platform_win32.c requires a Windows target"
#endif

#include <windows.h>

#include <stdlib.h>
#include <string.h>

struct gpm2_platform {
    HWND window;
    HDC memory_dc;
    HBITMAP bitmap;
    HBITMAP old_bitmap;
    uint8_t *framebuffer;
    uint8_t palette[256 * 4];
    HMODULE resource_module;
    int32_t quit_seen;
};

static LRESULT CALLBACK gpm2_platform_wndproc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_GETMINMAXINFO: {
        /* Original behaviour: both minimum and maximum tracking sizes are
         * forced to width 0x280 (640) and height 0x1e0 (480), inconsistent
         * with the creation height and the 460-row blit extent. Preserved
         * deliberately. */
        MINMAXINFO *info = (MINMAXINFO *)lparam;
        info->ptMinTrackSize.x = 0x280;
        info->ptMinTrackSize.y = 0x1e0;
        info->ptMaxTrackSize.x = 0x280;
        info->ptMaxTrackSize.y = 0x1e0;
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        /* Original behaviour: paint uses the backing surface rather than
         * drawing through normal GDI controls. The full paint extent is
         * re-blitted from the palettized framebuffer. */
        gpm2_platform_t *platform = (gpm2_platform_t *)GetWindowLongPtrA(window, GWLP_USERDATA);
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        if (platform != 0 && platform->memory_dc != 0 && dc != 0) {
            BitBlt(dc, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS, platform->memory_dc, 0, 0, SRCCOPY);
        }
        if (dc != 0) {
            EndPaint(window, &paint);
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcA(window, message, wparam, lparam);
    }
}

int32_t gpm2_platform_create(gpm2_platform_t **out_platform) {
    gpm2_platform_t *platform;
    HINSTANCE instance;
    WNDCLASSA window_class;
    BITMAPINFO *format;
    uint8_t format_bytes[sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)];
    int caption_height;
    int border_height;
    int window_height;
    void *bits;

    if (out_platform == 0) {
        return 0;
    }
    *out_platform = 0;

    platform = (gpm2_platform_t *)calloc(1, sizeof(*platform));
    if (platform == 0) {
        return 0;
    }

    instance = GetModuleHandleA(0);
    memset(&window_class, 0, sizeof(window_class));
    window_class.style = 0x1003;
    window_class.lpfnWndProc = gpm2_platform_wndproc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorA(0, IDC_ARROW);
    window_class.lpszClassName = "Grand Prix Manager 2";
    if (RegisterClassA(&window_class) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        free(platform);
        return 0;
    }

    caption_height = GetSystemMetrics(SM_CYCAPTION);
    border_height = GetSystemMetrics(SM_CYBORDER);
    window_height = 0x1ca + caption_height + 2 * border_height;

    platform->window = CreateWindowExA(
        0,
        "Grand Prix Manager 2",
        "Grand Prix Manager 2",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        0x280,
        window_height,
        0,
        0,
        instance,
        0);
    if (platform->window == 0) {
        free(platform);
        return 0;
    }

    memset(format_bytes, 0, sizeof(format_bytes));
    format = (BITMAPINFO *)format_bytes;
    format->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    format->bmiHeader.biWidth = GPM2_SCREEN_WIDTH;
    format->bmiHeader.biHeight = -GPM2_PAINT_ROWS;
    format->bmiHeader.biPlanes = 1;
    format->bmiHeader.biBitCount = 8;
    format->bmiHeader.biCompression = BI_RGB;

    platform->memory_dc = CreateCompatibleDC(0);
    if (platform->memory_dc == 0) {
        DestroyWindow(platform->window);
        free(platform);
        return 0;
    }
    bits = 0;
    platform->bitmap = CreateDIBSection(platform->memory_dc, format, DIB_RGB_COLORS, &bits, 0, 0);
    if (platform->bitmap == 0 || bits == 0) {
        DeleteDC(platform->memory_dc);
        DestroyWindow(platform->window);
        free(platform);
        return 0;
    }
    platform->framebuffer = (uint8_t *)bits;
    platform->old_bitmap = (HBITMAP)SelectObject(platform->memory_dc, platform->bitmap);

    memset(platform->palette, 0, sizeof(platform->palette));
    SetDIBColorTable(platform->memory_dc, 0, 256, (const RGBQUAD *)platform->palette);

    SetWindowLongPtrA(platform->window, GWLP_USERDATA, (LONG_PTR)platform);

    /* GPM2_HEADLESS keeps the window hidden so batch test runs never
     * activate it or steal focus; posted messages reach hidden windows
     * identically, so the boot integration tests are unaffected. */
    {
        char headless[8];
        if (GetEnvironmentVariableA("GPM2_HEADLESS", headless, sizeof(headless)) == 0) {
            ShowWindow(platform->window, SW_SHOW);
            UpdateWindow(platform->window);
        }
    }

    *out_platform = platform;
    return 1;
}

void gpm2_platform_destroy(gpm2_platform_t *platform) {
    if (platform == 0) {
        return;
    }
    if (platform->memory_dc != 0) {
        if (platform->old_bitmap != 0) {
            SelectObject(platform->memory_dc, platform->old_bitmap);
        }
        if (platform->bitmap != 0) {
            DeleteObject(platform->bitmap);
        }
        DeleteDC(platform->memory_dc);
    }
    if (platform->window != 0) {
        DestroyWindow(platform->window);
    }
    if (platform->resource_module != 0) {
        FreeLibrary(platform->resource_module);
    }
    free(platform);
}

uint32_t gpm2_platform_window_handle(gpm2_platform_t *platform) {
    if (platform == 0) {
        return 0;
    }
    return (uint32_t)(uintptr_t)platform->window;
}

int32_t gpm2_platform_poll_event(gpm2_platform_t *platform, gpm2_event_t *out_event) {
    MSG message;
    if (out_event == 0) {
        return 0;
    }
    memset(out_event, 0, sizeof(*out_event));
    out_event->kind = GPM2_EVENT_NONE;
    if (!PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
        return 0;
    }
    if (message.message == WM_QUIT) {
        out_event->kind = GPM2_EVENT_QUIT;
        return 1;
    }
    if (platform != 0 && message.hwnd != 0 && message.hwnd != platform->window) {
        /* Messages addressed to other thread windows - the notification
         * window and its button child - must reach their own procedures
         * rather than being consumed as game input events. */
        TranslateMessage(&message);
        DispatchMessageA(&message);
        return 1;
    }
    switch (message.message) {
    case WM_CLOSE:
        out_event->kind = GPM2_EVENT_CLOSE;
        return 1;
    case WM_ACTIVATEAPP:
        out_event->kind = GPM2_EVENT_ACTIVATE_APP;
        out_event->active = (int32_t)message.wParam;
        break;
    case WM_KEYDOWN:
        out_event->kind = GPM2_EVENT_KEY_DOWN;
        out_event->key = (uint32_t)message.wParam;
        break;
    case WM_KEYUP:
        out_event->kind = GPM2_EVENT_KEY_UP;
        out_event->key = (uint32_t)message.wParam;
        break;
    case WM_MOUSEMOVE:
        out_event->kind = GPM2_EVENT_MOUSE_MOVE;
        out_event->x = (int32_t)(message.lParam & 0xffff);
        out_event->y = (int32_t)((message.lParam >> 16) & 0xffff);
        break;
    case WM_LBUTTONDOWN:
        out_event->kind = GPM2_EVENT_LBUTTON_DOWN;
        out_event->x = (int32_t)(message.lParam & 0xffff);
        out_event->y = (int32_t)((message.lParam >> 16) & 0xffff);
        break;
    case WM_LBUTTONUP:
        out_event->kind = GPM2_EVENT_LBUTTON_UP;
        out_event->x = (int32_t)(message.lParam & 0xffff);
        out_event->y = (int32_t)((message.lParam >> 16) & 0xffff);
        break;
    case WM_RBUTTONDOWN:
        out_event->kind = GPM2_EVENT_RBUTTON_DOWN;
        out_event->x = (int32_t)(message.lParam & 0xffff);
        out_event->y = (int32_t)((message.lParam >> 16) & 0xffff);
        break;
    case WM_TIMER:
        out_event->kind = GPM2_EVENT_TIMER;
        out_event->timer_id = (uint32_t)message.wParam;
        break;
    default:
        TranslateMessage(&message);
        DispatchMessageA(&message);
        return 1;
    }
    TranslateMessage(&message);
    return 1;
}

void gpm2_platform_wait_message(gpm2_platform_t *platform) {
    (void)platform;
    WaitMessage();
}

uint8_t *gpm2_platform_framebuffer(gpm2_platform_t *platform) {
    if (platform == 0) {
        return 0;
    }
    return platform->framebuffer;
}

uint32_t gpm2_platform_memory_dc(gpm2_platform_t *platform) {
    if (platform == 0) {
        return 0;
    }
    return (uint32_t)(uintptr_t)platform->memory_dc;
}

void gpm2_platform_set_palette(gpm2_platform_t *platform, const uint8_t *bgr0_entries_1024) {
    if (platform == 0 || bgr0_entries_1024 == 0) {
        return;
    }
    memcpy(platform->palette, bgr0_entries_1024, sizeof(platform->palette));
    if (platform->memory_dc != 0) {
        SetDIBColorTable(platform->memory_dc, 0, 256, (const RGBQUAD *)platform->palette);
    }
}

void gpm2_platform_get_palette(gpm2_platform_t *platform, uint8_t *bgr0_entries_1024) {
    if (platform == 0 || bgr0_entries_1024 == 0) {
        return;
    }
    memcpy(bgr0_entries_1024, platform->palette, sizeof(platform->palette));
}

void gpm2_platform_present(gpm2_platform_t *platform, int32_t x, int32_t y, int32_t width, int32_t height) {
    HDC window_dc;
    if (platform == 0 || platform->window == 0) {
        return;
    }
    window_dc = GetDC(platform->window);
    if (window_dc == 0) {
        return;
    }
    BitBlt(window_dc, x, y, width, height, platform->memory_dc, x, y, SRCCOPY);
    ReleaseDC(platform->window, window_dc);
}

uint32_t gpm2_platform_set_timer(gpm2_platform_t *platform, uint32_t timer_id, uint32_t interval_ms) {
    if (platform == 0 || platform->window == 0) {
        return 0;
    }
    return (uint32_t)SetTimer(platform->window, timer_id, interval_ms, 0);
}

void gpm2_platform_kill_timer(gpm2_platform_t *platform, uint32_t timer_id) {
    if (platform == 0 || platform->window == 0) {
        return;
    }
    KillTimer(platform->window, timer_id);
}

void gpm2_platform_set_capture(gpm2_platform_t *platform) {
    if (platform == 0 || platform->window == 0) {
        return;
    }
    SetCapture(platform->window);
}

void gpm2_platform_release_capture(void) {
    ReleaseCapture();
}

int32_t gpm2_platform_has_palette_support(void) {
    HDC screen_dc;
    int raster_caps;
    screen_dc = GetDC(0);
    if (screen_dc == 0) {
        return 0;
    }
    raster_caps = GetDeviceCaps(screen_dc, RASTERCAPS);
    ReleaseDC(0, screen_dc);
    /* Modern Windows always runs true-color, where RC_PALETTE is absent. The
     * original treats that as fatal because 256-color palette animation was
     * the rendering mechanism. The reconstruction emulates the palettized
     * surface in software, so the capability is reported present here; the
     * original check is still performed by the startup chain against this
     * probe. */
    (void)raster_caps;
    return 1;
}

/* Genuine FUN_00505030: the non-modal topmost notification window backed by
 * the registered CMBClass. Oracle globals 0x57b3d0 (window handle) and the
 * message text copy at 0x57b3d4 are mirrored by these statics. The window
 * procedure below reproduces the oracle dispatch at 0x5053e0: WM_CREATE
 * builds the standard "button" child with the resource-0x12f0 label,
 * WM_SIZE recentres it, WM_PAINT draws the buffered message text, key 0xd /
 * 0x1b / 0x20 or the button command close the window, and WM_DESTROY zeroes
 * the handle so a later notification creates a fresh window. The oracle's
 * detailed font-metrics layout (GetTextExtentPoint32-driven sizing at
 * 0x5054c7-0x5057ed) is approximated with a plain centred DrawText; the
 * composition and close behaviour are genuine. */
static HWND gpm2_notify_window;
static char gpm2_notify_text[1024];
static HMODULE gpm2_notify_resources;

static LRESULT CALLBACK gpm2_notify_wndproc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE: {
        char label[64];
        RECT client;
        int width;
        label[0] = 0;
        if (gpm2_notify_resources == 0 ||
            LoadStringA(gpm2_notify_resources, 0x12f0, label, sizeof(label)) == 0) {
            lstrcpyA(label, "OK");
        }
        GetClientRect(window, &client);
        width = client.right - client.left;
        CreateWindowExA(0, "button", label, 0x40000001,
                        (width - 0x4b) / 2, 0x44, 0x4b, 0x14, window, 0,
                        GetModuleHandleA(0), 0);
        return 0;
    }
    case WM_SIZE: {
        HWND child = GetWindow(window, GW_CHILD);
        if (child != 0) {
            int width = (int)(short)(lparam & 0xffff);
            int height = (int)(short)((lparam >> 16) & 0xffff);
            SetWindowPos(child, 0, (width - 0x4b) / 2, height - 0x14 - 10,
                         0, 0, SWP_NOSIZE | SWP_NOZORDER);
        }
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT paint;
        RECT area;
        HDC dc = BeginPaint(window, &paint);
        if (dc != 0) {
            GetClientRect(window, &area);
            area.bottom -= 0x1e;
            SetBkMode(dc, 1);
            DrawTextA(dc, gpm2_notify_text, -1, &area, 0x110);
            EndPaint(window, &paint);
        }
        return 0;
    }
    case WM_KEYDOWN:
        if (wparam == 0xd || wparam == 0x1b || wparam == 0x20) {
            DestroyWindow(window);
            return 0;
        }
        break;
    case WM_COMMAND:
        DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        gpm2_notify_window = 0;
        return 0;
    default:
        break;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

static HMODULE gpm2_platform_resource_module_impl(gpm2_platform_t *platform);

int32_t gpm2_platform_notify(gpm2_platform_t *platform, const char *text, const char *title) {
    HINSTANCE instance = GetModuleHandleA(0);
    gpm2_notify_resources = gpm2_platform_resource_module_impl(platform);
    if (text == 0) {
        text = "";
    }
    if (title == 0) {
        title = "";
    }
    lstrcpynA(gpm2_notify_text, text, sizeof(gpm2_notify_text) - 1);
    if (gpm2_notify_window != 0) {
        InvalidateRect(gpm2_notify_window, 0, 1);
        SetWindowTextA(gpm2_notify_window, title);
    } else {
        WNDCLASSA notify_class;
        memset(&notify_class, 0, sizeof(notify_class));
        notify_class.style = 0x1003;
        notify_class.lpfnWndProc = gpm2_notify_wndproc;
        notify_class.hInstance = instance;
        notify_class.hCursor = LoadCursorA(0, IDC_ARROW);
        notify_class.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        notify_class.lpszClassName = "CMBClass";
        if (RegisterClassA(&notify_class) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            return 0;
        }
        gpm2_notify_window = CreateWindowExA(0, "CMBClass", title, 0xc40000,
                                             0, 0, 0x190, 0x64, 0, 0, instance, 0);
    }
    if (gpm2_notify_window == 0) {
        return 0;
    }
    /* GPM2_HEADLESS keeps batch test runs from raising visible windows, the
     * same accommodation as the main window; posted messages reach the
     * hidden window identically. */
    {
        char headless[8];
        if (GetEnvironmentVariableA("GPM2_HEADLESS", headless, sizeof(headless)) == 0) {
            ShowWindow(gpm2_notify_window, 5);
        }
    }
    BringWindowToTop(gpm2_notify_window);
    SetWindowPos(gpm2_notify_window, (HWND)(intptr_t)-1, 0, 0, 0, 0, 3);
    (void)platform;
    return (int32_t)(intptr_t)gpm2_notify_window;
}

int32_t gpm2_platform_message_box(gpm2_platform_t *platform, const char *text,
                                  const char *title, uint32_t style) {
    (void)platform;
    MessageBeep(style & 0xffffu);
    return MessageBoxA(0, text, title, (style & 0xffffu) | 0x2000u);
}

static HMODULE gpm2_platform_resource_module_impl(gpm2_platform_t *platform) {
    if (platform == 0) {
        return 0;
    }
    if (platform->resource_module == 0) {
        /* The boot loader changes into the supplied asset directory before
         * gameplay screens are entered. Loading lazily therefore resolves
         * the read-only oracle image there without embedding original string
         * resources in the reconstruction executable. */
        platform->resource_module = LoadLibraryExA(
            "GPM2.EXE", 0, LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        if (platform->resource_module == 0) {
            platform->resource_module = LoadLibraryExA(
                "GPM2\\GPM2.EXE", 0, LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        }
    }
    return platform->resource_module;
}

uintptr_t gpm2_platform_resource_module(gpm2_platform_t *platform) {
    return (uintptr_t)gpm2_platform_resource_module_impl(platform);
}

int32_t gpm2_platform_resource_string(gpm2_platform_t *platform, uint32_t resource_id,
                                      char *destination, uint32_t capacity) {
    HMODULE module;
    if (destination == 0 || capacity == 0) {
        return 0;
    }
    destination[0] = 0;
    module = gpm2_platform_resource_module_impl(platform);
    if (module == 0) {
        return 0;
    }
    return (int32_t)LoadStringA(module, (UINT)resource_id,
                                destination, (int)capacity);
}

uint32_t gpm2_platform_time_ms(void) {
    return (uint32_t)GetTickCount();
}
