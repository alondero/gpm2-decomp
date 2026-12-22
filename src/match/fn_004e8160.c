// MATCH: exact
// Oracle function at virtual address 0x004e8160.

extern unsigned char DAT_005b7980;
extern unsigned char DAT_005b7981;
extern unsigned char DAT_005b7982;
extern unsigned char DAT_005bb142;
extern unsigned int page_choice_1;
int draw_news_page(void);

void draw_news_flash_page(void)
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
    draw_news_page();
    page_choice_1 = f.uVar4;
    DAT_005b7980 = f.uVar1;
    DAT_005b7981 = f.uVar2;
    DAT_005b7982 = f.uVar3;
}
