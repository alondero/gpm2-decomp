// MATCH: exact
// Oracle function at virtual address 0x004e5ae0.

#include "news.h"

int news_count()
{
    return latest_news.count;
}
