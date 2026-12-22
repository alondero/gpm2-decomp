// MATCH: exact
// Oracle function at virtual address 0x00473090.

extern char DAT_00692f90;
extern char DAT_00692f94;
extern char DAT_006e5740;
extern char DAT_006e5744;
extern char DAT_006e8ef0;

void FUN_00473090(int param_1, int param_2, unsigned int param_3, int param_4)
{
    struct frame {
        int index;
        int width;
    } f;

    f.index = param_1;
    f.width = 0x59;
    switch (param_4) {
    case 0:
        f.width = 0x59;
        break;
    case 1:
        f.width = 0xb;
        break;
    case 2:
        f.width = 1;
        break;
    }
    if (DAT_006e8ef0 == 10) {
        for (; f.index <= param_2; f.index++) {
            *(unsigned int *)(&DAT_006e5744 + f.index * 0x40) = ((param_3 < 1) ? 0 : 2) + f.width;
            *(int *)(&DAT_006e5740 + f.index * 0x40) = *(int *)(&DAT_006e5744 + f.index * 0x40) - 1;
        }
    }
    else {
        for (; f.index <= param_2; f.index++) {
            *(unsigned int *)(&DAT_00692f94 + f.index * 0x40) = ((param_3 < 1) ? 0 : 2) + f.width;
            *(int *)(&DAT_00692f90 + f.index * 0x40) = *(int *)(&DAT_00692f94 + f.index * 0x40) - 1;
        }
    }
}
