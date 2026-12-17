// MATCH: exact
// Oracle function at virtual address 0x00533c90. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern unsigned char DAT_0071c7f0;
int strcpy();
int strcat();
__declspec(dllimport) int __stdcall LoadStringA(int,int,char *,int);
__declspec(dllimport) int __stdcall SetWindowTextA(int,char *);

void FUN_00533c90(int mode)
{
    struct {
        int text;
        char buffer[200];
    } s;

    strcpy(s.buffer,"Grand Prix Manager 2");
    switch (mode) {
    case 1:
        strcat(s.buffer,(char *)&DAT_0071c7f0);
        LoadStringA(DAT_006f7348,0x3b24,DAT_006dace0,0xff);
        s.text = (int)DAT_006dace0;
        strcat(s.buffer,s.text);
        break;
    }
    SetWindowTextA(DAT_006e932c,s.buffer);
}
