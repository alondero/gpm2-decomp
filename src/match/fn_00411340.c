// MATCH: exact
// Oracle function at virtual address 0x00411340.

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f734c;
extern unsigned char DAT_00713d00;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411410(int param_1, int param_2);
int FUN_0044c800(char *param_1);
int memmove();
int strchr();
int strcpy();
int strlen();

int FUN_00411340(int param_1)
{
    struct frame {
        int result;
        char *colon;
        char text[100];
    } f;

    FUN_00411410(DAT_006e8eec + 7, DAT_006f734c - 0xe, 0);
    if (param_1 != 0) {
        f.result = FUN_0044c800(&DAT_00713d00);
    }
    else {
        DAT_006dd4f8 = 0xb;
        strcpy(f.text, &DAT_00713d00);
        f.colon = strchr(f.text, 0x3a);
        if (f.colon != (char *)0x0) {
            memmove(f.colon, f.colon + 1, strlen(f.colon));
        }
        DAT_006dd4f8 = 0xb;
        f.result = FUN_004039a0(f.text, DAT_006e8eec + 0xe, DAT_006be744 + 2, 4) + 2;
    }
    return f.result;
}
