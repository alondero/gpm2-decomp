// MATCH: exact
// Oracle function at virtual address 0x0044fa80.

#define WIN32_LEAN_AND_MEAN
#define tolower tolower_hidden
#include <windows.h>
#undef tolower

struct record_flag_bit {
    unsigned int enabled:1;
};

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern int unused_15;
typedef int code();

extern char DAT_00692f70;
extern char DAT_00692f74;
extern char DAT_00692f7c;
extern char DAT_00692f88;
extern unsigned char DAT_00692fac;
extern int (*DAT_00695f04)();
extern int (*DAT_00695f08)();
extern int DAT_00695f14;
extern int DAT_00715078;
extern int DAT_0071760c;
extern int DAT_00717610;
unsigned int FUN_00407560(unsigned int param_1, unsigned int param_2);
int FUN_0040a750(void);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044f460(int param_1, int param_2);
int FUN_00451550(void);
int tolower();

void FUN_0044fa80(void)
{
    int candidate;
    int index;

    index = 0;
    if (((DAT_00715078 == 0x20) || (DAT_00715078 == 0xd)) && (DAT_00695f14 != 0)) {
        FUN_00451550();
        DAT_00717610 = DAT_00695f14;
        FUN_0044eb90(DAT_00717610, 0x40);
        goto function_done;
    dead_enter_scan:
        goto bottom_scan;
    }
    {
        if (DAT_00715078 == 0x70) {
            FUN_0040a750();
        }
        else if (DAT_00715078 == 9) {
            candidate = DAT_00695f14 + 1;
            for (index = 0; index < DAT_0071760c; index = index + 1) {
                if (candidate >= DAT_0071760c) {
                    candidate = 1;
                }
                if (*(int *)(&DAT_00692f7c + candidate * 0x40) - *(int *)(&DAT_00692f74 + candidate * 0x40) ==
                    0x3c) {
                    if (((struct record_flag_bit *)(&DAT_00692fac + candidate * 0x40))->enabled == 0) {
                        if (DAT_00695f14 == candidate) {
                            DAT_00695f14 = 0;
                            FUN_0044f460(candidate, 1);
                        }
                        else {
                            FUN_00451550();
                            index = DAT_00695f14;
                            DAT_00695f14 = candidate;
                            FUN_0044f460(index, 1);
                            FUN_0044f460(DAT_00695f14, 1);
                            break;
                        }
                    }
                }
            candidate_next:
                candidate = candidate + 1;
            }
        }
    bottom_scan:
        if ((DAT_00717610 != 0x270f) && (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) != 10)) goto function_done;
    scan_start:
        {
            for (index = 0; index < DAT_0071760c; index = index + 1) {
                if (FUN_00407560(*(unsigned int *)(&DAT_00692f88 + index * 0x40), DAT_00715078) == 1) {
                    if (((struct record_flag_bit *)(&DAT_00692fac + index * 0x40))->enabled == 0) {
                        if (*(int *)(&DAT_00692f70 + index * 0x40) == 4) {
                            DAT_00717610 = index;
                            (*DAT_00695f04)();
                            DAT_00717610 = 9999;
                            return;
                        }
                        DAT_00717610 = index;
                        FUN_0044eb90(DAT_00717610, 0x40);
                        return;
                    }
                }
            scan_next:
                ;
            }
            DAT_00715078 = tolower(DAT_00715078);
            if (DAT_00695f08 != (code *)0x0) {
                (*DAT_00695f08)();
            }
        }
    }
function_done:
    ;
}
