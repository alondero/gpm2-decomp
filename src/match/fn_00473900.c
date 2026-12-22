// MATCH: exact
// Oracle function at virtual address 0x00473900.

extern char DAT_0069f4e0;
extern char DAT_0069f4e4;
extern char DAT_0069f4e8;
extern char DAT_0069f4f0;
extern char DAT_0069f4f4;
extern char DAT_0069f4f8;
extern char DAT_0069f4fc;
extern char DAT_0069f500;
extern unsigned char DAT_0069f510;
extern short DAT_006dc7e0;

void FUN_00473900(char param_1)
{
    int local_c;
    int local_8;

    if (param_1 == 0) {
        *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) =
            *(int *)((int)&DAT_0069f500 + DAT_006dc7e0 * 0xe78) +
            *(int *)((int)&DAT_0069f4e4 + DAT_006dc7e0 * 0xe78);
        *(unsigned int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) = 0;
        local_8 = *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78);
        for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
            *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) =
                *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
                (int)((unsigned int)(unsigned char)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] * local_8) / 0x640;
            local_8 = local_8 - local_8 / 0x20;
        }
        *(int *)(&DAT_0069f4f4 + DAT_006dc7e0 * 0xe78) =
            *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
            *(int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
        *(unsigned int *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78) =
            (int)((unsigned int)(unsigned char)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] *
            *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)) / 0x640 +
            (*(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) >> 5);
        if (*(unsigned int *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78) > 0) {
            (&DAT_0069f510)[DAT_006dc7e0 * 0xe78] = (&DAT_0069f510)[DAT_006dc7e0 * 0xe78] + 5;
        }
        *(unsigned int *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78) = 0x20;
    }
    else {
        *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) =
            *(int *)((int)&DAT_0069f500 + DAT_006dc7e0 * 0xe78) -
            *(int *)(&DAT_0069f4e8 + DAT_006dc7e0 * 0xe78);
        *(unsigned int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) = 0;
        local_8 = *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78);
        if (*(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) == 0) {
            (&DAT_0069f510)[DAT_006dc7e0 * 0xe78] = 10;
            *(unsigned int *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78) = 0;
            *(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) = 0;
        }
        for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
            *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) =
                *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
                (int)((unsigned int)(unsigned char)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] * local_8) / 0x640;
            local_8 = local_8 - local_8 / 0x20;
        }
        *(int *)(&DAT_0069f4f4 + DAT_006dc7e0 * 0xe78) =
            *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
            *(int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
        *(unsigned int *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78) =
            (int)((unsigned int)(unsigned char)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] *
            *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)) / 0x640 +
            (*(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) >> 5);
    }
}
