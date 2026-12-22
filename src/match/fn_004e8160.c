// MATCH: exact
// Oracle function at virtual address 0x004e8160.

extern unsigned char news_page_stories;
extern unsigned char news_page_teams;
extern unsigned char news_page_values;
extern unsigned char news_flash_story;
extern unsigned int page_choice_1;
int draw_news_page(void);

void draw_news_flash_page(void)
{
    int local_1;
    unsigned int local_2;
    int uVar1;
    int uVar2;

    uVar1 = news_page_stories;
    uVar2 = news_page_teams;
    local_1 = news_page_values;
    local_2 = page_choice_1;
    page_choice_1 = 0;
    news_page_stories = news_flash_story;
    draw_news_page();
    page_choice_1 = local_2;
    news_page_stories = uVar1;
    news_page_teams = uVar2;
    news_page_values = local_1;
}
