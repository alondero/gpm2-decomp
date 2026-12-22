// MATCH: exact
// Oracle function at virtual address 0x0046f960.

extern int DAT_0068039c;
extern int text_field_left;
extern int text_field_right;
extern int DAT_006803bc;
extern int text_field_flags;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern char text_field_text[];
extern char DAT_006803d1[];
extern char pressed_key[];
extern int panel_control;
extern int active_control;
extern int DAT_00717ca4;
extern char DAT_00717cbc[];
extern int label_letter_width(char);
extern int text_width();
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
    int width;
    int this_width;
    int the_width;
    char the_text[52];
    char text[52];
    char this_text;
    char local_70_a[48];
    char text_9[52];
    int local_c_g;
    int local_8;
    char letter_2;

    local_c_g = 0;
    letter_2 = *(char *)pressed_key;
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
    switch (*(int *)pressed_key) {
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
            DAT_0068039c = strlen((int)text_field_text);
        }
        else {
            if ((unsigned int)strlen((int)text_field_text) > DAT_0068039c) {
                DAT_0068039c++;
            }
        }
        DAT_006803c9 = 0;
        break;
    case 9:
        local_8 = 1;
        DAT_00717ca4++;
        panel_control = -1;
        active_control = -1;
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
        DAT_0068039c = strlen((int)text_field_text);
        DAT_006803c9 = 0;
        break;
    case 8:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            strcpy((int)text_9, (int)(text_field_text + DAT_0068039c));
            strcpy((int)text_field_text, (int)text_9);
            DAT_0068039c = 0;
        }
        else {
            if (DAT_0068039c != 0) {
                memset((int)&this_text, 0, 0x32);
                if ((unsigned int)DAT_0068039c > 1) {
                    strncpy((int)&this_text, (int)text_field_text, DAT_0068039c - 1);
                }
                else {
                    this_text = 0;
                }
                *(char *)((char *)((text + 0x33)) + DAT_0068039c) = 0;
                strcat((int)&this_text, (int)(text_field_text + DAT_0068039c));
                strcpy((int)text_field_text, (int)&this_text);
                DAT_0068039c--;
            }
        }
        DAT_006803c9 = 0;
        break;
    case 0x2e:
        memset((int)text, 0, 0x32);
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            *(char *)(text_field_text + DAT_0068039c) = 0;
            break;
        }
        else {
            if (DAT_0068039c != 0) {
                strncpy((int)text, (int)text_field_text, DAT_0068039c);
                *(char *)(text + DAT_0068039c) = 0;
            }
            else {
                *(char *)text = 0;
                *(char *)((text + 1)) = 0;
            }
        }
        if ((unsigned int)strlen((int)text_field_text) > DAT_0068039c) {
            strcat((int)text, (int)(text_field_text + DAT_0068039c + 1));
        }
        strcpy((int)text_field_text, (int)text);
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
        *(int *)pressed_key -= 0x30;
        break;
    }
    letter_2 = 0;
    if ((unsigned int)*(int *)pressed_key >= 0x41 && (unsigned int)*(int *)pressed_key <= 0x5a && (text_field_flags & 8) != 0) {
        if (local_c_g == 0) {
            letter_2 = tolower(*(int *)pressed_key);
        }
        else {
            letter_2 = *(char *)pressed_key;
        }
    }
    else {
        if (((unsigned int)*(int *)pressed_key >= 0x30 && (unsigned int)*(int *)pressed_key <= 0x39) || *(int *)pressed_key == 0xbc) {
            if (*(int *)pressed_key == 0xbc) {
                letter_2 = 0x2c;
            }
            else {
                letter_2 = *(char *)pressed_key;
            }
        }
        else {
            if (*(int *)pressed_key == 0x20 && (text_field_flags & 8) != 0) {
                letter_2 = 0x20;
            }
        }
    }
    if (DAT_006803c9 == 0 && (unsigned int)strlen((int)text_field_text) >= DAT_006803bc) {
        letter_2 = 0;
    }
    if (letter_2 != 0) {
        if (DAT_006803c9 == 1) {
            *(char *)text_field_text = 0;
            DAT_0068039c = 0;
        }
        DAT_006803c9 = 0;
        if (DAT_006803c8 == 0) {
            if (label_letter_width(letter_2) + text_width((int)text_field_text, 0) + 0xa < text_field_right - text_field_left) {
                if (DAT_0068039c != 0) {
                    strncpy((int)the_text, (int)text_field_text, DAT_0068039c);
                }
                *(char *)(the_text + DAT_0068039c) = letter_2;
                *(char *)((char *)((the_text + 1)) + DAT_0068039c) = 0;
                strcat((int)the_text, (int)(text_field_text + DAT_0068039c));
                strcpy((int)text_field_text, (int)the_text);
                DAT_0068039c++;
            }
            else {
                FUN_004b2dc0("SystemExclamation");
            }
        }
        else {
            width = text_width((int)text_field_text, 0);
            this_width = label_letter_width(*(char *)(text_field_text + DAT_0068039c));
            the_width = label_letter_width(letter_2);
            if (*(char *)(text_field_text + DAT_0068039c) == 0) {
                this_width = 0;
            }
            if (((&text_field_right)[0] + 0) - ((&text_field_left)[0] + 0) > the_width + width + 0xa - this_width) {
                if ((unsigned int)(strlen((int)text_field_text) - 1) > DAT_0068039c && strlen((int)text_field_text) != 0) {
                    if (*(char *)(text_field_text + DAT_0068039c) == 0) {
                        *(char *)(DAT_006803d1 + DAT_0068039c) = 0;
                    }
                    *(char *)(text_field_text + DAT_0068039c) = letter_2;
                    DAT_0068039c++;
                }
                else {
                    if (*(char *)(text_field_text + DAT_0068039c) == 0) {
                        *(char *)(DAT_006803d1 + DAT_0068039c) = 0;
                    }
                    *(char *)(text_field_text + DAT_0068039c) = letter_2;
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
        FUN_00470430((int)text_field_text, text_field_flags | 7);
    }
}
