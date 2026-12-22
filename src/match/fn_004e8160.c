// MATCH: exact
// Oracle function at virtual address 0x004e8160.

extern unsigned char DAT_005b7980;
extern unsigned char DAT_005b7981;
extern unsigned char DAT_005b7982;
extern unsigned char DAT_005bb142;
extern unsigned int page_choice_1;
int FUN_004e7af0(void);

void FUN_004e8160(void)
{
    struct frame {
        int uVar2;
        unsigned int uVar4;
        int uVar1;
        int uVar3;
    } f;

    f.uVar1 = DAT_005b7980;
    f.uVar2 = DAT_005b7981;
    f.uVar3 = DAT_005b7982;
    f.uVar4 = page_choice_1;
    page_choice_1 = 0;
    DAT_005b7980 = DAT_005bb142;
    FUN_004e7af0();
    page_choice_1 = f.uVar4;
    DAT_005b7980 = f.uVar1;
    DAT_005b7981 = f.uVar2;
    DAT_005b7982 = f.uVar3;
}
