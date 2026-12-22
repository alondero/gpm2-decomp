// MATCH: exact
// Oracle function at virtual address 0x0044c620.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned int DAT_0057b2e6;
extern unsigned char DAT_00589f00;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int FUN_00507e90(void);
int strcpy();

void FUN_0044c620(int param_1)
{
    struct {
        int outer_mode;
        int inner_mode;
        int format;
        int entity;
        int row;
        int *entry;
        int packet[6];
        int available;
        int mode;
    } f;

    f.row = 0;
    f.available = 1;
    f.mode = *(int *)(param_1 + 0x10);
    f.entry = (int *)(param_1 + 0x20);
    for (; f.row < 4; f.row = f.row + 1) {
        if (f.entry[5] != 0) {
            f.inner_mode = f.mode;
            goto inner_mode_test;
        inner_mode_body:
            do {
                if (*f.entry != 0) {
                    f.available = 0;
                }
                goto inner_mode_done;
            inner_mode_dead:
                goto inner_mode_done;
            inner_mode_test: ;
            } while (f.inner_mode == 2);
            goto inner_mode_done;
        inner_mode_done:
            ;
        }
        f.entry = f.entry + 6;
    }
    f.outer_mode = f.mode;
    goto outer_mode_test;
outer_mode_body:
    do {
        if (f.available == 0) {
            FUN_00507e90();
            LoadStringA(DAT_006f7348, 0x3a9f, &DAT_006e8a00, 0xff);
            f.entity = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3aa0, &DAT_006dace0, 0xff);
            f.format = (int)&DAT_006dace0;
            FUN_0044d760(DAT_006e932c, f.format, f.entity, 0);
        }
        else {
            f.packet[4] = 3;
            f.packet[0] = DAT_0069c994;
            f.packet[1] = DAT_0057b2e6;
            strcpy(&DAT_00589f00 + DAT_0057b2e6 * 0x22 + 4,
                &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14);
            FUN_00506b90(0xfc, 0, f.packet, 0);
        }
        goto function_done;
    outer_mode_dead:
        goto function_done;
    outer_mode_test: ;
    } while (f.outer_mode == 2);
    goto function_done;
function_done:
    ;
}
