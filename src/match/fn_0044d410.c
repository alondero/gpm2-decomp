// MATCH: exact
// Oracle function at virtual address 0x0044d410.

extern unsigned char DAT_0054ccb0;
extern int DAT_0057b2ea;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f1c;
extern unsigned char DAT_00589f20;
extern unsigned char DAT_00589f21;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006a8a63;
extern unsigned char DAT_006a98db;
extern unsigned char DAT_006aa753;
extern int DAT_0071eaa4;
extern char s_sending_DP_MSG_NET_MACHINE_00717540[];
int FUN_0043c3a0(void);
int FUN_00444910(void);
int FUN_0044c070(void);
int FUN_00509b10(void);
char FUN_005397a0(int param_1, unsigned int param_2, unsigned int param_3);
int memcpy();
int strcpy();

void FUN_0044d410(unsigned char param_1)
{
    struct frame {
        unsigned int network[50];
        unsigned int index;
        int machine;
        unsigned char ac;
        unsigned char ab;
        unsigned char aa;
        unsigned char a9[136];
        unsigned int length;
        int counter;
        unsigned char pad[16];
        unsigned int result;
    } f;

    for (f.counter = 0; f.counter < 0xe; f.counter = f.counter + 1) {
        (&DAT_0069eb3b)[f.counter * 0xe78] = 0;
    }
    for (f.machine = 0; (DAT_0057b2ea + 0) > f.machine; f.machine = f.machine + 1) {
        f.index = (unsigned int)(unsigned char)(&DAT_00589f21)[f.machine * 0x22];
        (&DAT_0069f98a)[f.index * 0xe78] = (&DAT_00589f20)[f.machine * 0x22];
        (&DAT_0069eb3b)[f.index * 0xe78] = 1;
        f.length = 200;
        f.result = (*(int (__stdcall **)(int, int, unsigned int *, unsigned int *))(*(int *)DAT_0071eaa4 + 0x54))
            (DAT_0071eaa4, *(unsigned int *)((int)&DAT_00589f1c + f.machine * 0x22),
            f.network, &f.length);
        strcpy(&DAT_0054ccb0 + f.machine * 0x46, (char *)f.network[2]);
        FUN_00444910();
    }
    for (f.machine = 0; (DAT_0057b2ea + 0) > f.machine; f.machine = f.machine + 1) {
        strcpy(&DAT_00589f00 + f.machine * 0x22 + 4,
            &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.machine * 0xe78] * 0x14);
    }
    DAT_006aa753 = 2;
    DAT_006a98db = 2;
    DAT_006a8a63 = 2;
    FUN_0043c3a0();
    FUN_00509b10(s_sending_DP_MSG_NET_MACHINE_00717540);
    f.ac = 8;
    f.ab = (unsigned char)DAT_0057b2ea;
    f.aa = param_1;
    memcpy(f.a9, &DAT_00589f00, 0x88);
    FUN_005397a0(0xfb, &f.ac, 0x8b);
    FUN_0044c070();
}
