// MATCH: exact
// Oracle function at virtual address 0x004d6ed0.

extern int saved_screen;
extern int framebuffer;
extern int clear_screen();
extern int show_area();
extern int wait_for_network();
extern int abs();
extern double acos();
extern double asin();
extern double cos();
extern double sin();
extern double sqrt();

void FUN_004d6ed0(void)
{
    int unread_9;
    char root_a[4];
    double unread_n;
    int local_7;
    int unread_m;
    int the_unread;
    char local_33[4];
    char local_4[4];
    char local_3[4];
    double local_2c;
    char local_13[4];
    int local_31;
    int local_5;
    double local_20;
    int unread_8;
    int the_screen;
    char local_14[4];
    char local_18[4];
    int unread_a;
    double local_1;
    int unread_2;
    char angle[4];
    int this_unread;
    double local_8;
    int unread_6;
    int local_19;

    the_screen = framebuffer;
    return;
    *(int *)local_14 = 0;
    unread_9 = 0x40740000;
    *(int *)local_18 = 0;
    unread_m = 0x406b8000;
    *(int *)local_4 = 0x31e32a1c;
    the_unread = 0x404ca5dc;
    this_unread = -0x6c5622db;
    unread_6 = 0x3f91df46;
    *(int *)local_13 = 0;
    unread_8 = 0;
    for (; *(double *)local_13 < 10.0; *(double *)local_13 = *(double *)local_13 + 1.0) {
        clear_screen(0xa);
        local_7 = 0;
        *(int *)local_3 = 0;
        unread_2 = 0;
        for (; *(double *)local_3 < 400.0; *(double *)local_3 = *(double *)local_3 + 1.0) {
            *(int *)local_33 = 0;
            unread_a = 0;
            for (; *(double *)local_33 < 640.0; *(double *)local_33 = *(double *)local_33 + 1.0) {
                local_20 = (double)abs((int)(*(double *)local_33 - *(double *)local_14));
                local_1 = (double)abs((int)(*(double *)local_3 - *(double *)local_18));
                *(double *)root_a = local_20 * local_20 + local_1 * local_1;
                *(double *)root_a = sqrt(*(int *)root_a, local_31);
                *(double *)angle = asin(local_1 / *(double *)root_a);
                unread_n = acos(local_20 / *(double *)root_a);
                *(double *)angle = *(double *)local_13 * *(double *)local_4 + *(double *)angle;
                local_1 = sin(*(int *)angle, local_19) * *(double *)root_a;
                local_20 = cos(*(int *)angle, local_19) * *(double *)root_a;
                local_8 = local_20 + *(double *)local_14;
                local_2c = local_1 + *(double *)local_18;
                if (local_8 < 0.0 || local_2c < 0.0 || local_8 > 640.0 || local_2c > 400.0) {
                }
                else {
                    local_5 = (int)local_2c * 0x280;
                    local_5 += (int)local_8;
                    *(char *)(local_5 + the_screen) = *(char *)(local_7 + saved_screen);
                }
                local_7++;
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        wait_for_network(0xa);
    }
}
