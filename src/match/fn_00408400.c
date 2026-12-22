// MATCH: exact
// Oracle function at virtual address 0x00408400.

extern char DAT_006dace0[];
extern char DAT_006dd3f0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715008[];
extern char DAT_007152e0[];
extern char DAT_007152f8[];
extern int FUN_00403340();
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall GetPrivateProfileStringA(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int sprintf();
extern int toupper();

int FUN_00408400(void)
{
    int local_170_k;
    int local_16c_j;
    int local_168_k;
    int local_164_k;
    char local_160[200];
    char local_98_a[4];
    unsigned char local_94_a;
    char local_90_a;
    char local_8c_p[16];
    char local_7c_p[20];
    char local_68_a[100];
    int local_4_l;

    local_4_l = 0;
    GetPrivateProfileStringA((int)DAT_007152f8, "CD", "d:\\", (int)&local_90_a, 0x14, (int)DAT_007152e0);
    local_94_a = DAT_006dd3f0;
    *(char *)DAT_00715008 = local_90_a;
    sprintf((int)(DAT_00715008 + 1), ":\\gpm2\\tunnel1.wtd");
    while (local_4_l == 0) {
        if (toupper(*(char *)DAT_00715008) == toupper(local_94_a)) {
        }
        else {
            local_4_l = FUN_00403340((int)DAT_00715008, (int)local_7c_p, 0x14);
        }
        if (FUN_00403340("clear.bat", (int)local_7c_p, 2) != 0) {
            if (local_4_l == 0) {
                *(char *)DAT_00715008 = 0;
            }
            local_4_l = 1;
        }
        else {
            if (local_4_l != 0) {
                for (local_168_k = 0; local_168_k < 4; local_168_k++) {
                    sprintf((int)local_160, "%c:\\gpm2\\wal\\ig%d_m.wav", *(char *)DAT_00715008, local_168_k + 1);
                    local_164_k = _lopen((int)local_160, 0);
                    _llseek(local_164_k, 0x1ea45c, 0);
                    if (_lread(local_164_k, (int)local_98_a, 2) != 2) {
                        local_4_l = 0;
                    }
                    _lclose(local_164_k);
                }
            }
        }
        if (local_4_l == 0) {
            LoadStringA(DAT_006f7348, 0x21fc, (int)DAT_006dace0, 0xff);
            local_16c_j = (int)DAT_006dace0;
            sprintf((int)local_68_a, local_16c_j, *(char *)DAT_00715008);
            LoadStringA(DAT_006f7348, 0x21fd, (int)DAT_006e8a00, 0xff);
            local_170_k = (int)DAT_006e8a00;
            if (FUN_0044d760(DAT_006e932c, (int)local_68_a, local_170_k, 5) == 2) {
                local_4_l = 1;
                *(char *)DAT_00715008 = 0;
                return 0;
            }
        }
        else {
            sprintf((int)(DAT_00715008 + 1), ":\\gpm2\\");
        }
    }
}
