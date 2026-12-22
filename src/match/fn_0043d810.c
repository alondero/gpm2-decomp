// MATCH: exact
// Oracle function at virtual address 0x0043d810.

extern int DAT_006e8eec;
extern int DAT_0069c994;
extern int DAT_006be744;
extern unsigned char DAT_0069eb32[];
extern int DAT_00697430;
extern int DAT_006f7348;
extern char DAT_006dace0[];
extern int DAT_0071508c;
extern int DAT_00715088;
extern int DAT_006e5738[];
void FUN_00411d80(char *, int);
void FUN_00405b30(int, int, int, int, int, int);
void FUN_0043da90(void);
void FUN_0043dcb0(void);
void FUN_00449fb0(int);
void FUN_004066f0(int, int, int, int, int);
void FUN_00406770(int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_0043d810(void)
{
    struct frame {
        int string;
        int x;
        int y;
    } f;

    f.x = DAT_006e8eec + 0x19;
    f.y = DAT_006be744 + 0x37;
    FUN_00411d80("custom.pcx", 0x14);
    DAT_00697430 = DAT_0069eb32[DAT_0069c994 * 0xe78];
    LoadStringA(DAT_006f7348, 0x118a, DAT_006dace0, 0xff);
    f.string = (int)DAT_006dace0;
    FUN_00405b30(f.string, 0x160, 0x140, 8, (int)FUN_0043da90, (int)FUN_0043dcb0);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    DAT_0071508c |= 0x20;
    FUN_00449fb0(2);
    f.x = DAT_006e8eec + 0x19;
    f.y = DAT_006be744 + 0x37;

    FUN_004066f0(1, f.x, f.y, f.x + 0x130, f.y + 0x26);
    FUN_004066f0(1, f.x, f.y + 0x26, f.x + 0x130, f.y + 0x4c);
    FUN_004066f0(1, f.x, f.y + 0x4c, f.x + 0x130, f.y + 0x72);
    FUN_004066f0(1, f.x, f.y + 0x72, f.x + 0x130, f.y + 0x98);
    FUN_004066f0(1, f.x, f.y + 0x98, f.x + 0x130, f.y + 0xbe);

    FUN_004066f0(1, f.x, f.y, f.x + 0x130, f.y + 0x26);
    DAT_006e5738[(DAT_00715088 - 1) * 16] = 0x4025;
    FUN_004066f0(1, f.x, f.y + 0x26, f.x + 0x130, f.y + 0x4c);
    DAT_006e5738[(DAT_00715088 - 1) * 16] = 0x4027;
    FUN_004066f0(1, f.x, f.y + 0x4c, f.x + 0x130, f.y + 0x72);
    DAT_006e5738[(DAT_00715088 - 1) * 16] = 0x4026;
    FUN_004066f0(1, f.x, f.y + 0x72, f.x + 0x130, f.y + 0x98);
    DAT_006e5738[(DAT_00715088 - 1) * 16] = 0x4028;
    FUN_00406770(0);
}
