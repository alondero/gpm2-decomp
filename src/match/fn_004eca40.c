// MATCH: exact
// Oracle function at virtual address 0x004eca40.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

extern unsigned char DAT_005b0ab0;
extern unsigned char DAT_005b0bd0;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f61c;
unsigned int FUN_00511610(unsigned int *param_1, unsigned int *param_2);
int qsort();

void FUN_004eca40(void)
{
    struct {
        unsigned char table[80];
        int pad;
        int local_c;
        int local_8;
    } s;

    s.local_8 = 0;
    DAT_0069c994 = 0;
    for (s.local_c = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        if ((&DAT_0069eb3b)[s.local_c * 0xe78] != 2) {
            s.table[DAT_0069c994 * 6 + 4] = (unsigned char)s.local_c;
            *(unsigned int *)(s.table + DAT_0069c994 * 6) =
                0xffffff - (unsigned int)*(unsigned short *)(&DAT_0069f61c + s.local_c * 0xe78);
            DAT_0069c994 = DAT_0069c994 + 1;
        }
    }
    qsort(s.table, DAT_0069c994, 6, FUN_00511610);
    for (s.local_c = 0; s.local_c < ((int)DAT_0069c994 + 0); s.local_c = s.local_c + 1) {
        *(unsigned char **)(&DAT_005b0bd0 + s.local_c * 4) =
            &DAT_0069eb30 + (unsigned int)s.table[s.local_c * 6 + 4] * 0xe78;
        (&DAT_005b0ab0)[s.local_c] = s.table[s.local_c * 6 + 4];
    }
}
