// MATCH: exact
// Oracle function at virtual address 0x0041b090.

extern short DAT_00645d02;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern int DAT_006b741c;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715d84;
extern char DAT_00715d88;
extern char DAT_00715d8c;
extern char DAT_00715d90;
extern char DAT_00715d94;
extern char DAT_00715d98;
extern char DAT_00715d9c;
extern char DAT_00715da0;
extern char DAT_00715da4;
extern char DAT_00715da8;
extern char DAT_00715dac;
extern char DAT_00715db0;
extern char DAT_00715db4;
extern char DAT_00715db8;
extern char DAT_00715dbc;
extern char DAT_00715dc0;
extern char DAT_00715dc4;
extern int DAT_0071760c;
int FUN_0040bd00(void);
int FUN_0041b640(void);
int FUN_0041b680(void);
int FUN_0041c8d0(void);
int FUN_0041e2a0(void);
int FUN_0041e790(unsigned int param_1, int param_2, int param_3);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_0041b090(void)
{
    int local_a0;
    char local_9c [152];

    local_a0 = 0;
    FUN_0041e2a0();
    switch(DAT_006e9328) {
    case 4:
        DAT_006e8b04 = FUN_00441650((int)DAT_006dc7e0);
        break;
    case 5:
        DAT_006e8b04 = FUN_004416b0((int)DAT_006dc7e0);
        break;
    case 6:
        DAT_006e8b04 = FUN_00441710((int)DAT_006dc7e0);
        break;
    case 7:
        DAT_006e8b04 = FUN_00441770((int)DAT_006dc7e0);
        break;
    }
    FUN_0041e790((int)DAT_006e9328, DAT_006e8b04, 1);
    FUN_0044e0e0(FUN_0041b680, FUN_0041c8d0, FUN_0040bd00);
    for (; local_a0 < 5; local_a0 = local_a0 + 1) {
        switch(DAT_006e9328) {
        case 4:
            sprintf(local_9c, &DAT_00715d84,
                *(unsigned int *)(&DAT_006b3d56 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4c));
            FUN_0046f600(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        case 5:
            sprintf(local_9c, &DAT_00715d88,
                *(unsigned int *)(&DAT_006ac506 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4c));
            FUN_0046f600(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        case 6:
            sprintf(local_9c, &DAT_00715d8c,
                *(unsigned int *)(&DAT_006ad176 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4c));
            FUN_0046f600(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        case 7:
            sprintf(local_9c, &DAT_00715d90,
                *(unsigned int *)(&DAT_0069d268 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4e));
            FUN_0046f600(0xe1, local_a0 * 0x14 + 0x110, 0x11b, local_a0 * 0x14 + 0x11e,
                local_a0 * 0x14 + 0x112, 6, local_9c, 0x80);
            break;
        }
        FUN_00450010(DAT_0071760c - 1);
    }
    FUN_0044e240(0, &DAT_00715d94, 0xb3, 0x10e, 1, 0, 0, 0, 8);
    FUN_0044e240(0, &DAT_00715d98, 0xb3, 0x122, 1, 0, 0, 0, 8);
    FUN_0044e240(0, &DAT_00715d9c, 0xb3, 0x136, 1, 0, 0, 0, 8);
    FUN_0044e240(0, &DAT_00715da0, 0xb3, 0x14a, 1, 0, 0, 0, 8);
    FUN_0044e240(0, &DAT_00715da4, 0xb3, 0x15e, 1, 0, 0, 0, 8);
    FUN_0044e240(0, &DAT_00715da8, 0x6b, 0x10e, 1, 0, 0, 0, 0x10);
    FUN_0044e240(0, &DAT_00715dac, 0x6b, 0x122, 1, 0, 0, 0, 0x10);
    FUN_0044e240(0, &DAT_00715db0, 0x6b, 0x136, 1, 0, 0, 0, 0x10);
    FUN_0044e240(0, &DAT_00715db4, 0x6b, 0x14a, 1, 0, 0, 0, 0x10);
    FUN_0044e240(0, &DAT_00715db8, 0x6b, 0x15e, 1, 0, 0, 0, 0x10);
    FUN_0044e240(0, &DAT_00715dbc, 0x23a, 0x199, 2, 0x400d, 0, 5, 0);
    FUN_0044e240(0, &DAT_00715dc0, 0x23a, 0x167, 2, 0x401b, 0, 9, 0);
    FUN_0044e240(0, &DAT_00715dc4, 0xe6, 100, 2, 0, 1, 7, 0);
    DAT_006b741c = FUN_0041b640;
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
