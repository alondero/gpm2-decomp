// MATCH: exact
// Oracle function at virtual address 0x004e82b0.

extern unsigned char DAT_005b7980;
int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);

void add_every_story(void)
{
    int story;

    add_news(4, 4, 1);
    for (story = 0; story < 0x36; story = story + 1) {
        if (story != 0x22) {
            add_news(story, 4, 1);
        }
    }
    add_news(10, 0x2b, 1);
    DAT_005b7980 = 10;
}
