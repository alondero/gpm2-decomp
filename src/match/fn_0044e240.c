// MATCH: exact
// Oracle function at virtual address 0x0044e240.

extern int DAT_00690a08;
extern char DAT_00692f70[];
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f7c[];
extern char DAT_00692f80[];
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f98[];
extern char DAT_00692f9c[];
extern char DAT_00692fa8[];
extern char DAT_00692fac[];
extern int DAT_00695ef0;
extern int DAT_00695f10;
extern int DAT_00695f18;
extern int control_count;
extern int FUN_00450380();

void FUN_0044e240(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    _f.local_10 = 0x1a;
    _f.local_c = 0;
    _f.local_8 = param_2;
    *(int *)(DAT_00692f98 + (control_count << 6)) = param_5 - 2;
    *(int *)(DAT_00692f9c + (control_count << 6)) = param_1;
    *(int *)(DAT_00692fac + (control_count << 6)) = 0;
    _f.local_14 = param_5 - 2 << 5;
    param_5 <<= 5;
    if (param_9 == 0x81) {
        _f.local_4 = 1;
        param_9 = 0;
    }
    if ((param_9 & 0x80) != 0) {
        param_3 = 0x10;
    }
    else {
        if ((*(int *)((char *)&param_9 + 1) & 1) != 0) {
            param_3 = DAT_00690a08 - 0x50 - _f.local_14;
        }
        else {
            if ((*(int *)((char *)&param_9 + 1) & 2) != 0) {
                param_3 = (unsigned int)(DAT_00690a08 - 0x40 - _f.local_14) >> 1;
            }
            else {
                if ((*(int *)((char *)&param_9 + 1) & 0x10) != 0) {
                    param_3 = (DAT_00690a08 - 0x50 - _f.local_14) - 0x4a;
                }
                else {
                    if ((*(int *)((char *)&param_9 + 1) & 0x20) != 0) {
                        param_3 = (DAT_00690a08 - 0x50 - _f.local_14) - 0x94;
                    }
                    else {
                        if ((*(int *)((char *)&param_9 + 1) & 4) != 0) {
                            param_3 = (unsigned int)(DAT_00690a08 - param_5 * 2) / 3;
                        }
                        else {
                            if ((*(int *)((char *)&param_9 + 1) & 8) != 0) {
                                param_3 = (unsigned int)(DAT_00690a08 - param_5 * 2) / 3 * 2 + param_5;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(int *)((char *)&param_9 + 1) & 0x40) != 0) {
        param_4 = DAT_00695ef0 - 0x2d;
    }
    if ((param_9 & 4) != 0) {
        *(int *)(DAT_00692f70 + (control_count << 6)) = 4;
    }
    else {
        if (param_9 == 0x11) {
            *(int *)(DAT_00692f70 + (control_count << 6)) = 0x11;
            param_5 = 0x1e;
            _f.local_10 = 0x1c;
            param_9 = 0;
        }
        else {
            if ((param_9 & 2) != 0) {
                *(int *)(DAT_00692f70 + (control_count << 6)) = 2;
                param_5 = 0x20;
                _f.local_14 = -0x20;
            }
            else {
                if ((param_9 & 8) != 0) {
                    *(int *)(DAT_00692f70 + (control_count << 6)) = 8;
                    param_5 = 0x14;
                    _f.local_10 = 0x14;
                }
                else {
                    if ((param_9 & 0x10) != 0) {
                        *(int *)(DAT_00692f70 + (control_count << 6)) = 0x10;
                        param_5 = 0x14;
                        _f.local_10 = 0x14;
                    }
                    else {
                        if ((param_9 & 0x20) != 0) {
                            *(int *)(DAT_00692f70 + (control_count << 6)) = 0x20;
                            param_5 = 0x14;
                            _f.local_10 = 0x14;
                        }
                        else {
                            if ((param_9 & -0x8000) != 0) {
                                *(int *)(DAT_00692f70 + (control_count << 6)) = -0x8000;
                                param_5 = (*(int *)(DAT_00692f98 + (control_count << 6)) + 2) * 0x14;
                                _f.local_10 = 0x14;
                            }
                            else {
                                *(int *)(DAT_00692f70 + (control_count << 6)) = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    *(int *)(DAT_00692f74 + (control_count << 6)) = param_3 + DAT_00695f10;
    *(int *)(DAT_00692f78 + (control_count << 6)) = param_4 + DAT_00695f18;
    *(int *)(DAT_00692f7c + (control_count << 6)) = *(int *)(DAT_00692f74 + (control_count << 6)) + param_5;
    *(int *)(DAT_00692f80 + (control_count << 6)) = *(int *)(DAT_00692f78 + (control_count << 6)) + _f.local_10;
    if ((param_9 & 2) != 0) {
        *(int *)(DAT_00692fa8 + (control_count << 6)) = *(int *)(DAT_00692f74 + (control_count << 6)) + _f.local_14 + 0x40;
    }
    else {
        *(int *)(DAT_00692fa8 + (control_count << 6)) = *(int *)(DAT_00692f7c + (control_count << 6));
    }
    switch (*(int *)(DAT_00692f70 + (control_count << 6))) {
    case 1:
        *(int *)(DAT_00692f90 + (control_count << 6)) = 0xc;
        *(int *)(DAT_00692f94 + (control_count << 6)) = 9;
        break;
    case 2:
        *(int *)(DAT_00692f90 + (control_count << 6)) = 0x12;
        *(int *)(DAT_00692f94 + (control_count << 6)) = 0xf;
        break;
    case 8:
        *(int *)(DAT_00692f90 + (control_count << 6)) = 3;
        *(int *)(DAT_00692f94 + (control_count << 6)) = 2;
        break;
    case 0x10:
        *(int *)(DAT_00692f90 + (control_count << 6)) = 5;
        *(int *)(DAT_00692f94 + (control_count << 6)) = 4;
        break;
    case 0x20:
        *(int *)(DAT_00692f90 + (control_count << 6)) = 1;
        *(int *)(DAT_00692f94 + (control_count << 6)) = 0;
        break;
    }
    FUN_00450380(control_count, param_2, param_6, param_7, param_8, param_9, 0);
    if (_f.local_4 != 0) {
        *(int *)(DAT_00692f9c + (control_count << 6)) = 0x81;
    }
    control_count++;
}
