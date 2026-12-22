// MATCH: exact
// Oracle function at virtual address 0x0040a8e0.

extern char DAT_00715074;
extern unsigned char *PTR_s__Help_0071ccc0;
extern unsigned char *PTR_s__Open____0071cc00;
extern unsigned char *PTR_s__Sound_0071cc78;
int FUN_0040a980(int param_1, int param_2, int param_3, unsigned int param_4, char *param_5);

void FUN_0040a8e0(void)
{
    switch ((int)DAT_00715074) {
    case 1:
        FUN_0040a980(7, 0x14, 7, 0xc, PTR_s__Open____0071cc00);
        break;
    case 2:
        FUN_0040a980(0x28, 0x14, 10, 0xd, PTR_s__Sound_0071cc78);
        break;
    case 3:
        FUN_0040a980(0x6e, 0x14, 5, 7, PTR_s__Help_0071ccc0);
        break;
    }
}
