// MATCH: exact
// Oracle function at virtual address 0x0041dcd0.

extern short player_team;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_grouped_number();
unsigned int FUN_0041ddc0(unsigned int param_1, int person);
int FUN_0041de80(unsigned int team, int role);
int FUN_0041e0c0(unsigned int team, int param_2);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void FUN_0041dcd0(unsigned char param_1)
{
    struct {
        int first;
        int width;
        unsigned int text;
    } f;

    f.first = FUN_0041ddc0((int)staff_kind, page_subject);
    f.width = 0xf4;
    restore_area(0x6e, 0xe9, 0x19, 0x11);
    restore_area(f.width, 0xe9, 0x13a - f.width, 0x11);
    text_colour = 0xb;
    f.text = FUN_0041de80((int)player_team, (int)staff_kind);
    draw_number(f.text, 0x6e, 0xec, 0);
    draw_grouped_number(f.first + FUN_0041e0c0((int)player_team, (int)staff_kind), f.width, 0xec, 0);
    if ((param_1 & 2) == 2) {
        refresh_area(0x6e, 0xef, 0x126, 0xfa);
    }
}
