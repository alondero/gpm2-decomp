// MATCH: exact
// Oracle function at virtual address 0x004e5540.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define qsort qsort_hidden
#include <windows.h>
#undef memmove
#undef qsort

extern char high_scores;
extern short high_score_count;
extern char s_records_dat_0071abd4[];
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
unsigned int compare_high_scores();
int memmove();
int qsort();

void insert_high_score(int data)
{
    int index;

    if ((int)(&high_scores + 0) + 0x384 != data) {
        memmove((int)(&high_scores + 0) + 0x384, data, 0x3c);
    }
    qsort(&high_scores, 0x10, 0x3c, compare_high_scores);
    data = (int)&high_scores;
    for (index = 0; index < 0xf; index = index + 1) {
        if ((unsigned int)(unsigned char)*(char *)(data + 0x3a) != 0) {
            *(char *)(data + 0x3a) = 0;
            if ((int)high_score_count < 0xf) {
                ++high_score_count;
            }
        }
        else {
            data = data + 0x3c;
        }
    }
    save_file(s_records_dat_0071abd4, &high_scores, 0x3c2);
}
