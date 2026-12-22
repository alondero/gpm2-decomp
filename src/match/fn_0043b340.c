// MATCH: exact
// Oracle function at virtual address 0x0043b340.

#define WIN32_LEAN_AND_MEAN
#define fclose fclose_hidden
#define fgets fgets_hidden
#define fopen fopen_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include <stdio.h>
#undef fclose
#undef fgets
#undef fopen
#undef strchr
#undef strcpy

extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3940;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_00716830;
extern char s_persname_dat_00716834[];
char * FUN_00477ad0(char *param_1, char *param_2);
int fclose();
int fgets();
int fopen();
int strchr();
int strcpy();

void FUN_0043b340(void)
{
    struct {
        int counter;
        char *newline;
        FILE *file;
        char text[80];
    } f;

    f.counter = 0;
    f.file = fopen(s_persname_dat_00716834, &DAT_00716830);
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0xe)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_0069e0f0 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x4e)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_006b1620 + f.counter++ * 0x15, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x20)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_006b10e0 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x20)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_006aceb0 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x20)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_0069dc50 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x20)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_006b30e0 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x10)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_0069e890 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x10)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_006b60d0 + f.counter++ * 0x14, f.text);
        }
    }
    f.counter = 0;
    while ((fgets(f.text, 0x50, f.file) != 0) && (f.counter < 0x32)) {
        if (f.text[0] != '/') {
            f.newline = strchr(f.text, 10);
            if (f.newline != (char *)0x0) {
                *f.newline = 0;
            }
            FUN_00477ad0(f.text, f.text);
            strcpy(&DAT_006b3940 + f.counter++ * 0x14, f.text);
        }
    }
    fclose(f.file);
}
