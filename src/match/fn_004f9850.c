// MATCH: exact
// Oracle function at virtual address 0x004f9850.

extern int DAT_0058aa20;
extern int DAT_0058aa24;
extern int DAT_0058aa34;
extern int debug_window;
extern char DAT_0071b580[];
extern char DAT_0071b584[];
extern char DAT_0071b588[];
extern int FUN_004f9bd0();
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strncpy();
extern int tolower();

void FUN_004f9850(int param_1, int param_2, int text, int param_4, int text_2, int param_6)
{
    int text_4;
    char the_letter;
    int local_c;
    char local_6[200];
    int text_8;
    int local_7;
    char the_lparam[200];
    int local_1;
    int the_wparam;
    int local_dc;

    text_4 = (int)local_6;
    text_8 = (int)the_lparam;
    if ((param_1 & DAT_0058aa20) != 0 && debug_window != 0) {
        *(char *)(text_8) = 0;
        if ((DAT_0058aa24 & 1) != 0) {
            strcat(text_8, FUN_004f9bd0(param_1));
        }
        if ((DAT_0058aa24 & 4) != 0) {
            strcat(text_8, text);
        }
        if ((DAT_0058aa24 & 8) != 0) {
            sprintf(strchr(text_8, 0), "(%d)", param_4);
        }
        strcat(text_8, " : ");
        if ((DAT_0058aa24 & 2) != 0) {
            sprintf(strchr(text_8, 0), "(%s)     ", param_2);
        }
        if ((DAT_0058aa24 & 0x10) != 0) {
            strncpy(text_4, (int)the_lparam, 0xc7);
            strncpy(text_4, text_2, 0xc7);
            local_dc = (int)&param_6;
            while ((local_7 = strchr(text_4, 0x25)) != 0) {
                *(char *)(local_7) = 0;
                strcat(text_8, text_4);
                local_7++;
                text_4 = local_7;
                the_letter = tolower(*(char *)(text_4));
                text_4++;
                if (the_letter == 0x63) {
                    local_dc += 4;
                    sprintf(strchr(text_8, 0), (int)DAT_0071b580, *(char *)(local_dc - 4));
                }
                else {
                    if (the_letter == 0x64) {
                        local_dc += 4;
                        sprintf(strchr(text_8, 0), (int)DAT_0071b584, *(int *)(local_dc - 4));
                    }
                    else {
                        if (the_letter == 0x6c && *(char *)(text_4) == 0x64) {
                            local_dc += 4;
                            sprintf(strchr(text_8, 0), (int)DAT_0071b588, *(int *)(local_dc - 4));
                            text_4++;
                        }
                        else {
                            if (the_letter == 0x73) {
                                local_dc += 4;
                                local_c = *(int *)(local_dc - 4);
                                while (*(char *)(local_c) != 0) {
                                    local_1 = strchr(text_8, 0);
                                    *(char *)(local_1) = *(char *)(local_c);
                                    local_1++;
                                    *(char *)(local_1) = 0;
                                    local_c++;
                                }
                            }
                        }
                    }
                }
            }
            strcat(text_8, text_4);
        }
        SendMessageA(DAT_0058aa34, 0x181, -1, (int)the_lparam);
        the_wparam = SendMessageA(DAT_0058aa34, 0x18b, 0, 0);
        the_wparam--;
        SendMessageA(DAT_0058aa34, 0x186, the_wparam, 0);
        if (the_wparam > 0xc8) {
            SendMessageA(DAT_0058aa34, 0x182, 0, 0);
        }
    }
}
