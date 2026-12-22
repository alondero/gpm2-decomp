// MATCH: exact
// Oracle function at virtual address 0x004e8390.

extern char latest_news[];
void write_news_story();

void FUN_004e8390()
{
    int pp;

    for (pp = 0; pp < 0x36; pp = pp + 1) {
        write_news_story(latest_news, 5, pp, 0);
    }
}
