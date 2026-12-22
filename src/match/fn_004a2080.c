// MATCH: exact
// Oracle function at virtual address 0x004a2080.

void hide_windows();
int palette_is_black();
void fade_to_black();
void show_windows();

void change_screen(void (*param_1)(), int param_2)
{
    hide_windows();
    if (palette_is_black() != 0) {
        (*param_1)();
    } else {
        fade_to_black(param_1);
    }
    if (param_2 != 0) {
        show_windows();
    }
}
