// MATCH: exact
// Oracle function at virtual address 0x0044d1e0.

extern int DAT_005487d8;
extern char DAT_0054e6c0[];
extern char network_player;
extern int DAT_0069c8b4;
extern int main_window;
extern int FUN_00402ac0();
extern int show_career_options_page();
extern int FUN_0044d030();
extern int centre_window();
extern int FUN_00538260();
extern int FUN_00538730();
extern int FUN_00538940();
extern int FUN_005397a0();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int strcpy();
extern int strlen();

int __stdcall FUN_0044d1e0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        char local_10;
        char local_f;
        unsigned char local_e;
        char pad_1[1];
        int local_c;
        int local_8;
        char pad_2[4];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_2) {
    case 0x110:
        centre_window(param_1, main_window);
        DAT_0069c8b4 = param_1;
        _f.local_14 = GetDlgItem(param_1, 0x3f5);
        FUN_0044d030(_f.local_14);
        _f.local_14 = GetDlgItem(param_1, 0x3f7);
        _f.local_8 = FUN_00538260();
        if (_f.local_8 >= 0) {
            SetWindowTextA(_f.local_14, *(int *)(DAT_005487d8 + 0x30));
        }
        _f.local_c = strlen("GPM2 - ");
        strcpy((int)(DAT_0054e6c0 + 0xfc), *(int *)(DAT_005487d8 + 0x30) + _f.local_c);
        return 1;
    case 0x113:
        FUN_00402ac0(param_3);
        break;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)param_3 >> 0x10 & 0xffff) {
            case 1:
                _f.local_10 = 4;
                _f.local_f = network_player;
                _f.local_e = SendDlgItemMessageA(param_1, 0x3f5, 0x147, 0, 0);
                _f.local_e = SendDlgItemMessageA(param_1, 0x3f5, 0x150, _f.local_e, 0);
                FUN_005397a0(0xfc, (int)&_f.local_10, 3);
                break;
            }
            return 1;
        case 0x3f2:
            DAT_0069c8b4 = 0;
            EndDialog(param_1, 0);
            FUN_00538940();
            FUN_00538730();
            show_career_options_page();
            break;
        }
    case 0x10:
        DAT_0069c8b4 = 0;
        EndDialog(param_1, 1);
        break;
    }
    return 0;
}
