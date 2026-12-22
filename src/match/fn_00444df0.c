// MATCH: exact
// Oracle function at virtual address 0x00444df0.

#define WIN32_LEAN_AND_MEAN
#define _itoa _itoa_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _itoa
#undef strcat
#undef strcpy

#define b (((unsigned int)(a) << 8) | (unsigned char)(b))

extern char DAT_0069c880;
extern char DAT_0069c882;
extern char DAT_0069c910;
extern char DAT_006b4700;
extern short DAT_006b470e;
extern char DAT_006b4710;
extern char DAT_006b472c;
extern char DAT_00715080;
extern char DAT_007172a8;
extern char DAT_007172b0;
extern int active_control;
extern int window_handle;
int show_main_page(void);
int FUN_00445380(int param_1);
int show_page(unsigned int param_1);
int activate_window(int param_1);
int close_window(int param_1);
int _itoa();
int strcat();
int strcpy();

void FUN_00444df0(void)
{
    struct {
        int coord;
        int loop;
        char local_6c[52];
        char local_38[52];
    } f;

    f.loop = 0;
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (DAT_006b470e >= 0x13) {
            DAT_006b470e = 0;
        }
        else {
            (&DAT_006b470e)[0] = 1 + DAT_006b470e;
        }
        DAT_00715080 = 0xff;
        if ((DAT_006b470e < 0) || (0x13 < DAT_006b470e)) {
            DAT_006b470e = 0;
        }
        strcpy(f.local_6c, &DAT_007172a8);
        _itoa((&DAT_006b470e)[0] + 1, f.local_38, 10);
        strcat(f.local_6c, f.local_38);
        strcat(f.local_6c, &DAT_007172b0);
        strcpy(&DAT_006b4700, f.local_6c);
        f.coord = window_handle;
        activate_window(0);
        show_page(0);
        break;
    case 8:
        for (f.loop = 0; f.loop < 0xb; f.loop = f.loop + 1) {
            *(unsigned short *)(&DAT_006b4710 + f.loop * 2) = *(unsigned short *)(&DAT_0069c880 + f.loop * 4);
            *(unsigned short *)(&DAT_006b472c + f.loop * 2) = *(unsigned short *)(&DAT_0069c882 + f.loop * 4);
        }
        strcpy(&DAT_006b4700, &DAT_0069c910);
    case 7:
        close_window(1);
        show_main_page();
        break;
    default:
        FUN_00445380(active_control - 2);
        activate_window(0);
        show_page(0);
        break;
    }
}
