// MATCH: exact
// Oracle function at virtual address 0x004e8320.

extern unsigned char latest_news;
int add_news(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int write_news_story(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4);

void FUN_004e8320(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        add_news(0x23, local_8, 0);
        add_news(0x24, local_8, 0);
        write_news_story(&latest_news, 0x13, local_8, 0);
    }
}
