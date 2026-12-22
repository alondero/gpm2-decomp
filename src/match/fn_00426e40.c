// MATCH: exact
// Oracle function at virtual address 0x00426e40.

extern unsigned char DAT_0069d25e;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
int FUN_004254e0(int param_1, int param_2);

void FUN_00426e40(unsigned int param_1, int param_2)
{
    switch(param_1) {
    case 4:
        (*(short *)(&DAT_006b3d4c + param_2 * 0x4c))++;
        break;
    case 5:
        (*(short *)(&DAT_006ac4fc + param_2 * 0x4c))++;
        break;
    case 6:
        (*(short *)(&DAT_006ad16c + param_2 * 0x4c))++;
        break;
    case 7:
        (*(short *)(&DAT_0069d25e + param_2 * 0x4e))++;
        break;
    }
    FUN_004254e0(param_1, param_2);
    return;
}
