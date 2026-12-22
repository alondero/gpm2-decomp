// MATCH: exact
// Oracle function at virtual address 0x00452b70.

extern unsigned int DAT_0068040c;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
int FUN_0044ead0(unsigned int param_1);
int FUN_00452f10(unsigned int param_1, int param_2);

void FUN_00452b70(void)
{
    struct {
        int loop;
        int old;
    } f;

    switch(DAT_00715090) {
    case 1:
        DAT_006e8b04 = DAT_0068040c;
        FUN_00406e20(0);
        break;
    case 0:
        FUN_00406e20(0);
        DAT_0069c998 = DAT_006e8b04;
        DAT_0069c998 = -1;
        for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
            if (((unsigned int)(unsigned char)(&DAT_0069eb35)[f.loop * 0xe78] == DAT_006e8b04) &&
                ((unsigned int)(unsigned char)(&DAT_0069eb3b)[f.loop * 0xe78] != 2)) {
                DAT_0069c998 = f.loop;
                break;
            }
        }
        FUN_0044ead0(0);
        break;
    default:
        f.old = DAT_006e8b04;
        DAT_006e8b04 = DAT_00715090 - 2;
        FUN_00452f10(f.old, 1);
        FUN_00452f10(DAT_006e8b04, 1);
        break;
    }
}
