// MATCH: exact
// Oracle function at virtual address 0x004ee3d0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define fgets fgets_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef atoi
#undef fgets
#undef strlen

extern int unused_0;
extern int DAT_005b03e8;
extern unsigned char DAT_005b0490;
extern int DAT_005b04a4;
extern int DAT_005b08d8;
extern unsigned char DAT_005b08e0;
extern unsigned char DAT_005b0a70;
extern unsigned char DAT_005b0a90;
int atoi();
int fgets();
int strlen();

void FUN_004ee3d0(void)
{
    struct frame {
        size_t sVar1;
        int local_6c;
        char local_68 [100];
    } f;

    f.local_6c = 0;
    fgets(f.local_68, 0x62, DAT_005b03e8);
    goto parse_header;
    DAT_005b08d8 = DAT_005b08d8 - 1;
    goto function_end;
parse_header:
    DAT_005b08d8 = atoi(f.local_68);
    fgets(f.local_68, 0x62, DAT_005b03e8);
    DAT_005b04a4 = atoi(f.local_68);
    for (; f.local_6c < (DAT_005b04a4 + 0); f.local_6c = f.local_6c + 1) {
        fgets(&DAT_005b08e0 + f.local_6c * 0x50, 0x62, DAT_005b03e8);
        f.sVar1 = strlen(&DAT_005b08e0 + f.local_6c * 0x50);
        *(unsigned char *)(f.sVar1 + (int)&DAT_005b08e0 - 1 + f.local_6c * 0x50) = 0;
        fgets(f.local_68, 0x62, DAT_005b03e8);
        *(int *)(&DAT_005b0490 + f.local_6c * 4) = atoi(f.local_68);
        fgets(f.local_68, 0x62, DAT_005b03e8);
        *(int *)(&DAT_005b0a70 + f.local_6c * 4) = atoi(f.local_68);
        fgets(f.local_68, 0x62, DAT_005b03e8);
        *(int *)(&DAT_005b0a90 + f.local_6c * 4) = atoi(f.local_68);
    }
function_end:
    ;
}
