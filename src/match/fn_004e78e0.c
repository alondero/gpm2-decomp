// MATCH: exact
// Oracle function at virtual address 0x004e78e0.

#include "news.h"

int show_news_page();

void show_all_news(int story)
{
    show_news_page(story, latest_news.stories);
}
