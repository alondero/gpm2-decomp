// MATCH: exact
#include <string.h>

extern char DAT_00718768;
extern char DAT_0071876c;
extern long DAT_00651474;
extern short DAT_0066d24e;
extern char DAT_00651b50;
extern short DAT_0066d3b4;
extern short DAT_00651596;
extern short DAT_0067db28;
extern unsigned char session_type;
extern short DAT_00651b0c;
extern short DAT_006510d2;
extern short DAT_0066120a;
extern short DAT_0064745a;

void FUN_005235a0(void);
int FUN_004ab760(void);
short FUN_004ab7d0(int count, int value);

void FUN_00486160(void)
{
    FUN_005235a0();
    DAT_00718768 = 1;
    DAT_0071876c = 0;
    DAT_00651474 = 0;
    DAT_0066d24e = 0;
    memset(&DAT_00651b50, 0, 0x27);
    DAT_00651596 = DAT_0066d3b4 / FUN_004ab760();
    DAT_0067db28 = DAT_00651596;
    if (session_type == 1) {
        DAT_00651596 = DAT_00651596 * 4;
    }
    DAT_00651b0c = 0x10;
    DAT_006510d2 = FUN_004ab7d0(0, 0xd);
    DAT_0066120a = DAT_006510d2;
    DAT_0064745a = 0;
}
