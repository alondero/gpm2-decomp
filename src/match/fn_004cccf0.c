// MATCH: exact
// Oracle function at virtual address 0x004cccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern int DAT_006e932c;
extern char s_ERROR_0071993c[];
extern char s_drivers__d_and__d_point_to_the_s_0071990c[];
int sprintf();

void FUN_004cccf0(void)
{
    char local_d4 [200];
    int local_c;
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        for (local_c = 0; local_c < 0x4e; local_c = local_c + 1) {
            if ((((&DAT_006adb21)[0 + local_c * 0xae] == (&DAT_006adb21)[local_8 * 0xae]) &&
                ((&DAT_006adb22)[0 + local_c * 0xae] == (&DAT_006adb22)[local_8 * 0xae])) &&
                ((local_c + 0) != local_8)) {
                sprintf(local_d4, s_drivers__d_and__d_point_to_the_s_0071990c, local_c, local_8);
                MessageBoxA(DAT_006e932c, local_d4, s_ERROR_0071993c, 0);
            }
        }
    }
}
