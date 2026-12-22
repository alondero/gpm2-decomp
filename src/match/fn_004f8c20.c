// MATCH: exact
// Oracle function at virtual address 0x004f8c20.

extern int windows_shown_count;
extern char windows_are_shown;

void raise_windows_count()
{
    if (++windows_shown_count >= 0) {
        windows_are_shown = 1;
    } else {
        windows_are_shown = 0;
    }
}
