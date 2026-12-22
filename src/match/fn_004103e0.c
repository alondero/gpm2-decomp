// MATCH: exact
// Oracle function at virtual address 0x004103e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#include <windows.h>
#undef sprintf
#undef strcat

extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_006b3d28;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715410;
extern unsigned char DAT_00715be8;
extern unsigned char DAT_00715bec;
extern unsigned char DAT_00715bf0;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004875c0(void);
int FUN_004f4b30(void);
int FUN_004f5540(void);
int FUN_004f55b0(void);
int FUN_004f8bf0(void);
int FUN_004f8c20(void);
int sprintf();
int strcat();

int FUN_004103e0(void)
{
    struct {
        char *title4;
        char *title3;
        char *title2;
        char *title1;
        int result;
        char text[500];
    } s;

    if (DAT_00715410 != 0) {
        return 2;
    }
    DAT_00715410 = 1;
    FUN_004f5540();
    FUN_004f8bf0();
    LoadStringA(DAT_006f7348, 0x128e, &DAT_006dace0, 0xff);
    s.title1 = &DAT_006dace0;
    sprintf(s.text, &DAT_00715be8, s.title1);
    if (DAT_006b3d28 != 0) {
        strcat(s.text, &DAT_00715bec);
        LoadStringA(DAT_006f7348, 0x3b81, &DAT_006dace0, 0xff);
        s.title2 = &DAT_006dace0;
        strcat(s.text, s.title2);
    }
    strcat(s.text, &DAT_00715bf0);
    LoadStringA(DAT_006f7348, 0x251c, &DAT_006dace0, 0xff);
    s.title3 = &DAT_006dace0;
    strcat(s.text, s.title3);
    LoadStringA(DAT_006f7348, 0x12ef, &DAT_006e8a00, 0xff);
    s.title4 = &DAT_006e8a00;
    s.result = FUN_0044d760(DAT_006e932c, s.text, s.title4, 0x31);
    if (s.result == 2) {
        FUN_004f8c20();
        FUN_004f55b0();
    }
    else {
        FUN_004f4b30();
    }
    if ((DAT_0066dc37 != 0) || ((DAT_0066e508 & 8) != 0)) {
        FUN_004875c0();
    }
    DAT_00715410 = 0;
    return s.result;
}
