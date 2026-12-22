// MATCH: exact
// Oracle function at virtual address 0x00516dd0.

extern int DAT_0069c994;
extern char DAT_006ad160[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071be80[];
extern char DAT_0071be88[];
extern int DAT_0071be90;
extern char DAT_0071d330[];
extern int FUN_00406de0();
extern int FUN_00441710();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void FUN_00516dd0(void)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        char local_68[100];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = *(char *)(DAT_006ad160 + FUN_00441710(DAT_0069c994) * 0x4c) >> 1;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1cb9, (int)DAT_006dace0, 0xff);
    _f.local_70 = (int)DAT_006dace0;
    sprintf((int)_f.local_68, _f.local_70, *(int *)(DAT_0071d330 + *(unsigned char *)(DAT_0071be80 + DAT_0071be90) * 4));
    FUN_00406de0((int)_f.local_68, 0x23, 0x1e, 0, 0xb);
    switch (_f.local_4) {
    case 0:
        LoadStringA(DAT_006f7348, 0x899, (int)DAT_006dace0, 0xff);
        _f.local_74 = (int)DAT_006dace0;
        strcpy((int)_f.local_68, _f.local_74);
        break;
    case 1:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2) * rand() / 0x7fff;
        break;
    case 2:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2) - 0x64 + rand() * 0xc8 / 0x7fff;
        break;
    case 3:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2) - 0x32 + rand() * 0x64 / 0x7fff;
        break;
    default:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2);
        break;
    }
    if (_f.local_6c <= 0) {
        _f.local_6c = -_f.local_6c;
    }
    if (_f.local_6c < 0x64) {
        _f.local_6c = 0x64;
    }
    if (_f.local_4 != 0) {
        LoadStringA(DAT_006f7348, 0x89a, (int)DAT_006dace0, 0xff);
        _f.local_78 = (int)DAT_006dace0;
        sprintf((int)_f.local_68, _f.local_78, _f.local_6c / 0xa);
    }
    FUN_00406de0((int)_f.local_68, 0x23, 0x2e, 0, 0xb);
    LoadStringA(DAT_006f7348, 0x1cba, (int)DAT_006dace0, 0xff);
    _f.local_7c = (int)DAT_006dace0;
    FUN_00406de0(_f.local_7c, 0x23, 0x3c, 0, 0x64);
}
