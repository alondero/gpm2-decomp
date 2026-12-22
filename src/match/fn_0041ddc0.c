// MATCH: exact
// Oracle function at virtual address 0x0041ddc0.

extern unsigned char DAT_0069d244;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006b3d34;

unsigned int FUN_0041ddc0(unsigned int param_1, int param_2)
{
    switch(param_1) {
    case 4:
        return *(unsigned int *)(&DAT_006b3d34 + param_2 * 0x4c);
        break;
    case 5:
        return *(unsigned int *)(&DAT_006ac4e4 + param_2 * 0x4c);
        break;
    case 6:
        return *(unsigned int *)(&DAT_006ad154 + param_2 * 0x4c);
        break;
    case 7:
        return *(unsigned int *)(&DAT_0069d244 + param_2 * 0x4e);
        break;
    }
}
