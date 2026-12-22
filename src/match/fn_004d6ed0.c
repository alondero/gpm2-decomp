// MATCH: exact
// Oracle function at virtual address 0x004d6ed0.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int saved_screen;
extern int framebuffer;
extern double DAT_007140d8;
extern double DAT_007140e0;
extern double DAT_007140e8;
extern double DAT_007140f0;
extern double DAT_007140f8;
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
    int local_31;
    int local_12;
    char local_26[4];
    int local_78;
    char local_33[4];
    char local_25[4];
    double local_24;
    int local_17;
    int local_5;
    int local_27;
    char local_18[4];
    double local_1;
    int local_6;
    double local_20;
    int local_29;
    int local_2;
    int local_9;
    char local_4[4];
    int local_7;
    int the_screen;
    char local_14[4];
    char local_3[4];
    char local_13[4];
    int local_19;
    double local_2c;
    double local_8;

    the_screen = framebuffer;
    return;
    *(int *)local_14 = 0;
    local_9 = 0x40740000;
    *(int *)local_18 = 0;
    local_17 = 0x406b8000;
    *(int *)local_4 = 0x31e32a1c;
    local_29 = 0x404ca5dc;
    local_78 = -0x6c5622db;
    local_6 = 0x3f91df46;
    *(int *)local_13 = 0;
    local_12 = 0;
    for (; *(double *)local_13 < DAT_007140e8; *(double *)local_13 = *(double *)local_13 + DAT_007140e0) {
        clear_screen(0xa);
        local_7 = 0;
        *(int *)local_3 = 0;
        local_2 = 0;
        for (; *(double *)local_3 < DAT_007140f0; *(double *)local_3 = *(double *)local_3 + DAT_007140e0) {
            *(int *)local_33 = 0;
            local_27 = 0;
            for (; *(double *)local_33 < DAT_007140f8; *(double *)local_33 = *(double *)local_33 + DAT_007140e0) {
                local_20 = (double)abs((int)(*(double *)local_33 - *(double *)local_14));
                local_1 = (double)abs((int)(*(double *)local_3 - *(double *)local_18));
                *(double *)local_26 = local_20 * local_20 + local_1 * local_1;
                *(double *)local_26 = sqrt(*(int *)local_26, local_31);
                *(double *)local_25 = asin(local_1 / *(double *)local_26);
                local_24 = acos(local_20 / *(double *)local_26);
                *(double *)local_25 = *(double *)local_13 * *(double *)local_4 + *(double *)local_25;
                local_1 = sin(*(int *)local_25, local_19) * *(double *)local_26;
                local_20 = cos(*(int *)local_25, local_19) * *(double *)local_26;
                local_8 = local_20 + *(double *)local_14;
                local_2c = local_1 + *(double *)local_18;
                if (local_8 < DAT_007140d8 || local_2c < DAT_007140d8 || local_8 > DAT_007140f8 || local_2c > DAT_007140f0) {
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
