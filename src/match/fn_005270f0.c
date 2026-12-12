// MATCH: exact
// Oracle function at virtual address 0x005270f0. Workflow: docs/MATCHING.md

extern int DAT_00589fdc;
extern short DAT_00645d02;
extern int DAT_0066d1a4;
extern short DAT_0069cf0e[];
extern short DAT_0069eb24;
void FUN_0040b0a0();
void FUN_0042bf40();
void FUN_0046a170();

#pragma pack(push,1)
struct mode_record {
    char data[148];
};
#pragma pack(pop)

extern struct mode_record DAT_006ac440;
extern struct mode_record DAT_006b65f0[];

void FUN_005270f0()
{
    int pp;

    DAT_006ac440 = DAT_006b65f0[DAT_0069cf0e[DAT_0069eb24]];
    FUN_0042bf40();
    pp = 1;
    goto dispatch;
body:
    if (DAT_0066d1a4 == 0) {
        FUN_0040b0a0();
    } else {
        DAT_00645d02 = 0;
        DAT_00589fdc = 0;
        FUN_0046a170();
    }
    goto end;
dead:
    goto end;
dispatch:
    goto body;
end:
    ;
}
