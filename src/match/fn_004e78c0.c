// MATCH: exact
// Oracle function at virtual address 0x004e78c0.

extern int race_news;
int show_news_page();

void show_race_news()
{
    show_news_page(0, &race_news);
}
