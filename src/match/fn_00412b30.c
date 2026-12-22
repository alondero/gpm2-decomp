// MATCH: exact
// Oracle function at virtual address 0x00412b30.

extern char DAT_0069d244[];
extern char DAT_0069d268[];
extern char DAT_0069d26c[];
extern char DAT_0069d278[];
extern char DAT_006ac4e4[];
extern char DAT_006ac506[];
extern char DAT_006ac50a[];
extern char DAT_006ac516[];
extern char DAT_006ad154[];
extern char DAT_006ad176[];
extern char DAT_006ad17a[];
extern char DAT_006ad186[];
extern char DAT_006b3d34[];
extern char DAT_006b3d56[];
extern char DAT_006b3d5a[];
extern char DAT_006b3d66[];
extern int DAT_006e8b04;
extern char DAT_006e9328;

void FUN_00412b30(void)
{
    int local_4;

    switch (DAT_006e9328) {
    case 4:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (*(int *)(DAT_006b3d5a + DAT_006e8b04 * 0x4c + local_4 * 4) < *(int *)(DAT_006b3d56 + DAT_006e8b04 * 0x4c + local_4 * 4)) {
                *(int *)(DAT_006b3d5a + DAT_006e8b04 * 0x4c + local_4 * 4) = *(int *)(DAT_006b3d56 + DAT_006e8b04 * 0x4c + local_4 * 4);
            }
        }
        if (*(int *)(DAT_006b3d66 + ((&DAT_006e8b04)[0] + 0) * 0x4c) > *(int *)(DAT_006b3d34 + DAT_006e8b04 * 0x4c)) {
            *(int *)(DAT_006b3d34 + DAT_006e8b04 * 0x4c) = *(int *)(DAT_006b3d66 + DAT_006e8b04 * 0x4c);
        }
        return;
    case 5:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (*(int *)(DAT_006ac50a + DAT_006e8b04 * 0x4c + local_4 * 4) < *(int *)(DAT_006ac506 + DAT_006e8b04 * 0x4c + local_4 * 4)) {
                *(int *)(DAT_006ac50a + DAT_006e8b04 * 0x4c + local_4 * 4) = *(int *)(DAT_006ac506 + DAT_006e8b04 * 0x4c + local_4 * 4);
            }
        }
        if (*(int *)(DAT_006ac516 + DAT_006e8b04 * 0x4c) > *(int *)(DAT_006ac4e4 + DAT_006e8b04 * 0x4c)) {
            *(int *)(DAT_006ac4e4 + DAT_006e8b04 * 0x4c) = *(int *)(DAT_006ac516 + DAT_006e8b04 * 0x4c);
        }
        return;
    case 6:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (*(int *)(DAT_006ad17a + DAT_006e8b04 * 0x4c + local_4 * 4) < *(int *)(DAT_006ad176 + DAT_006e8b04 * 0x4c + local_4 * 4)) {
                *(int *)(DAT_006ad17a + DAT_006e8b04 * 0x4c + local_4 * 4) = *(int *)(DAT_006ad176 + DAT_006e8b04 * 0x4c + local_4 * 4);
            }
        }
        if (*(int *)(DAT_006ad186 + DAT_006e8b04 * 0x4c) > *(int *)(DAT_006ad154 + DAT_006e8b04 * 0x4c)) {
            *(int *)(DAT_006ad154 + DAT_006e8b04 * 0x4c) = *(int *)(DAT_006ad186 + DAT_006e8b04 * 0x4c);
        }
        return;
    case 7:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (*(int *)(DAT_0069d26c + DAT_006e8b04 * 0x4e + local_4 * 4) < ((int *)(DAT_0069d268 + DAT_006e8b04 * 0x4e))[local_4]) {
                *(int *)(DAT_0069d26c + DAT_006e8b04 * 0x4e + local_4 * 4) = ((int *)(DAT_0069d268 + DAT_006e8b04 * 0x4e))[local_4];
            }
        }
        if (*(int *)(DAT_0069d278 + DAT_006e8b04 * 0x4e) > *(int *)(DAT_0069d244 + DAT_006e8b04 * 0x4e)) {
            *(int *)(DAT_0069d244 + DAT_006e8b04 * 0x4e) = *(int *)(DAT_0069d278 + DAT_006e8b04 * 0x4e);
        }
        return;
    }
}
