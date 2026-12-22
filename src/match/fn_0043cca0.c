// MATCH: exact
// Oracle function at virtual address 0x0043cca0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004ab610(void);
int FUN_004ab680(void);

void FUN_0043cca0(int param_1, int param_2)
{
    struct {
        char *changed_message;
        char *changed_title;
        char *first_message;
        char *first_title;
        int initial;
    } local;

    local.initial = (&DAT_0069eb3b)[param_2 * 0xe78];
    if (DAT_0069f2a4 != 0) {
        LoadStringA(DAT_006f7348, 0x1163, &DAT_006e8a00, 0xff);
        local.first_title = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x23b2, &DAT_006dace0, 0xff);
        local.first_message = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, local.first_message, local.first_title, 0);
    }
    else {
        (&DAT_0069eb3b)[param_2 * 0xe78]++;

        if (2 < (unsigned char)(&DAT_0069eb3b)[param_2 * 0xe78]) {
            (&DAT_0069eb3b)[param_2 * 0xe78] = 0;
        }
        if (FUN_004ab610() == 0) {
            (&DAT_0069eb3b)[param_2 * 0xe78] = 1;
        }
        if ((&DAT_0069eb3b)[param_2 * 0xe78] == 1) {
            if (4 < FUN_004ab610()) {
                (&DAT_0069eb3b)[param_2 * 0xe78] = 2;
            }
        }
        if ((&DAT_0069eb3b)[param_2 * 0xe78] == 2) {
            if (FUN_004ab680() >= 4) {
                (&DAT_0069eb3b)[param_2 * 0xe78] = 0;
            }
        }
        if ((&DAT_0069eb3b)[param_2 * 0xe78] == local.initial) {
            LoadStringA(DAT_006f7348, 0x1163, &DAT_006e8a00, 0xff);
            local.changed_title = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1162, &DAT_006dace0, 0xff);
            local.changed_message = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, local.changed_message, local.changed_title, 0);
        }
        else {
            FUN_004091c0((unsigned char)(&DAT_0069eb3b)[param_2 * 0xe78] + 2, 0x23f, param_1, 0x10, 0x10, DAT_006e8ed0);
            FUN_0044d670(0x23f, param_1, 0x25d, param_1 + 0x10);
        }
    }
}
