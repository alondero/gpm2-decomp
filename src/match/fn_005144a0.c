// MATCH: exact
// Oracle function at virtual address 0x005144a0.

extern char text_colour;
extern int DAT_0069c99c;
void restore_area();
int FUN_00514530();
int sprintf();
void draw_text();
void show_area();

void FUN_005144a0(int param_1)
{
    struct {
        int value;
        char text[100];
    } aa;

    if (param_1 != 0) {
        restore_area(0xfb, 0x72, 0x16, 0x10);
    }
    text_colour = 0xb;
    aa.value = FUN_00514530(DAT_0069c99c);
    sprintf(aa.text, "%d", aa.value);
    draw_text(aa.text, 0xfb, 0x72, 0);
    if (param_1 != 0) {
        show_area(0xfb, 0x72, 0x16, 0x10);
    }
}
