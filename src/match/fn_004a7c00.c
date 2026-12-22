// MATCH: exact
// Oracle function at virtual address 0x004a7c00.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_006610f8;
extern unsigned int DAT_0069c994;
extern unsigned short DAT_0069cbb0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_00713cf0;
extern char s_helm1_edy_00718b9c[];
extern char s_im0013_3_pcx_00718b8c[];
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_004039a0();
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
char * FUN_0040f7c0(int param_1, char *param_2);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004126e0(void);
unsigned int FUN_00414580(int param_1);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
char * FUN_00520450(char *param_1);

void FUN_004a7c00(void)
{
    struct {
        int temp;
        int row;
        int loop;
        unsigned char text[100];
    } f;

    f.row = 0;
    FUN_00411d80(s_im0013_3_pcx_00718b8c, 4);
    for (f.loop = 0; f.loop < 3; f.loop = f.loop + 1) {
        f.row = (int)(short)(&DAT_0069cbb0)[f.loop * 0xd];
        FUN_004a7e80((int)*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8),
            *(unsigned char *)(f.row * 0x606 + 0x26 + DAT_00638ba8), f.loop, 0x7fff);
        f.temp = FUN_00520450(FUN_004087b0((int)*(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8)));
        DAT_006dd4f8 = 10;
        FUN_00403d00(f.temp, f.loop * 0xd6 + 0x72, 0xb, 9);
        DAT_006dd4f8 = 0xdc;
        FUN_00403d00(f.temp, f.loop * 0xd6 + 0x70, 9, 9);
        if ((&DAT_0069eb3b)[*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
            DAT_0069c994 = (int)*(short *)(f.row * 0x606 + 0xc + DAT_00638ba8);
        }
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(FUN_0040f7c0(f.loop + 1, f.text), f.loop * 0xd6 + 0x37, 0x19a, 9);
        FUN_00403460(s_helm1_edy_00718b9c, DAT_006f7344, 0x1000, FUN_00414580((int)*(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8)));
        FUN_004091c0(0, f.loop * 0xd6 + 0x78, 0x108, 0x40, 0x40, DAT_006f7344);
    }
    DAT_0069c994 = DAT_0069c994 * 0xd6;
    DAT_0069c994 = DAT_0069c994 + 0x8c;
    FUN_004126e0();
    FUN_004091c0(DAT_006610f8, DAT_0069c994, 100, 0x46, 0x3c, DAT_00713cf0);
}
