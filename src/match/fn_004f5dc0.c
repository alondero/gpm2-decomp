// MATCH: exact
// Oracle function at virtual address 0x004f5dc0.

int window_with_handle(int handle);
int redraw_current_window(void);
int push_window(int window);
int pop_window(void);

void redraw_window_with_handle(unsigned int handle)
{
    int this_object;
    int this_refresh;

    this_object = window_with_handle(handle);
    this_refresh = 1;
    if (this_object != -1) {
        if (push_window(this_object) == -1) {
            this_refresh = 0;
        }
        redraw_current_window();
        if (this_refresh != 0) {
            pop_window();
        }
        return;
    }
}
