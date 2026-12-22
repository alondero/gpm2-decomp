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

extern char latest_news;
extern short race_index;
extern unsigned char season_number;
extern char manufacturer_names;
extern char text_buffer;
extern int app_instance;
extern char s_img63_pcx_007198c0[];
char * trim_name(char *name, char *trimmed);
char FUN_004e77e0(int param_1, void *buffer);
int memset();
int rand();
int sprintf();
int strcpy();

void FUN_004bf630(void)
{
    struct frame {
        char *slot;
        unsigned char buffer [16];
        char text [200];
        char text_2 [20];
        unsigned short local_64;
        unsigned short local_62;
        unsigned char gap_5c [6];
        unsigned short local_5a;
        unsigned char gap_54 [4];
        unsigned int local_54;
        int engine;
        unsigned char trimmed [72];
    } f;

    memset(f.buffer, 0, 0x10);
    strcpy(f.text_2, s_img63_pcx_007198c0);
    f.local_64 = 0x139;
    f.local_62 = 0x96;
    f.local_5a = 0x29;
    f.local_54 = 0;
    for (f.engine = 0; f.engine < 0x10; f.engine = f.engine + 1) {
        if (((rand() * 3) / 0x7fff == 0) && (f.buffer[engines[f.engine].manufacturer] == 0))
        {
            engines[f.engine].horsepower = engines[f.engine].horsepower + 10
                ;
            engines[f.engine].age = 0;
            if ((season_number != 9) || (race_index != 0)) {
                trim_name(&manufacturer_names + engines[f.engine].name * 0x14, f.trimmed);
                LoadStringA(app_instance, 0x25f7, &text_buffer, 0xff);
                f.slot = &text_buffer;
                sprintf(f.text, f.slot, f.trimmed);
                FUN_004e77e0(&latest_news, f.text);
            }
        }
        f.buffer[engines[f.engine].manufacturer] = 1;
    }
}
