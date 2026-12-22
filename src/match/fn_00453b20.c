// MATCH: exact
// Oracle function at virtual address 0x00453b20.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069f16c;
extern int DAT_006dc704;
extern char s_part_part10_edy_00717708[];
extern char s_part_part_d_edy_007176f8[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned char * FUN_004c9950(int param_1, int param_2);
int sprintf();

void FUN_00453b20(void)
{
    struct {
        int loop;
        int value;
        char text[20];
    } f;
    for (f.loop = 0; f.loop < 8; f.loop = f.loop + 1) {
        sprintf(f.text, s_part_part_d_edy_007176f8, f.loop);
        if (DAT_00645d02 == 6) {
            f.value = (int)FUN_004c9950(DAT_0069c994, f.loop);
            f.value = (unsigned int)(unsigned char)*(&DAT_0069f16c + (DAT_0069c994 * 0xe78) * 1 + f.loop * 0x10 + f.value);
        }
        else {
            f.value = fitted_part(DAT_0069c994, DAT_0069c998, f.loop, 0, 2);
        }
        load_file_block(f.text, f.loop * 0x14a0 + DAT_006dc704, 0x14a0, f.value);
    }
    load_file_block(s_part_part10_edy_00717708, DAT_006dc704 + 0xa500, 0x14a0, fitted_part(DAT_0069c994, DAT_0069c998, 10, 0, 2));
}
