// MATCH: exact
// Oracle function at virtual address 0x004de790.

extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
extern unsigned int page_choice_3;
extern unsigned char DAT_0071a8c0;
extern unsigned char DAT_0071a8c4;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_004de820(void);
int FUN_004de850(void);

void show_mail_from(unsigned char param_1, unsigned int param_2)
{
    DAT_005c9489 = param_1;
    DAT_005c9488 = (unsigned char)param_2;
    page_choice_3 = param_2;
    open_page(FUN_004de820, FUN_004de850, ignore_key);
    add_control(1, &DAT_0071a8c0, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(2, &DAT_0071a8c4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
