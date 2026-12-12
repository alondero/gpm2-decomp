// MATCH: exact
// Oracle function at virtual address 0x0050b920. Workflow: docs/MATCHING.md

extern int DAT_006610fc;
extern int DAT_006f7344;
extern int DAT_0057b2ee;
extern int DAT_0057b2e6;
void FUN_004091c0(int,int,int,int,int,int);
void FUN_0044d6a0(int,int,int,int);
int FUN_00450060(int);
void FUN_00407920();
void FUN_004076e0(int,int);
int FUN_0050bcc0();

void FUN_0050b920()
{
    int index;
    int positions[6];

    positions[0] = 0;
    positions[1] = 0x1b4;
    positions[2] = 0x170;
    positions[3] = 0x130;
    positions[4] = 0xf0;
    positions[5] = 0xb0;
    DAT_006610fc++;
    if (DAT_006610fc <= 5) {
        FUN_004091c0(5 - DAT_006610fc,positions[DAT_006610fc],0x7c,0x18,0x1c,
                     DAT_006f7344 + 0x4e20);
        FUN_0044d6a0(positions[DAT_006610fc],0x7c,0x18,0x1c);
    } else if (DAT_006610fc > 5) {
        if (FUN_00450060(1) != 0) {
            if (DAT_006610fc > 5) {
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                } else {
                    FUN_00407920();
                    for (index = 0; index < 5; index++) {
                        FUN_004091c0(index + 5,positions[5 - index],0x7c,0x18,0x1c,
                                     DAT_006f7344 + 0x4e20);
                    }
                    FUN_0044d6a0(positions[5],0x7c,positions[1] + 0x18,0x1c);
                }
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                } else {
                    FUN_004076e0((int)FUN_0050bcc0,0x2bc);
                }
            }
        } else {
            FUN_00407920();
        }
    }
}
