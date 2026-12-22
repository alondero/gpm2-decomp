// MATCH: exact
// Oracle function at virtual address 0x004f86d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned char window_stack;
extern unsigned char window_stack_dc;
extern unsigned char window_stack_framebuffer;
extern unsigned char window_stack_saved_screen;
extern unsigned char window_stack_handle;
extern int saved_screen;
extern int framebuffer;
extern int memory_dc;
extern int window_handle;
extern int current_window;
extern unsigned char window_stack_depth;
int restore_window(int window);

int push_window(unsigned int window)
{
    if ((window_stack_depth == 10) || (window == -1)) {
        if (window_stack_depth == 10) {
            MessageBeep(0x10);
        }
        return -1;
    }
    *(unsigned int *)(&window_stack_handle + (unsigned int)window_stack_depth * 4) = window_handle;
    *(unsigned int *)(&window_stack_dc + (unsigned int)window_stack_depth * 4) = memory_dc;
    *(unsigned int *)(&window_stack_framebuffer + (unsigned int)window_stack_depth * 4) = framebuffer;
    *(unsigned int *)(&window_stack_saved_screen + (unsigned int)window_stack_depth * 4) = saved_screen;
    *(int *)(&window_stack + (unsigned int)window_stack_depth * 4) = current_window;
    current_window = window;
    window_handle = windows[window].handle;
    memory_dc = windows[window].memory_dc;
    framebuffer = windows[window].framebuffer;
    saved_screen = windows[window].saved_screen;
    restore_window(window);
    window_stack_depth++;

    return window;
}
