// MATCH: exact
// Oracle function at virtual address 0x004d4f30.

extern unsigned char DAT_00690a10;
extern unsigned int DAT_00719a14;
extern unsigned char DAT_00719a18;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int atoi();

void FUN_004d4f30(void)
{
    struct {
        unsigned int uVar3;
        int iVar2;
        int iVar1;
    } s;

    s.iVar1 = atoi(&DAT_00690a10 + 0x64);
    s.iVar2 = atoi(&DAT_00690a10 + 0x96);
    s.uVar3 = atoi(&DAT_00690a10 + 0xc8);
    FUN_00427b70(400, 0xfa, s.iVar1, s.iVar2, 0xe);
    draw_picture(DAT_00719a18, 400, 0xfa, s.iVar1, s.iVar2, DAT_00719a14);
    show_area(400, 0xfa, s.iVar1, s.iVar2);
    DAT_00719a18++;

    if (s.uVar3 <= DAT_00719a18) {
        DAT_00719a18 = 0;
    }
}
