// MATCH: exact
// Oracle function at virtual address 0x00505210.

extern int DAT_0057b2da;
extern int DAT_0057b2de;
extern int DAT_0057b2e2;
extern char DAT_0071ba28[];
extern char DAT_0071ba30[];
extern char DAT_0071ba34[];
extern int FUN_00506540();
__declspec(dllimport) int __stdcall CallWindowProcA(int, int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int _stricmp();
extern int fclose();
extern int fgets();
extern int fopen();
extern int strlen();

int __stdcall FUN_00505210(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_1a0;
        int local_19c;
        char local_198[200];
        int local_d0;
        int local_cc;
        char local_c8[2];
        char local_c6[198];
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x100:
        if (param_3 == 0xd) {
            SendMessageA(DAT_0057b2de, 0xf3, 1, 0);
            FUN_00506540();
            SendMessageA(DAT_0057b2da, 0xb1, 0, -1);
            SendMessageA(DAT_0057b2de, 0xf3, 0, 0);
            return 0;
        }
    default:
        return CallWindowProcA(DAT_0057b2e2, param_1, param_2, param_3, param_4);
    case 0x233:
        _f.local_d0 = param_3;
        DragQueryFileA(_f.local_d0, 0, (int)_f.local_c8, 0xc8);
        _f.local_cc = strlen((int)_f.local_c8) - 4;
        if (_stricmp((int)(&((char *)&_f)[_f.local_cc + 0xd8]), (int)DAT_0071ba28) == 0 || _stricmp((int)(&((char *)&_f)[_f.local_cc + 0xda]), (int)DAT_0071ba30) == 0) {
            _f.local_19c = fopen((int)_f.local_c8, (int)DAT_0071ba34);
            do {
                _f.local_1a0 = fgets((int)_f.local_198, 0xc7, _f.local_19c);
                if (_f.local_1a0 != 0) {
                    SetWindowTextA(DAT_0057b2da, (int)_f.local_198);
                    FUN_00506540();
                }
            } while (_f.local_1a0 != 0);
            fclose(_f.local_19c);
        }
        return DragFinish(_f.local_d0);
    }
}
