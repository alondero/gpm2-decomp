// MATCH: exact
// Oracle function at virtual address 0x004e8390.

extern char latest_news[];
void write_news_story();

void FUN_004e8390()
{
    int i;

    for (i = 0; i < 0x36; i = i + 1) {
        write_news_story(latest_news, 5, i, 0);
    }
}
