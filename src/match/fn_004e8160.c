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
    int local_1;
    unsigned int local_2;
    int uVar1;
    int uVar2;

    uVar1 = DAT_005b7980;
    uVar2 = DAT_005b7981;
    local_1 = DAT_005b7982;
    local_2 = page_choice_1;
    page_choice_1 = 0;
    DAT_005b7980 = DAT_005bb142;
    draw_news_page();
    page_choice_1 = local_2;
    DAT_005b7980 = uVar1;
    DAT_005b7981 = uVar2;
    DAT_005b7982 = local_1;
}
