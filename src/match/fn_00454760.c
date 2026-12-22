// MATCH: exact
// Oracle function at virtual address 0x00454760.

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern short DAT_006dc7e0;
int FUN_0040d630(int param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00454da0(unsigned int param_1);
int FUN_00454f30(int param_1);
int FUN_004555a0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0045a1d0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00454760(int param_1, int param_2)
{
    struct {
        int dead;
        int y1;
        int x1;
        int height;
        int width;
        int local8;
    } f;

    f.dead = FUN_00454da0((int)DAT_006dc7e0);
    f.local8 = param_1 + 5;
    if (param_1 == 10) {
        f.local8 = f.local8 - 2;
    }
    f.x1 = *(int *)(&DAT_00692f74 + f.local8 * 0x40);
    f.y1 = *(int *)(&DAT_00692f78 + f.local8 * 0x40);
    f.width = *(int *)(&DAT_00692f7c + f.local8 * 0x40) - f.x1;
    f.height = *(int *)(&DAT_00692f80 + f.local8 * 0x40) - f.y1;
    if (param_1 >= 0) {
        FUN_0049d850(f.x1 - 0xb, f.y1, f.width + 0x12, f.height + 0x1a);
        FUN_0044eb90(f.local8, 4);
        FUN_00454f30(param_1);
        FUN_0044d6a0(f.x1 - 0xb, f.y1, f.width + 0x12, f.height + 0x1a);
    }
    FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x191, 0x19b, param_2);
    FUN_0040d630(param_2);
    FUN_004555a0(0x56, 0x3a, param_2);
    if (param_2 != 0) {
        FUN_0044d6a0(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
