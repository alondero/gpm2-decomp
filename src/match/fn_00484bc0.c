// MATCH: exact
// Oracle function at virtual address 0x00484bc0.

extern unsigned int DAT_0058abe0;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00690a10;
extern unsigned int DAT_00695f00;
extern char DAT_006e8ef0;
extern unsigned char DAT_00718880;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);
int FUN_00481250(void);
unsigned int FUN_0051ef20(int param_1);
int sprintf();

void FUN_00484bc0(int param_1)
{
    struct {
        int local_10;
        int iVar1;
        unsigned int uVar2;
    } s;

    s.local_10 = 0;
    if ((DAT_006e8ef0 == 0xb) && (DAT_00695f00 == (unsigned int)FUN_00481250) && (DAT_0058abe0 == (unsigned int)FUN_00481250)){
        goto body;
    }
    goto end;
body:
    for (; s.local_10 < 4; s.local_10 = s.local_10 + 1) {
        s.iVar1 = FUN_0044ff50(s.local_10 + 0x37);
        s.uVar2 = FUN_0044ff50(s.local_10 + 0x50);
        sprintf(&DAT_00690a10 + s.iVar1 * 0x32, (char *)&DAT_00718880, (unsigned int)*(unsigned char *)((s.local_10 | 0) + param_1 * 0x606 + 0x5e + DAT_00638ba8));
        if ((FUN_0051ef20(param_1) == 0) || (8 <= (int)(unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x514 + DAT_00638ba8))) {
            FUN_00450010(s.uVar2);
            FUN_00450010(s.iVar1);
            FUN_00451620(s.iVar1, 0);
        }
        else {
            if (*(unsigned char *)((s.local_10 | 0) + param_1 * 0x606 + 0x5e + DAT_00638ba8) == 0xff) {
                FUN_00450270(s.uVar2, 0);
                FUN_00450010(s.iVar1);
                FUN_00451620(s.iVar1, 0);
            }
            else {
                FUN_00450010(s.uVar2);
                FUN_00450270(s.iVar1, 0);
                FUN_0044eb90(s.iVar1, 4);
            }
        }
    }
end:;
}
