// MATCH: exact
// Oracle function at virtual address 0x00506540. Workflow: docs/MATCHING.md

extern unsigned char DAT_00589f00[];
extern int DAT_0057b2da;
extern int DAT_0057b2e6[];
extern int DAT_0057b2ea[];
extern int DAT_0071b964;
extern int DAT_0071b968;
extern unsigned char DAT_0071b970;
extern int DAT_0071ba68;
int sprintf();
int strlen();
int strcat();
void FUN_00506c40();
void FUN_004f50e0();
__declspec(dllimport) int __stdcall SendMessageA(int window,int message,int wparam,int lparam);
__declspec(dllimport) int __stdcall MessageBeep(int type);

void FUN_00506540(void)
{
    int ii;
    struct rest {
        int len;
        char temp[200];
        char buf[200];
    } f;

    sprintf(f.buf,(int)&DAT_0071ba68,DAT_00589f00 + DAT_0057b2e6[0] * 34 + 4);
    f.len = strlen(f.buf);
    *(short *)f.temp = 0xc7;
    f.len += SendMessageA(DAT_0057b2da,0xc4,0,(int)f.temp);
    strcat(f.buf,f.temp);
    f.buf[f.len] = 0;
    for (ii = 0; !(ii >= DAT_0057b2ea[0]); ii++) {
        if (ii == DAT_0057b2e6[0] || ((1 << ii) & DAT_0071b970) != 0) {
            FUN_00506c40(0,1,ii,0,(int)f.buf);
        }
    }
    if (DAT_0071b968 != 0) {
        MessageBeep(0);
    }
    if (DAT_0071b964 != 0) {
        FUN_004f50e0(0);
    }
}
