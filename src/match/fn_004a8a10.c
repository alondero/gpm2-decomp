// MATCH: exact
// Oracle function at virtual address 0x004a8a10.

extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b4781;
extern unsigned char DAT_006b4782;
extern unsigned char DAT_006b4783;
extern unsigned char DAT_006b4784;
extern unsigned char DAT_006b4785;
extern unsigned char DAT_006b4786;
extern unsigned char DAT_006b4787;
extern unsigned char DAT_006b4788;
extern unsigned char DAT_006b4789;
extern unsigned char DAT_006b478b;
extern unsigned char DAT_006b478c;
extern unsigned char DAT_006b478d;
extern unsigned char DAT_006b478e;
extern unsigned char DAT_006b478f;
extern unsigned char DAT_006b4790;
extern unsigned char DAT_006b4791;
extern unsigned char DAT_006b47ae;
extern unsigned short _DAT_006b4794;

void FUN_004a8a10(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        *(unsigned short *)(&DAT_006b47ae + local_8 * 2) = 100;
    }
    DAT_006b4780 = 0xf;
    DAT_006b4781 = 0xf;
    DAT_006b4782 = 0xf;
    DAT_006b4783 = 0xf;
    DAT_006b4784 = 0xf;
    DAT_006b4785 = 0xf;
    DAT_006b4786 = 0xf;
    DAT_006b4787 = 0xf;
    DAT_006b4788 = 0xf;
    DAT_006b478b = 5;
    DAT_006b4789 = 0xf;
    DAT_006b478c = 0xf;
    DAT_006b478d = 6;
    DAT_006b478e = 6;
    DAT_006b478f = 5;
    DAT_006b4790 = 1;
    DAT_006b4791 = 5;
    _DAT_006b4794 = 0xffff;
}
