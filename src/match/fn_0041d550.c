// MATCH: exact
// Oracle function at virtual address 0x0041d550.

extern char DAT_00690a10;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715de8;
extern char DAT_00715dec;
extern char DAT_00715df0;
extern char DAT_00715df4;
int FUN_00412b30(void);
int FUN_0041b640(void);
int FUN_0041dcd0(unsigned char param_1);
int FUN_0041e2a0(void);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int atol();
int sprintf();

void FUN_0041d550(int param_1)
{
    int local_8;

    local_8 = 1;
    switch(DAT_006e9328) {
    case 4:
        if (param_1 != 0) {
            for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
                *(long *)(&DAT_006b3d56 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c) = atol(&DAT_00690a10 + local_8 * 0x32);
            }
            FUN_00412b30();
        }
        for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
            sprintf(&DAT_00690a10 + local_8 * 0x32, &DAT_00715de8,
                *(unsigned int *)(&DAT_006b3d56 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c));
        }
        FUN_0041e2a0();
        FUN_0041b640();
        FUN_0044d670(0xe1, 0x112, 0x110, 0x11f);
        FUN_0041dcd0(2);
        break;
    case 5:
        if (param_1 != 0) {
            for (; local_8 < 6; local_8 = local_8 + 1) {
                *(long *)(&DAT_006ac506 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c) = atol(&DAT_00690a10 + local_8 * 0x32);
            }
            FUN_00412b30();
        }
        for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
            sprintf(&DAT_00690a10 + local_8 * 0x32, &DAT_00715dec,
                *(unsigned int *)(&DAT_006ac506 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c));
        }
        FUN_0041e2a0();
        FUN_0041b640();
        FUN_0044d670(0xe1, 0x112, 0x110, 0x11f);
        FUN_0041dcd0(2);
        break;
    case 6:
        if (param_1 != 0) {
            for (; local_8 < 6; local_8 = local_8 + 1) {
                *(long *)(&DAT_006ad176 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c) = atol(&DAT_00690a10 + local_8 * 0x32);
            }
            FUN_00412b30();
        }
        for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
            sprintf(&DAT_00690a10 + local_8 * 0x32, &DAT_00715df0,
                *(unsigned int *)(&DAT_006ad176 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c));
        }
        FUN_0041e2a0();
        FUN_0041b640();
        FUN_0044d670(0xe1, 0x112, 0x110, 0x11f);
        FUN_0041dcd0(2);
        break;
    case 7:
        if (param_1 != 0) {
            for (; local_8 < 6; local_8 = local_8 + 1) {
                *(long *)(&DAT_0069d268 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4e) = atol(&DAT_00690a10 + local_8 * 0x32);
            }
            FUN_00412b30();
        }
        for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
            sprintf(&DAT_00690a10 + local_8 * 0x32, &DAT_00715df4,
                *(unsigned int *)(&DAT_0069d268 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4e));
        }
        FUN_0041e2a0();
        FUN_0041b640();
        FUN_0044d670(0xe1, 0x112, 0x110, 0x11f);
        FUN_0041dcd0(2);
        break;
    }
}
