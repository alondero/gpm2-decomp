// MATCH: exact
// Oracle function at virtual address 0x004aa050.

extern unsigned short DAT_0061b262;
extern int DAT_00638ba8;
extern char DAT_0066dc37;
extern int DAT_00717610;
int FUN_004aa140(void);

void FUN_004aa050(void)
{
    int local_8;

    local_8 = 0;
    if (DAT_00717610 != 0) {
        DAT_0066dc37++;

        for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
            if ((*(short *)(local_8 * 0x606 - -0x4f4 + DAT_00638ba8) == 9999) &&
                (*(unsigned char *)(local_8 * 0x606 - -0x514 + DAT_00638ba8) < 8)) {
                *(char *)(local_8 * 0x606 - -0x514 + DAT_00638ba8) =
                    *(unsigned char *)(local_8 * 0x606 - -0x514 + DAT_00638ba8) + 20;
            }
        }
        DAT_0061b262 = 6;
        FUN_004aa140();
    }
}
