// MATCH: exact
// Oracle function at virtual address 0x0041d550.

extern char page_text;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern int page_subject;
extern char staff_kind;
extern char DAT_00715de8;
extern char DAT_00715dec;
extern char DAT_00715df0;
extern char DAT_00715df4;
int order_assistant_salaries(void);
int draw_term_values(void);
int draw_department_wages(unsigned char redraw);
int find_salary_ranges(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int atol();
int sprintf();

void set_salary_fields(int param_1)
{
    int i;

    i = 1;
    switch(staff_kind) {
    case 4:
        if (param_1 != 0) {
            for (i = 1; i < 6; i = i + 1) {
                *(long *)(&DAT_006b3d56 + (5 - i) * 4 + page_subject * 0x4c) = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, &DAT_00715de8,
                *(unsigned int *)(&DAT_006b3d56 + (5 - i) * 4 + page_subject * 0x4c));
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    case 5:
        if (param_1 != 0) {
            for (; i < 6; i = i + 1) {
                *(long *)(&DAT_006ac506 + (5 - i) * 4 + page_subject * 0x4c) = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, &DAT_00715dec,
                *(unsigned int *)(&DAT_006ac506 + (5 - i) * 4 + page_subject * 0x4c));
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    case 6:
        if (param_1 != 0) {
            for (; i < 6; i = i + 1) {
                *(long *)(&DAT_006ad176 + (5 - i) * 4 + page_subject * 0x4c) = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, &DAT_00715df0,
                *(unsigned int *)(&DAT_006ad176 + (5 - i) * 4 + page_subject * 0x4c));
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    case 7:
        if (param_1 != 0) {
            for (; i < 6; i = i + 1) {
                *(long *)(&DAT_0069d268 + (5 - i) * 4 + page_subject * 0x4e) = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, &DAT_00715df4,
                *(unsigned int *)(&DAT_0069d268 + (5 - i) * 4 + page_subject * 0x4e));
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    }
}
