// MATCH: exact
// Oracle function at virtual address 0x004253d0.

extern int DAT_006b7430;
extern int DAT_006b7434;
extern char DAT_006b7438;
int fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void FUN_004253d0(int x, int y, int width, int height, int value, int param_6,
    int drawn)
{
    struct {
        int iVar2;
        int local_c;
        int iVar1;
    } s;

    s.iVar1 = width + x - 2;
    s.iVar2 = width - 5;
    if (*(int *)(&DAT_006b7438 + param_6 * 4) != 0) {
        s.local_c = ((value - (&DAT_006b7430)[param_6]) * s.iVar2) / *(int *)(&DAT_006b7438 + param_6 * 4)
            ;
        s.local_c = (s.local_c < s.iVar2 ? s.local_c : s.iVar2) > 0 ? (s.local_c < s.iVar2 ? s.local_c : s.iVar2) : 0;
    }
    else {
        if (value >= (int)(&DAT_006b7434)[param_6]) {
            s.local_c = s.iVar2;
        }
        else {
            s.local_c = 0;
        }
    }
    restore_area(x, y, width, height);
    if (drawn != 0) {
        fill_rectangle(s.iVar1 - s.local_c, y + 2, s.iVar1 + 1, height + y - 2, 0xe0);
        draw_bevel(s.iVar1 - s.local_c, y + 1, s.iVar1 + 1, height + y - 1, 10, 10, 0);
    }
}
