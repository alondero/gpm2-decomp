// MATCH: exact
// Oracle function at virtual address 0x0040dda0.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006b4756;
extern int DAT_00715090;
extern int FUN_00406830();
extern int FUN_00406e20();
extern int FUN_00472f60();
extern int FUN_00523390();
extern int FUN_005270a0();
extern int FUN_00532960();

void FUN_0040dda0(void)
{
    switch (DAT_00715090) {
    case 0:
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0) {
            FUN_00532960(1, 0, 0x6c, DAT_006b4756, DAT_0066dc37);
        }
        FUN_00406e20(0);
        FUN_00523390();
        FUN_005270a0();
        return;
    default:
        if ((DAT_006b4756 >> DAT_00715090 - 1 & 1) != 0) {
            DAT_006b4756 = ((&DAT_006b4756)[0] + 0) & ~(1 << DAT_00715090 - 1);
        }
        else {
            DAT_006b4756 = (DAT_006b4756 + 0) | 1 << DAT_00715090 - 1;
        }
        FUN_00472f60(DAT_00715090, 2);
        FUN_00406830(DAT_00715090, 0);
        return;
    }
}
