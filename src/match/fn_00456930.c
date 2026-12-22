// MATCH: exact
// Oracle function at virtual address 0x00456930.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);
int FUN_00456520(int param_1, int param_2);
int sprintf();

void FUN_00456930(void)
{
    struct {
        int text;
        int local_6c;
        char local_68[100];
    } s;

    s.local_6c = 0;
    FUN_0044ad40(3, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x1a10, &DAT_006dace0, 0xff);
    s.text = (int)&DAT_006dace0;
    sprintf(s.local_68, s.text, (&PTR_s_Electrical_System_0071d330)[DAT_0069c99c]);
    FUN_00406de0(s.local_68, 0x14, 0x1e, 0, 0xdc);
    for (; s.local_6c < 0x10; s.local_6c = s.local_6c + 1) {
        FUN_00456520(s.local_6c, 0);
    }
}
