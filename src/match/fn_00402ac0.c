// MATCH: exact
// Oracle function at virtual address 0x00402ac0. Workflow: docs/MATCHING.md

extern char DAT_006e89ef;
extern char DAT_006e8ef0;
extern unsigned char DAT_00715084;
void FUN_00407730();
void FUN_004079d0();
void FUN_00448590();
void FUN_00450650();
void FUN_004506e0();
void FUN_00451410();
void FUN_004b33f0();
void FUN_004ee1b0();
void FUN_00504870();
void FUN_00538e60();

void FUN_00402ac0(int param_1)
{
    if (DAT_00715084 != 0) {
        return;
    } else {
        DAT_00715084 = 1;
    }
    if (param_1 == 0xb) {
        FUN_004506e0();
    } else if (param_1 == 10) {
        FUN_00450650();
    } else if (param_1 == 3) {
        FUN_00407730();
    } else if (param_1 == 0x47) {
        FUN_004b33f0();
    } else if (param_1 == 1) {
        switch (DAT_006e8ef0) {
        case 0xb:
        case 100:
            FUN_004079d0(2);
            break;
        case 10:
            FUN_004079d0(3);
            break;
        case 0xc:
            if (DAT_006e89ef == 10) {
                FUN_004079d0(3);
            } else {
                FUN_004079d0(2);
            }
            break;
        }
    } else if (param_1 == 6) {
        FUN_00448590();
    } else if (param_1 == 0x1f) {
        FUN_004ee1b0();
    } else if (param_1 == 0xc) {
        FUN_00451410();
    } else if (param_1 == 0x1e) {
        FUN_00504870();
    } else if (param_1 == 0x11) {
        FUN_00538e60();
    }
    DAT_00715084 = 0;
}
