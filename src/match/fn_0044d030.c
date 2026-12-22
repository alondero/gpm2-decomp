// MATCH: exact
// Oracle function at virtual address 0x0044d030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0057b2e6;
extern unsigned char DAT_00589f21;
extern char DAT_0069c930;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;

void FUN_0044d030(HWND param_1)
{
    int local_c;
    WPARAM local_8;
    int local_10;

    SendMessageA(param_1, 0x14b, 0, 0);
    local_8 = 0;
    for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
        if (((unsigned char)(&DAT_0069c930)[0 + local_c] >= 100) || ((unsigned char)(&DAT_0069c930)[0 + local_c] == (&DAT_0057b2e6)[0])) {
            local_10 = SendMessageA(param_1, 0x143, 0,
                (LPARAM)(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[local_c * 0xe78] * 0x14));
            SendMessageA(param_1, 0x151, local_8, local_c);
            local_8 = local_8 + 1;
            if ((unsigned char)(&DAT_0069c930)[local_c] == DAT_0057b2e6) {
                (&DAT_00589f21)[DAT_0057b2e6 * 0x22] = (unsigned char)local_c;
            }
        }
    }
    SendMessageA(param_1, 0x14d, 0xffffffff,
        (LPARAM)(&DAT_0069e0f0 +
        (unsigned int)(unsigned char)(&DAT_0069eb30)
        [(unsigned int)(unsigned char)(&DAT_00589f21)[DAT_0057b2e6 * 0x22] * 0xe78] * 0x14
        ));
}
