// MATCH: exact
// Oracle function at virtual address 0x00440850.

#include "staff.h"
#include "team.h"

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069df01;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e8eec;
extern unsigned char *PTR_s_Fair_0071cd30;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00440850(int param_1, int param_2)
{
    struct {
        int height;
        int iVar1;
        unsigned char *local_c;
        unsigned char *local_8;
    } s;

    s.height = 0x14;
    switch(DAT_0069c998) {
    case 1:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)teams[(char)designers[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)designers[param_1].ability];
        break;
    case 2:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)teams[(char)engineers[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)engineers[param_1].ability];
        break;
    case 3:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)teams[(char)mechanics[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)mechanics[param_1].ability];
        break;
    case 4:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)teams[(char)commercial_managers[param_1].team].name * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)commercial_managers[param_1].ability];
        break;
    case 5:
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_0069df01)[param_1 * 0x20]];
        break;
    }
    DAT_006dd4f8 = 0xb;
    s.iVar1 = s.height * param_1 + 0x4f;
    if (DAT_0069c998 != 5) {
        FUN_004039a0(s.local_8, DAT_006e8eec + 200, s.iVar1, 0);
        FUN_004039a0(s.local_c, 0x15d, s.iVar1, 0);
    }
    else {
        FUN_004039a0(s.local_c, 0x1c1, s.iVar1, 0);
    }
    FUN_00405530(DAT_006e57a4, s.iVar1 + 0x10, DAT_006e57ac, s.iVar1 + 0x10, 0xe);
    if (param_2 != 0) {
        FUN_0044d6a0(0x15d, s.iVar1, 200, s.height);
    }
}
