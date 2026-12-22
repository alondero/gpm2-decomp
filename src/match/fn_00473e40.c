// MATCH: exact
// Oracle function at virtual address 0x00473e40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0069f4e0;
extern char DAT_0069f500;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00450ad0(void);
int FUN_004707d0();
int FUN_00474040(int param_1);
int FUN_00475610(void);

void FUN_00473e40(void)
{
#pragma pack(push, 1)
    struct {
        char * text3;
        char * caption3;
        char * text2;
        char * caption2;
        char * text;
        char * caption;
    } _f;
#pragma pack(pop)

    switch(DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_004707d0();
        break;
    case 2:
        if (*(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) != 0) {
            FUN_00474040(0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x17ca, &DAT_006e8a00, 0xff);
            _f.caption = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3acc, &DAT_006dace0, 0xff);
            _f.text = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.text, _f.caption, 0);
        }
        break;
    case 3:
        if (FUN_00475610() < 1) {
            if (*(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) > 0) {
                LoadStringA(DAT_006f7348, 0x2264, &DAT_006e8a00, 0xff);
                _f.caption2 = &DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2397, &DAT_006dace0, 0xff);
                _f.text2 = &DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.text2, _f.caption2, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x2264, &DAT_006e8a00, 0xff);
                _f.caption3 = &DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2396, &DAT_006dace0, 0xff);
                _f.text3 = &DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.text3, _f.caption3, 0);
            }
        }
        else {
            FUN_00474040(1);
        }
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
