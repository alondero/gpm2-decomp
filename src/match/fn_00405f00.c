// MATCH: exact
// Oracle function at virtual address 0x00405f00.

extern int panel_y;
extern char panel_text[];
extern char DAT_006e5720[];
extern char DAT_006e5724[];
extern char DAT_006e5728[];
extern char DAT_006e572c[];
extern char DAT_006e5730[];
extern char DAT_006e5734[];
extern char DAT_006e5738[];
extern char DAT_006e573c[];
extern char DAT_006e5740[];
extern char DAT_006e5744[];
extern char DAT_006e5748[];
extern char DAT_006e574c[];
extern char DAT_006e5750[];
extern char DAT_006e5754[];
extern char DAT_006e5758[];
extern char DAT_006e575c[];
extern int panel_x;
extern int panel_height;
extern int panel_width;
extern int panel_control_count;
extern int FUN_00404210(char);
extern int strcpy();
extern int tolower();

void add_panel_control(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8, int param_9)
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

    _f.local_10 = 0x1a;
    _f.local_c = 0;
    _f.local_4 = param_2;
    *(int *)(DAT_006e5748 + (panel_control_count << 6)) = param_5 - 2;
    *(int *)(DAT_006e574c + (panel_control_count << 6)) = param_1;
    *(int *)(DAT_006e575c + (panel_control_count << 6)) = 0;
    _f.local_8 = param_5 - 2 << 5;
    param_5 <<= 5;
    *(int *)(DAT_006e5758 + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + param_5;
    if ((param_9 & 0x80) != 0) {
        param_3 = 0x10;
    }
    else {
        if ((*(int *)((char *)&param_9 + 1) & 1) != 0) {
            param_3 = panel_width - 0x50 - _f.local_8;
        }
        else {
            if ((*(int *)((char *)&param_9 + 1) & 2) != 0) {
                param_3 = (unsigned int)(panel_width - 0x40 - _f.local_8) >> 1;
            }
            else {
                if ((*(int *)((char *)&param_9 + 1) & 0x10) != 0) {
                    param_3 = (panel_width - 0x50 - _f.local_8) - 0x4a;
                }
                else {
                    if ((*(int *)((char *)&param_9 + 1) & 0x20) != 0) {
                        param_3 = (panel_width - 0x50 - _f.local_8) - 0x94;
                    }
                    else {
                        if ((*(int *)((char *)&param_9 + 1) & 4) != 0) {
                            param_3 = (unsigned int)(panel_width - param_5 * 2) / 3;
                        }
                        else {
                            if ((*(int *)((char *)&param_9 + 1) & 8) != 0) {
                                param_3 = (unsigned int)(panel_width - param_5 * 2) / 3 * 2 + param_5;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(int *)((char *)&param_9 + 1) & 0x40) != 0) {
        param_4 = panel_height - 0x2d;
    }
    if ((param_9 & 4) != 0) {
        *(int *)(DAT_006e5720 + (panel_control_count << 6)) = 4;
    }
    else {
        if ((param_9 & 2) != 0) {
            *(int *)(DAT_006e5720 + (panel_control_count << 6)) = 2;
            param_5 = 0x20;
        }
        else {
            if ((param_9 & 8) != 0) {
                *(int *)(DAT_006e5720 + (panel_control_count << 6)) = 8;
                param_5 = 0x14;
                _f.local_10 = 0x14;
            }
            else {
                if ((param_9 & 0x10) != 0) {
                    *(int *)(DAT_006e5720 + (panel_control_count << 6)) = 0x10;
                    param_5 = 0x14;
                    _f.local_10 = 0x14;
                }
                else {
                    if ((param_9 & 0x20) != 0) {
                        *(int *)(DAT_006e5720 + (panel_control_count << 6)) = 0x20;
                        param_5 = 0x14;
                        _f.local_10 = 0x14;
                    }
                    else {
                        if ((param_9 & -0x8000) != 0) {
                            *(int *)(DAT_006e5720 + (panel_control_count << 6)) = -0x8000;
                            param_5 = 0x14;
                            _f.local_10 = 0x14;
                        }
                        else {
                            *(int *)(DAT_006e5720 + (panel_control_count << 6)) = 1;
                        }
                    }
                }
            }
        }
    }
    *(int *)(DAT_006e5734 + (panel_control_count << 6)) = param_8;
    if (*(int *)(DAT_006e5734 + (panel_control_count << 6)) != 0 && *(int *)(DAT_006e5720 + (panel_control_count << 6)) != -0x8000) {
        param_5 = 0x3c;
        _f.local_10 = 0x2c;
    }
    if ((param_9 & 2) == 0) {
        *(int *)(DAT_006e5758 + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + param_5;
    }
    *(int *)(DAT_006e5724 + (panel_control_count << 6)) = param_3 + panel_x;
    *(int *)(DAT_006e5728 + (panel_control_count << 6)) = param_4 + panel_y;
    *(int *)(DAT_006e572c + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + param_5;
    *(int *)(DAT_006e5730 + (panel_control_count << 6)) = *(int *)(DAT_006e5728 + (panel_control_count << 6)) + _f.local_10;
    if (param_6 != 0 && param_7 != 0 && (*(int *)((char *)&param_6 + 1) & 0x40) == 0) {
        param_6 = tolower(*(char *)(param_7 * 1 + param_2 - 1));
    }
    *(int *)(DAT_006e5738 + (panel_control_count << 6)) = param_6;
    *(int *)(DAT_006e5750 + (panel_control_count << 6)) = 0;
    *(int *)(DAT_006e5754 + (panel_control_count << 6)) = 0;
    _f.local_c = 0;
    if (_f.local_4 != 0) {
        while (*(char *)(_f.local_4) != 0) {
            if (--param_7 == 0) {
                *(int *)(DAT_006e5750 + (panel_control_count << 6)) = FUN_00404210(*(char *)(_f.local_4)) - 1;
                *(int *)(DAT_006e5754 + (panel_control_count << 6)) = _f.local_c;
            }
            _f.local_14 = _f.local_4;
            _f.local_4++;
            _f.local_c += FUN_00404210(*(char *)(_f.local_14));
        }
    }
    *(int *)(DAT_006e573c + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + (param_5 - _f.local_c >> 1);
    switch (*(int *)(DAT_006e5720 + (panel_control_count << 6))) {
    case 1:
        *(int *)(DAT_006e5740 + (panel_control_count << 6)) = 0xc;
        *(int *)(DAT_006e5744 + (panel_control_count << 6)) = 9;
        break;
    case 2:
        *(int *)(DAT_006e5740 + (panel_control_count << 6)) = 0x12;
        *(int *)(DAT_006e5744 + (panel_control_count << 6)) = 0xf;
        break;
    case 8:
        *(int *)(DAT_006e5740 + (panel_control_count << 6)) = 3;
        *(int *)(DAT_006e5744 + (panel_control_count << 6)) = 2;
        break;
    case 0x10:
        *(int *)(DAT_006e5740 + (panel_control_count << 6)) = 5;
        *(int *)(DAT_006e5744 + (panel_control_count << 6)) = 4;
        break;
    case 0x20:
        *(int *)(DAT_006e5740 + (panel_control_count << 6)) = 1;
        *(int *)(DAT_006e5744 + (panel_control_count << 6)) = 0;
        break;
    }
    *(int *)(DAT_006e5734 + (panel_control_count << 6)) = param_8;
    if (*(int *)(DAT_006e5734 + (panel_control_count << 6)) != 0) {
        if (*(int *)(DAT_006e5720 + (panel_control_count << 6)) == -0x8000) {
            *(int *)(DAT_006e572c + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + 0x14;
            *(int *)(DAT_006e5730 + (panel_control_count << 6)) = *(int *)(DAT_006e5728 + (panel_control_count << 6)) + 0x14;
            *(int *)(DAT_006e5758 + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + 0x14;
        }
        else {
            *(int *)(DAT_006e572c + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + 0x3c;
            *(int *)(DAT_006e5730 + (panel_control_count << 6)) = *(int *)(DAT_006e5728 + (panel_control_count << 6)) + 0x2c;
            *(int *)(DAT_006e5758 + (panel_control_count << 6)) = *(int *)(DAT_006e5724 + (panel_control_count << 6)) + 0x3c;
        }
        *(int *)(DAT_006e5740 + (panel_control_count << 6)) = param_8 - 1;
        *(int *)(DAT_006e5744 + (panel_control_count << 6)) = param_8;
        *(int *)(DAT_006e5734 + (panel_control_count << 6)) = 1;
    }
    strcpy((int)(panel_text + panel_control_count * 0x32), param_2);
    panel_control_count++;
}
