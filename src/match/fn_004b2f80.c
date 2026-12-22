// MATCH: exact
// Oracle function at virtual address 0x004b2f80.

extern char DAT_005cafd4;
extern char DAT_005cafe0[];
extern int DAT_005cb0dc;
extern char DAT_005cb0e0[];
extern char DAT_005f3190[];
extern int DAT_0061b234;
extern int DAT_0061b248;
extern int DAT_0061b24c;
extern char FUN_004b3280();
extern int FUN_004b3f80();
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strchr();
extern int strcpy();

char FUN_004b2f80(int param_1, int text, int param_3)
{
    int local_1;
    int local_3;
    char text_5[252];
    char text_6[228];
    int local_5;
    int text_3;
    int n;
    int local_2;
    unsigned int local_4;
    int this_file;

    strcpy((int)text_5, text);
    strcpy((int)text_6, text);
    local_3 = strchr((int)text_6, 0x21);
    if (local_3 != 0) {
        *(char *)(local_3) = 0;
        text_3 = local_3 + 1;
    }
    FUN_004b3f80((int)text_6);
    this_file = _lopen((int)DAT_005cafe0, 0);
    if (this_file == -1) {
        return 0;
    }
    _hread(this_file, (int)DAT_005cb0e0, 0x38);
    DAT_005cb0dc = (int)DAT_005cb0e0;
    DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x2c);
    DAT_005cafd4 = 0;
    if (DAT_0061b24c > 0x27100 || DAT_0061b24c < 1) {
        DAT_005cafd4 = 1;
        DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x28);
    }
    DAT_0061b234 = *(int *)(DAT_005cb0dc + 4);
    if (DAT_0061b24c > 0x27100 || DAT_0061b24c < 1) {
        _lclose(this_file);
        return 0;
    }
    _hread(this_file, (int)(DAT_005cb0e0 + 0x38), DAT_0061b24c);
    _lclose(this_file);
    if (text_3 != 0) {
        local_5 = 0;
        while (local_5 == 0) {
            text = strchr(text_3, 0x21);
            if (text != 0 && *(char *)(text) != 0) {
                strcpy((int)text_6, text_3);
                local_3 = strchr((int)text_6, 0x21);
                if (local_3 != 0) {
                    *(char *)(local_3) = 0;
                }
                text_3 = local_3 + 1;
                FUN_004b3f80((int)text_6);
                if ((char)FUN_004b3280(param_1, (int)DAT_005cafe0, param_3) == 0) {
                    return 0;
                }
            }
            else {
                local_5 = 1;
            }
        }
    }
    if (DAT_0061b234 > 0x27100 || DAT_0061b234 < 1) {
        return 0;
    }
    local_2 = (int)DAT_005cb0e0;
    local_2 += 0x38;
    local_1 = (int)DAT_005f3190;
    for (n = 0; n < DAT_0061b234; n++) {
        local_4 = ((&*(unsigned char *)(local_1))[0] + 0) + *(unsigned char *)(local_2);
        *(unsigned int *)&local_4 >>= 1;
        *(char *)(local_2) = (char)local_4;
        local_2++;
        local_1++;
    }
    FUN_004b3280(param_1, "fade.wav", param_3);
    DAT_0061b248 = (unsigned int)((DAT_0061b234 - 0x38) * 0xa) / 0x2b11;
    return 1;
}
