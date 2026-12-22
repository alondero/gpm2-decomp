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
#include "news.h"
#include "engine.h"

extern short race_index;
extern unsigned char season_number;
extern char manufacturer_names;
extern char text_buffer;
extern int app_instance;
char * trim_name(char *name, char *trimmed);
char add_story(int list, void *story);
int memset();
int rand();
int sprintf();
int strcpy();

void improve_engines(void)
{
    char *this_slot;
    unsigned char buffer_j[16];
    char the_text[200];
    char text_2[20];
    struct {
        unsigned short local_64;
        unsigned short local_62;
    } record_a;
    struct {
        unsigned char gap_5c[6];
        unsigned short local_5a;
    } the_record;
    unsigned char gap[4];
    unsigned int local_54;
    int other_engine;
    unsigned char trimmed_2[72];

    memset(buffer_j, 0, 0x10);
    strcpy(text_2, "img63.pcx");
    record_a.local_64 = 0x139;
    record_a.local_62 = 0x96;
    the_record.local_5a = 0x29;
    local_54 = 0;
    for (other_engine = 0; other_engine < 0x10; other_engine = other_engine + 1) {
        if (((rand() * 3) / 0x7fff == 0) && (buffer_j[engines[other_engine].manufacturer] == 0))
        {
            engines[other_engine].horsepower = engines[other_engine].horsepower + 10
                ;
            engines[other_engine].age = 0;
            if ((season_number != 9) || (race_index != 0)) {
                trim_name(&manufacturer_names + engines[other_engine].name * 0x14, trimmed_2);
                LoadStringA(app_instance, 0x25f7, &text_buffer, 0xff);
                this_slot = &text_buffer;
                sprintf(the_text, this_slot, trimmed_2);
                add_story(latest_news.stories, the_text);
            }
        }
        buffer_j[engines[other_engine].manufacturer] = 1;
    }
}
