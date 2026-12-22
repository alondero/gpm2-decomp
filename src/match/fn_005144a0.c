// MATCH: exact
// Oracle function at virtual address 0x005144a0.

extern char text_colour;
extern int page_choice_3;
void restore_area();
int FUN_00514530();
int sprintf();
void draw_text();
void show_area();

void FUN_005144a0(int redraw)
{
    struct {
        int value;
        char text[100];
    } aa;

    if (redraw != 0) {
        restore_area(0xfb, 0x72, 0x16, 0x10);
    }
    text_colour = 0xb;
    aa.value = FUN_00514530(page_choice_3);
    sprintf(aa.text, "%d", aa.value);
    draw_text(aa.text, 0xfb, 0x72, 0);
    if (redraw != 0) {
        show_area(0xfb, 0x72, 0x16, 0x10);
    }
}
