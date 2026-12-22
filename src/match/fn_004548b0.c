// MATCH: exact
// Oracle function at virtual address 0x004548b0.

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern short DAT_006dc7e0;
extern short DAT_00645d02;
int FUN_0040d630(int param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00454a30(int param_1, int param_2, int param_3);
int FUN_00454e70(unsigned int param_1);
int FUN_00454f30(int param_1);
int FUN_004555a0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0045a1d0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_004548b0(int param_1, int param_2)
{
    struct {
        int selected;
        int y;
        int x;
        int height;
        int width;
    } f;

    f.selected = FUN_00454e70((int)DAT_006dc7e0);
    f.x = *(int *)(&DAT_00692f74 + (param_1 + 5) * 0x40);
    f.y = *(int *)(&DAT_00692f78 + (param_1 + 5) * 0x40);
    f.width = *(int *)(&DAT_00692f7c + (param_1 + 5) * 0x40) -
        *(int *)(&DAT_00692f74 + (param_1 + 5) * 0x40);
    f.height = *(int *)(&DAT_00692f80 + (param_1 + 5) * 0x40) -
        *(int *)(&DAT_00692f78 + (param_1 + 5) * 0x40);
    if (param_1 >= 0) {
        FUN_0049d850(f.x - 0xb, f.y, f.width + 0x12, f.height + 0x1a);
        FUN_0044eb90(param_1 + 5, 4);
        FUN_00454f30(param_1 + 0xb);
        FUN_0044d6a0(f.x - 0xb, f.y, f.width + 0x12, f.height + 0x1a);
        FUN_00454a30(param_1, param_1, param_2);
    }
    if ((int)DAT_00645d02 != 6) {
    }
    FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x191, 0x19b, param_2);
    FUN_0040d630(param_2);
    FUN_004555a0(0x56, 0x3a, param_2);
    if (param_2 != 0) {
        FUN_0044d6a0(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
