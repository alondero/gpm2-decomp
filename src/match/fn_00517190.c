// MATCH: exact
// Oracle function at virtual address 0x00517190.

extern unsigned char DAT_0054df40;
extern unsigned int DAT_0058abe0;
extern unsigned int DAT_0061b250;
extern unsigned int DAT_0061b258;
extern unsigned int DAT_00647488;
extern unsigned char DAT_006510d0;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dea0;
extern unsigned short DAT_0066e508;
extern unsigned int DAT_00695f00;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00715088;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_0071bfc8;
extern char s_tv_set_pcx_0071bfcc[];
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_0040faa0(unsigned int param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00487760(void);
int FUN_004b38b0(void);
int FUN_004f5540(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_00513da0(void);
unsigned int FUN_00517340(void);
int FUN_00517fd0(void);
int FUN_00518200(void);
int FUN_00518580(void);
unsigned int FUN_00520e50(void);
int FUN_00520e70(void);

void FUN_00517190(void)
{
    struct {
        int dispatch;
        int dead_low;
        int dead_high;
    } f;

    f.dead_low = -1;
    f.dead_high = -1;
    if (((DAT_0066e508 & 8) != 0) || (FUN_00520e50() == 0) || (DAT_0066d40a == 0)) goto function_done;
    if (((int)DAT_00695f00 == (int)FUN_00513da0) || ((int)DAT_0058abe0 == (int)FUN_00513da0)) goto function_done;
    FUN_00518580();
    FUN_00520e70();
    FUN_00487760();
    DAT_0054df40 = 0;
    FUN_004f5540();
    DAT_006510d0 = DAT_0066dea0;
    DAT_00647488 = 0;
    FUN_00405b30(&DAT_0071bfc8, 0, 0, 1, (void *)FUN_00517fd0, (void *)FUN_00518200);
    DAT_0071508c = DAT_0071508c | 0x20;
    FUN_00406630(0, 0, 0, 0x280, 0x1cc);
    *(unsigned int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = 0x400d;
    FUN_00406630(0, 0, 0, 0x280, 0x1cc);
    *(unsigned int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = 0x4020;
    FUN_004f7d80(0, DAT_006e932c);
    FUN_00406770(0);
    f.dispatch = DAT_006510d0;
    goto dispatch_test;
dispatch_dead0:
    goto function_done;
dispatch_body:
    FUN_004b38b0();
    DAT_0061b250 = 0;
    DAT_0061b258 = 0;
    FUN_0040faa0(1);
    FUN_00411d80(s_tv_set_pcx_0071bfcc, 0x20);
    if (FUN_00517340() == 0) {
        FUN_00518200();
    }
    goto function_done;
dispatch_dead1:
    goto function_done;
dispatch_test:
    if (f.dispatch != 0x14) goto dispatch_body;
function_done:
    ;
}
