// MATCH: exact
// Oracle function at virtual address 0x00458b00.

extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_006dfb10;
int FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);

void FUN_00458b00(int param_1, int param_2)
{
    struct {
        int temp;
        int y;
        int x;
        int part;
    } f;

    f.x = *(int *)(&DAT_00692f74 + param_1 * 0x40);
    f.y = *(int *)(&DAT_00692f78 + param_1 * 0x40);
    f.part = 0xc;
    if (((int)(short)DAT_00645d02 == 5) || ((int)(short)DAT_00645d02 == 7)) {
        param_2 = param_2 + 1;
        f.x = f.x - 0x20;
    }
    f.x = f.x + 0x20;
    f.temp = f.part;
    f.part = f.part + 1;
    FUN_004097f0(f.temp, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    while (0 < --param_2) {
        f.x = f.x + 0x20;
        FUN_004097f0(f.part, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    }
    f.x = f.x + 0x20;
    FUN_004097f0(f.part + 1, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
}
