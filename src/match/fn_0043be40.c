// MATCH: exact
// Oracle function at virtual address 0x0043be40.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

extern int DAT_0069c994;
extern char DAT_0069f2a8;
extern int DAT_006b7428;
extern int DAT_006b7430;
extern int DAT_006be744;
extern char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int DAT_0071508c;
extern short _DAT_00716256;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_0043bff0(void);
int FUN_0043c260(void);
int FUN_00449fb0(unsigned char param_1);
unsigned int FUN_00511610();
int qsort();

#pragma pack(push, 1)
struct sort_entry {
    unsigned int score;
    unsigned char value;
    unsigned char unused;
};
struct frame {
    int ff;
    struct sort_entry entries[13];
    unsigned char unused[6];
    int local_10;
    unsigned char local_c[8];
};
#pragma pack(pop)

void FUN_0043be40(void)
{
    struct frame s;

    s.local_10 = 0;
    s.local_c[0] = 2;
    s.local_c[1] = 5;
    s.local_c[2] = 7;
    s.local_c[3] = 10;
    s.local_c[4] = 0xc;
    for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        s.entries[s.local_10].value = (unsigned char)s.local_10;
        s.entries[s.local_10].score = (unsigned int)(unsigned char)(&DAT_0069f2a8)[s.local_10 * 0xe78];
    }
    qsort(s.entries, 0xd, 6, FUN_00511610);
    for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        (&DAT_006b7430)[s.local_10] = (unsigned int)s.entries[s.local_10].value;
    }
    DAT_0069c994 = (&DAT_006b7428)[s.local_c[_DAT_00716256]];
    LoadStringA(DAT_006f7348, 0x1ac3, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    FUN_00405b30(s.ff, 0x158, 0x186, 0, FUN_0043bff0, FUN_0043c260);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        FUN_00406630((&DAT_006b7430)[s.local_10] + 2, 0x12, s.local_10 * 0x11 + 0x1e, DAT_006f734c - 0x24, 0x10
            );
    }
    FUN_00406770(0);
}
