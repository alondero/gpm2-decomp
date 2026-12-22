// MATCH: exact
// Oracle function at virtual address 0x004e78e0.

extern int latest_news;
int show_news_page();

void show_all_news(int a1)
{
    show_news_page(a1, &latest_news);
}
