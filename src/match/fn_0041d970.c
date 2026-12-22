// MATCH: exact
// Oracle function at virtual address 0x0041d970.

extern char DAT_00690a10;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715df8;
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004a6230(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int atol();

void FUN_0041d970(int param_1, int param_2)
{
    struct {
        int left;
        int baseline;
        long value;
        int width;
    } frame;

    frame.left = param_1 * 4 + 0x14;
    frame.baseline = *(int *)(&DAT_00692f74 + param_1 * 0x40);
    frame.value = atol(&DAT_00690a10 + param_1 * 0x32);
    frame.width = (5 - param_1) * 6;
    switch(DAT_006e9328) {
    case 4:
        frame.value = *(long *)(&DAT_006b3d56 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
        break;
    case 5:
        frame.value = *(long *)(&DAT_006ac506 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
        break;
    case 6:
        frame.value = *(long *)(&DAT_006ad176 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
        break;
    case 7:
        frame.value = *(long *)(&DAT_0069d268 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4e);
        break;
    }
    DAT_006dd4f8 = 0xb;
    FUN_004a6230(&DAT_00715df8, frame.value, *(unsigned int *)(&DAT_00692f7c + param_1 * 0x40),
        *(int *)(&DAT_00692f78 + param_1 * 0x40) + 2, 0);
    if ((param_2 & 2) != 0) {
        FUN_0044d670(*(unsigned int *)(&DAT_00692f74 + param_1 * 0x40),
            *(int *)(&DAT_00692f80 + param_1 * 0x40) - 0xf,
            *(unsigned int *)(&DAT_00692f7c + param_1 * 0x40),
            *(int *)(&DAT_00692f80 + param_1 * 0x40) + 1);
    }
}
