// MATCH: exact
// Oracle function at virtual address 0x004e8320.

extern unsigned char latest_news;
int add_news(unsigned int story, unsigned int param_2, unsigned int param_3);
int write_news_story(unsigned int param_1, unsigned int story, int driver, unsigned int team);

void FUN_004e8320(void)
{
    int i;

    for (i = 0; i < 0xd; i = i + 1) {
        add_news(0x23, i, 0);
        add_news(0x24, i, 0);
        write_news_story(&latest_news, 0x13, i, 0);
    }
}
