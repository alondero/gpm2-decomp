// MATCH: exact
// Oracle function at virtual address 0x004bbff0.

extern unsigned char DAT_005ca150;
extern unsigned int DAT_005ca174;
extern unsigned char DAT_0069f2a8;

void FUN_004bbff0(int param_1, int *param_2, int *param_3)
{
    int local_8;

    switch((&DAT_0069f2a8)[param_1 * 0xe78]) {
    case 0:
    case 1:
    case 2:
        local_8 = 0;
        break;
    case 3:
    case 4:
    case 5:
        local_8 = 1;
        break;
    case 6:
    case 7:
    case 8:
        local_8 = 2;
        break;
    default:
        local_8 = 3;
        break;
    }
    *param_2 = local_8;
    *param_3 = DAT_005ca174 - *(int *)(&DAT_005ca150 + *param_2 * 8);
}
