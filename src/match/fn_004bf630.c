// MATCH: exact
// Oracle function at virtual address 0x004bf630.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
#undef rand
#undef sprintf
#undef strcpy
#include "engine.h"

extern char DAT_005b4300;
extern short race_index;
extern unsigned char season_number;
extern char manufacturer_names;
extern char text_buffer;
extern int app_instance;
extern char s_img63_pcx_007198c0[];
char * trim_name(char *param_1, char *param_2);
char FUN_004e77e0(int param_1, void *param_2);
int memset();
int rand();
int sprintf();
int strcpy();

void FUN_004bf630(void)
{
    struct frame {
        char *slot;
        unsigned char local_150 [16];
        char local_140 [200];
        char local_78 [20];
        unsigned short local_64;
        unsigned short local_62;
        unsigned char gap_5c [6];
        unsigned short local_5a;
        unsigned char gap_54 [4];
        unsigned int local_54;
        int local_50;
        unsigned char local_4c [72];
    } f;

    memset(f.local_150, 0, 0x10);
    strcpy(f.local_78, s_img63_pcx_007198c0);
    f.local_64 = 0x139;
    f.local_62 = 0x96;
    f.local_5a = 0x29;
    f.local_54 = 0;
    for (f.local_50 = 0; f.local_50 < 0x10; f.local_50 = f.local_50 + 1) {
        if (((rand() * 3) / 0x7fff == 0) && (f.local_150[engines[f.local_50].manufacturer] == 0))
        {
            engines[f.local_50].horsepower = engines[f.local_50].horsepower + 10
                ;
            engines[f.local_50].age = 0;
            if ((season_number != 9) || (race_index != 0)) {
                trim_name(&manufacturer_names + engines[f.local_50].name * 0x14, f.local_4c);
                LoadStringA(app_instance, 0x25f7, &text_buffer, 0xff);
                f.slot = &text_buffer;
                sprintf(f.local_140, f.slot, f.local_4c);
                FUN_004e77e0(&DAT_005b4300, f.local_140);
            }
        }
        f.local_150[engines[f.local_50].manufacturer] = 1;
    }
}
