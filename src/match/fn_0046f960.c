// MATCH: exact
// Oracle function at virtual address 0x0046f960.

extern int DAT_0068039c;
extern int DAT_006803a0;
extern int DAT_006803a8;
extern int DAT_006803bc;
extern int DAT_006803c4;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern char DAT_006803d0[];
extern char DAT_006803d1[];
extern char DAT_00715078[];
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_00717ca4;
extern char DAT_00717cbc[];
extern int FUN_00404210(char);
extern int FUN_00407d40();
extern int FUN_00470270();
extern int FUN_00470430();
extern int FUN_004b2dc0();
__declspec(dllimport) int __stdcall GetKeyState(int);
extern int memset();
extern int strcat();
extern int strcpy();
extern int strlen();
extern int strncpy();
extern int tolower();

void FUN_0046f960(void)
{
    int local_e8_g;
    int local_e4_h;
    int local_e0_h;
    char local_dc_f[52];
    char local_a8_h[52];
    char local_74_a;
    char local_70_a[48];
    char local_40_b[52];
    int local_c_g;
    int local_8;
    char local_4_l;

    local_c_g = 0;
    local_4_l = *(char *)DAT_00715078;
    local_8 = 0;
    if (((short)GetKeyState(0x14) & 1) != 0) {
        local_c_g = 1;
    }
    if (((short)GetKeyState(0x10) & 0x8000) != 0) {
        if (local_c_g == 1) {
            local_c_g = 0;
        }
        else {
            local_c_g = 1;
        }
    }
    switch (*(int *)DAT_00715078) {
    case 0x2d:
        DAT_006803c8 = 1 - DAT_006803c8;
        break;
    case 0x25:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            DAT_0068039c = 0;
        }
        else {
            if ((unsigned int)DAT_0068039c > 0) {
                DAT_0068039c--;
            }
        }
        DAT_006803c9 = 0;
        break;
    case 0x27:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            DAT_0068039c = strlen((int)DAT_006803d0);
        }
        else {
            if ((unsigned int)strlen((int)DAT_006803d0) > DAT_0068039c) {
                DAT_0068039c++;
            }
        }
        DAT_006803c9 = 0;
        break;
    case 9:
        local_8 = 1;
        DAT_00717ca4++;
        DAT_00715090 = -1;
        DAT_00717610 = -1;
        break;
    case 0xd:
        local_8 = 1;
        DAT_00717ca4 = 0;
        break;
    case 0x1b:
        local_8 = 2;
        DAT_00717ca4 = 0;
        break;
    case 0x24:
        DAT_0068039c = 0;
        DAT_006803c9 = 0;
        break;
    case 0x23:
        DAT_0068039c = strlen((int)DAT_006803d0);
        DAT_006803c9 = 0;
        break;
    case 8:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            strcpy((int)local_40_b, (int)(DAT_006803d0 + DAT_0068039c));
            strcpy((int)DAT_006803d0, (int)local_40_b);
            DAT_0068039c = 0;
        }
        else {
            if (DAT_0068039c != 0) {
                memset((int)&local_74_a, 0, 0x32);
                if ((unsigned int)DAT_0068039c > 1) {
                    strncpy((int)&local_74_a, (int)DAT_006803d0, DAT_0068039c - 1);
                }
                else {
                    local_74_a = 0;
                }
                *(char *)((char *)((local_a8_h + 0x33)) + DAT_0068039c) = 0;
                strcat((int)&local_74_a, (int)(DAT_006803d0 + DAT_0068039c));
                strcpy((int)DAT_006803d0, (int)&local_74_a);
                DAT_0068039c--;
            }
        }
        DAT_006803c9 = 0;
        break;
    case 0x2e:
        memset((int)local_a8_h, 0, 0x32);
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            *(char *)(DAT_006803d0 + DAT_0068039c) = 0;
            break;
        }
        else {
            if (DAT_0068039c != 0) {
                strncpy((int)local_a8_h, (int)DAT_006803d0, DAT_0068039c);
                *(char *)(local_a8_h + DAT_0068039c) = 0;
            }
            else {
                *(char *)local_a8_h = 0;
                *(char *)((local_a8_h + 1)) = 0;
            }
        }
        if ((unsigned int)strlen((int)DAT_006803d0) > DAT_0068039c) {
            strcat((int)local_a8_h, (int)(DAT_006803d0 + DAT_0068039c + 1));
        }
        strcpy((int)DAT_006803d0, (int)local_a8_h);
        DAT_006803c9 = 0;
        break;
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
        *(int *)DAT_00715078 -= 0x30;
        break;
    }
    local_4_l = 0;
    if ((unsigned int)*(int *)DAT_00715078 >= 0x41 && (unsigned int)*(int *)DAT_00715078 <= 0x5a && (DAT_006803c4 & 8) != 0) {
        if (local_c_g == 0) {
            local_4_l = tolower(*(int *)DAT_00715078);
        }
        else {
            local_4_l = *(char *)DAT_00715078;
        }
    }
    else {
        if (((unsigned int)*(int *)DAT_00715078 >= 0x30 && (unsigned int)*(int *)DAT_00715078 <= 0x39) || *(int *)DAT_00715078 == 0xbc) {
            if (*(int *)DAT_00715078 == 0xbc) {
                local_4_l = 0x2c;
            }
            else {
                local_4_l = *(char *)DAT_00715078;
            }
        }
        else {
            if (*(int *)DAT_00715078 == 0x20 && (DAT_006803c4 & 8) != 0) {
                local_4_l = 0x20;
            }
        }
    }
    if (DAT_006803c9 == 0 && (unsigned int)strlen((int)DAT_006803d0) >= DAT_006803bc) {
        local_4_l = 0;
    }
    if (local_4_l != 0) {
        if (DAT_006803c9 == 1) {
            *(char *)DAT_006803d0 = 0;
            DAT_0068039c = 0;
        }
        DAT_006803c9 = 0;
        if (DAT_006803c8 == 0) {
            if (FUN_00404210(local_4_l) + FUN_00407d40((int)DAT_006803d0, 0) + 0xa < DAT_006803a8 - DAT_006803a0) {
                if (DAT_0068039c != 0) {
                    strncpy((int)local_dc_f, (int)DAT_006803d0, DAT_0068039c);
                }
                *(char *)(local_dc_f + DAT_0068039c) = local_4_l;
                *(char *)((char *)((local_dc_f + 1)) + DAT_0068039c) = 0;
                strcat((int)local_dc_f, (int)(DAT_006803d0 + DAT_0068039c));
                strcpy((int)DAT_006803d0, (int)local_dc_f);
                DAT_0068039c++;
            }
            else {
                FUN_004b2dc0("SystemExclamation");
            }
        }
        else {
            local_e8_g = FUN_00407d40((int)DAT_006803d0, 0);
            local_e4_h = FUN_00404210(*(char *)(DAT_006803d0 + DAT_0068039c));
            local_e0_h = FUN_00404210(local_4_l);
            if (*(char *)(DAT_006803d0 + DAT_0068039c) == 0) {
                local_e4_h = 0;
            }
            if (((&DAT_006803a8)[0] + 0) - ((&DAT_006803a0)[0] + 0) > local_e0_h + local_e8_g + 0xa - local_e4_h) {
                if ((unsigned int)(strlen((int)DAT_006803d0) - 1) > DAT_0068039c && strlen((int)DAT_006803d0) != 0) {
                    if (*(char *)(DAT_006803d0 + DAT_0068039c) == 0) {
                        *(char *)(DAT_006803d1 + DAT_0068039c) = 0;
                    }
                    *(char *)(DAT_006803d0 + DAT_0068039c) = local_4_l;
                    DAT_0068039c++;
                }
                else {
                    if (*(char *)(DAT_006803d0 + DAT_0068039c) == 0) {
                        *(char *)(DAT_006803d1 + DAT_0068039c) = 0;
                    }
                    *(char *)(DAT_006803d0 + DAT_0068039c) = local_4_l;
                    DAT_0068039c++;
                }
            }
            else {
                FUN_004b2dc0((int)DAT_00717cbc);
            }
        }
    }
    if (local_8 != 0) {
        FUN_00470270(local_8);
    }
    else {
        FUN_00470430((int)DAT_006803d0, DAT_006803c4 | 7);
    }
}
