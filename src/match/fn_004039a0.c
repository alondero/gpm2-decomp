// MATCH: exact
// Oracle function at virtual address 0x004039a0.

extern char DAT_006dd4f8;
extern int DAT_006dfb08;
extern int DAT_006e5714;
extern int DAT_006e5718;
extern int FUN_00403d60(char, int);
extern int FUN_00405530();
extern int FUN_00408b40(char, int);

int FUN_004039a0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = param_2;
    while (*(unsigned char *)(param_1) != 0) {
        _f.local_4 = param_2;
        _f.local_8 = 0;
        if (*(unsigned char *)(param_1) == 0x7e) {
            param_3 += 0xf;
            param_1++;
            param_2 = _f.local_c;
            if (*(unsigned char *)(param_1) == 0) {
                break;
            }
        }
        else {
            if (*(unsigned char *)(param_1) == 0x5c && *(unsigned char *)(param_1 + 1) == 0x26) {
                _f.local_8 = 1;
                param_1 += 2;
            }
        }
        DAT_006e5714 = param_2;
        DAT_006e5718 = param_3;
        DAT_006dfb08 = *(unsigned char *)(param_1) - 0x20;
        switch (param_4) {
        case 9:
        case 0xa:
            FUN_00408b40(DAT_006dd4f8, param_4);
            break;
        case 1:
            FUN_00408b40(DAT_006dd4f8, 0);
            DAT_006e5714++;
            FUN_00408b40(DAT_006dd4f8, 0);
            break;
        case 3:
            DAT_006e5714++;
            DAT_006e5718++;
            FUN_00408b40(0xa, 0);
            DAT_006e5714++;
            DAT_006e5718++;
            FUN_00408b40(DAT_006dd4f8, 0);
            break;
        case 0xb:
            DAT_006e5714--;
            DAT_006e5718--;
            FUN_00408b40(0xa, 0);
            DAT_006e5714 += 2;
            FUN_00408b40(0xa, 0);
            DAT_006e5718 += 2;
            FUN_00408b40(0xa, 0);
            DAT_006e5714--;
            FUN_00408b40(0xa, 0);
            FUN_00408b40(0xa, 0);
            DAT_006e5718--;
            FUN_00408b40(0xa, 0);
            DAT_006e5718--;
            FUN_00408b40(0xa, 0);
            DAT_006e5718 += 2;
            DAT_006e5718--;
            FUN_00408b40(DAT_006dd4f8, 0);
            break;
        case 6:
            FUN_00408b40(DAT_006dd4f8, 5);
            break;
        case 4:
            FUN_00408b40(DAT_006dd4f8, 5);
            DAT_006e5714++;
            FUN_00408b40(DAT_006dd4f8, 5);
            break;
        case 5:
            DAT_006e5714--;
            DAT_006e5718--;
            FUN_00408b40(0xa, 5);
            DAT_006e5714++;
            DAT_006e5718++;
            FUN_00408b40(DAT_006dd4f8, 5);
            break;
        case 7:
            FUN_00408b40(DAT_006dd4f8, 2);
            break;
        case 2:
            FUN_00408b40(DAT_006dd4f8, 1);
            break;
        case 8:
            FUN_00408b40(DAT_006dd4f8, 7);
            break;
        default:
            FUN_00408b40(DAT_006dd4f8, 0);
            break;
        }
        param_2 += FUN_00403d60(*(char *)(param_1), param_4);
        if (_f.local_8 != 0) {
            FUN_00405530(_f.local_4, param_3 + 0xc, param_2, param_3 + 0xc, DAT_006dd4f8);
        }
        param_1++;
    }
    return param_2;
}
