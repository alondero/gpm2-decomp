// MATCH: exact
// Oracle function at virtual address 0x0047a060.

extern unsigned char DAT_0067dc70;
extern unsigned char DAT_0069ed20;
extern unsigned char DAT_00717f90;
extern unsigned char DAT_00717fe8;
extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0047a1a0(int param_1, unsigned int param_2, unsigned int param_3);

void FUN_0047a060(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5)
{
    int local_c;
    int local_8;

    if (param_4 == 0xffffffff) {
        local_8 = (unsigned int)(unsigned char)(&DAT_0069ed20)[param_1 * 0xe78 + param_3];
    }
    else {
        local_8 = param_4;
    }
    if (local_8 == 0xff) {
    }
    else {
        local_c = *(int *)(&DAT_00717f90 + param_3 * 4);
        switch (param_2) {
        case 0:
            break;
        case 1:
            local_c = local_c + 0xd7;
            break;
        case 2:
            local_c = local_c + 0x1ae;
            break;
        }
        FUN_0047a1a0(param_3, local_8, &DAT_0067dc70);
        FUN_004091c0(0, local_c, *(unsigned int *)(&DAT_00717fe8 + param_3 * 4),
            *(unsigned int *)(&DAT_00718040 + param_3 * 4),
            *(unsigned int *)(&DAT_00718098 + param_3 * 4), &DAT_0067dc70);
        if (param_5 != 0) {
            FUN_0044d6a0(local_c, *(unsigned int *)(&DAT_00717fe8 + param_3 * 4),
                *(unsigned int *)(&DAT_00718040 + param_3 * 4),
                *(unsigned int *)(&DAT_00718098 + param_3 * 4));
        }
    }
}
