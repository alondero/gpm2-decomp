// MATCH: exact
// Oracle function at virtual address 0x00536b90. Workflow: docs/MATCHING.md

extern unsigned char DAT_0054cb90[];
extern unsigned char DAT_0054ccb0[];
extern unsigned char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_0071cba0;
int strcmp();
int sprintf();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int dialog,int item,int message,int wparam,int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance,int id,char *buffer,int size);

void FUN_00536b90(int param_1)
{
    struct frame {
        int text;
        int ii;
        char buf[128];
        int result;
    } f;

    SendDlgItemMessageA(param_1,0x3f4,0x184,0,0);
    for (f.ii = 0; f.ii < 4; f.ii++) {
        if (strcmp((char *)DAT_0054cb90,(char *)(DAT_0054ccb0 + f.ii * 70)) == 0) {
            continue;
        }
        if (*(char *)(DAT_0054ccb0 + f.ii * 70) != 0) {
            LoadStringA(DAT_006f7348,0x3e95,(char *)DAT_006dace0,0xff);
            f.text = (int)DAT_006dace0;
            sprintf(f.buf,(int)&DAT_0071cba0,DAT_0054ccb0 + f.ii * 70,f.text,DAT_0054ccb0 + f.ii * 70 + 0x18);
            f.result = SendDlgItemMessageA(param_1,0x3f4,0x180,0,(int)f.buf);
        }
    }
}
