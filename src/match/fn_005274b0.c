// MATCH: exact
// Oracle function at virtual address 0x005274b0.

extern char DAT_00527690[];
extern char DAT_00527fb0[];
extern char DAT_0066d270[];
extern char DAT_0066d274[];
extern int DAT_0066d3ac;
extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405c90();
extern int FUN_00406770();
extern int FUN_004875a0();
extern int FUN_004f50e0();
extern int FUN_004f7d80();
extern int FUN_005184a0();
extern int FUN_00523390();
extern int FUN_005270a0();
extern int FUN_00527fb0();
extern int FUN_00528030();
extern int FUN_00528050();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void FUN_005274b0(void)
{
#pragma pack(push, 1)
    struct {
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    if (FUN_00528050() <= DAT_0066d3ac) {
        FUN_00528030();
        FUN_004875a0();
    }
    else {
        if (*(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc) == 0x1c) {
            if (FUN_005184a0(*(int *)(DAT_0066d270 + DAT_0066d3ac * 0xc)) == 0) {
                if (FUN_00528050() <= DAT_0066d3ac + 1) {
                    FUN_00527fb0();
                    return;
                    FUN_00528030();
                    FUN_005270a0();
                    FUN_00523390();
                    FUN_004875a0();
                    return;
                }
                else {
                    FUN_00527fb0();
                }
            }
            else {
                FUN_004f7d80(0, DAT_006e932c);
            }
        }
        else {
            goto LAB_00527671;
            switch (*(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc)) {
            case 0x1b:
                LoadStringA(DAT_006f7348, 0x2701, (int)DAT_006dace0, 0xff);
                _f.local_cc = (int)DAT_006dace0;
                strcpy((int)_f.local_c8, _f.local_cc);
                break;
            default:
                LoadStringA(DAT_006f7348, 0x26da, (int)DAT_006dace0, 0xff);
                _f.local_d0 = (int)DAT_006dace0;
                strcpy((int)_f.local_c8, _f.local_d0);
                break;
            }
            FUN_00405b30((int)_f.local_c8, 0x140, 0x100, 0, (int)DAT_00527690, (int)DAT_00527fb0);
            FUN_00405c90(1);
            FUN_00406770(0);
            FUN_004f7d80(0, DAT_006e932c);
            goto LAB_00527676;
        LAB_00527671:
            ;
            FUN_00527fb0();
        }
    LAB_00527676:
        ;
        FUN_004f50e0(0);
    }
}
