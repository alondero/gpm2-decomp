// MATCH: exact
// Oracle function at virtual address 0x0050a530.

extern int DAT_0057b294;
extern unsigned char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_006e932c;
void FUN_005066c0();
void FUN_00504cf0();
void FUN_00507e90();
void FUN_0044d760();
void FUN_0043b8a0();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void FUN_0050a530(char param_1)
{
    struct frame {
        int fallback;
        int third;
        int first;
        int second;
    } f;

    FUN_005066c0();
    DAT_0057b294 = 0;
    FUN_00504cf0();
    FUN_00507e90();
    switch (param_1) {
    case 2:
        LoadStringA(DAT_006f7348, 0x3b64, (char *)DAT_006dace0, 0xff);
        f.second = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.second, (int)"Grand Prix Manager 2", 0);
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x3b65, (char *)DAT_006dace0, 0xff);
        f.first = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.first, (int)"Grand Prix Manager 2", 0);
        break;
    case 3:
        LoadStringA(DAT_006f7348, 0x3b66, (char *)DAT_006dace0, 0xff);
        f.third = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.third, (int)"Grand Prix Manager 2", 0);
        break;
    default:
        LoadStringA(DAT_006f7348, 0x3b60, (char *)DAT_006dace0, 0xff);
        f.fallback = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.fallback, (int)"Grand Prix Manager 2", 0);
        break;
    }
    FUN_0043b8a0();
}
