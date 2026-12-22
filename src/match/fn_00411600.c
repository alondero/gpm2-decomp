// MATCH: exact
// Oracle function at virtual address 0x00411600.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_006b3d28;
extern char DAT_006dace0[];
extern char DAT_006dc700;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715c14[];
extern int FUN_0044d760();
extern int FUN_004ac150();
extern int FUN_005040a0();
extern int FUN_00507d60();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void FUN_00411600(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2e6 != 0) {
            LoadStringA(DAT_006f7348, 0x3b20, (int)DAT_006dace0, 0xff);
            _f.local_cc = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_cc, "Grand Prix Manager 2", 0);
            return;
            goto LAB_004116d0;
        }
        LoadStringA(DAT_006f7348, 0x3b22, (int)DAT_006dace0, 0xff);
        _f.local_d0 = (int)DAT_006dace0;
        strcpy((int)_f.local_c8, _f.local_d0);
        FUN_00507d60((int)_f.local_c8, 1, 0);
        FUN_005040a0(param_1);
    }
    else {
    LAB_004116d0:
        ;
        DAT_006dc700 = 0;
        if (FUN_004ac150(param_1, (int)DAT_00715c14) == 0) {
            DAT_006b3d28 = 0;
        }
    }
}
