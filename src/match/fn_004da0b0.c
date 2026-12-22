// MATCH: exact
// Oracle function at virtual address 0x004da0b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb9a;
extern unsigned char DAT_005beb9e;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071a88c;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427c40(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
char * FUN_00477ad0(char *param_1, char *param_2);
unsigned char * FUN_004a63f0(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_004da0b0(int param_1)
{
    struct {
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        unsigned char temp[32];
        int row;
        char text[252];
    } f;

    f.row = 0x7c;
    LoadStringA(DAT_006f7348, 0xfe8, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    sprintf(f.text, f.cache1, FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[param_1 * 0xe78]], f.temp));
    FUN_004039a0(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    LoadStringA(DAT_006f7348, 0xbea, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache2, 0x78, 100, 0);
    LoadStringA(DAT_006f7348, 0xbeb, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    sprintf(f.text, f.cache3,
        (&PTR_s_Alonso_Oil_0071e380)
        [*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)]);
    FUN_004039a0(f.text, 0x78, 0x57, 0);
    f.row = f.row + 0x10;
    LoadStringA(DAT_006f7348, 0xbec, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache4, 0x78, f.row, 0);
    LoadStringA(DAT_006f7348, 0xbed, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    sprintf(f.text, f.cache5,
        FUN_004a63f0(&DAT_0071a88c,
        *(unsigned int *)(&DAT_005beb9a + DAT_0069c99c * 0x2a + param_1 * 0xb7c)),
        (unsigned int)*(unsigned short *)(&DAT_005beb9e + DAT_0069c99c * 0x2a + param_1 * 0xb7c));
    f.row = f.row + 0x10;
    FUN_004039a0(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    FUN_00427c40((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)], 0x122, f.row + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)], 0x122,
        f.row + 0x32, 0);
}
