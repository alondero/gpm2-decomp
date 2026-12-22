// MATCH: exact
// Oracle function at virtual address 0x00441b60.

#include "staff.h"

extern char DAT_00697430[];
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069d250[];
extern char DAT_0069df01[];
extern char DAT_006ac4f0[];
extern char DAT_006ad160[];
extern char DAT_006b3d40[];
extern int DAT_00715090;
extern int FUN_00406e20();
extern int FUN_00440210();
extern int FUN_00441aa0();

void FUN_00441b60(void)
{
    int local_4;

    switch (DAT_00715090) {
    case 0:
        switch (DAT_0069c998) {
        case 1:
            designers[DAT_0069c99c].ability = *(char *)DAT_00697430;
            break;
        case 2:
            engineers[DAT_0069c99c].ability = *(char *)DAT_00697430;
            break;
        case 3:
            mechanics[DAT_0069c99c].ability = *(char *)DAT_00697430;
            break;
        case 4:
            commercial_managers[DAT_0069c99c].ability = *(char *)DAT_00697430;
            break;
        case 5:
            *(char *)(DAT_0069df01 + (DAT_0069c99c << 5)) = *(char *)DAT_00697430;
            break;
        }
    case 1:
        FUN_00406e20(4);
        FUN_00440210(DAT_0069c998);
        return;
    default:
        local_4 = *(int *)DAT_00697430;
        *(int *)DAT_00697430 = DAT_00715090 - 2;
        if (*(int *)DAT_00697430 != local_4) {
            FUN_00441aa0(DAT_00715090 - 2, 1);
            FUN_00441aa0(local_4, 1);
        }
        return;
    }
}
