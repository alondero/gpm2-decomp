// MATCH: exact
// Oracle function at virtual address 0x0041dcd0.

extern short player_team;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_grouped_number();
unsigned int staff_salary(unsigned int kind, int person);
int count_assistants(unsigned int team, int role);
int assistants_salaries(unsigned int team, int kind);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_department_wages(unsigned char redraw)
{
    int first_7;
    int the_width;
    unsigned int the_text;

    first_7 = staff_salary((int)staff_kind, page_subject);
    the_width = 0xf4;
    restore_area(0x6e, 0xe9, 0x19, 0x11);
    restore_area(the_width, 0xe9, 0x13a - the_width, 0x11);
    text_colour = 0xb;
    the_text = count_assistants((int)player_team, (int)staff_kind);
    draw_number(the_text, 0x6e, 0xec, 0);
    draw_grouped_number(first_7 + assistants_salaries((int)player_team, (int)staff_kind), the_width, 0xec, 0);
    if ((redraw & 2) == 2) {
        refresh_area(0x6e, 0xef, 0x126, 0xfa);
    }
}
