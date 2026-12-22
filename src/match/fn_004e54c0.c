// MATCH: exact
// Oracle function at virtual address 0x004e54c0.

extern unsigned short high_scores;
extern unsigned short high_score_count;

void clear_high_scores(void)
{
    int i;

    high_score_count = 0;
    for (i = 0; i <= 0xf; i = i + 1) {
        (&high_scores + 21)[i * 0x1e] = 0xff;
        (&high_scores + 22)[i * 0x1e] = 0;
        (&high_scores + 23)[i * 0x1e] = 0;
        ((unsigned char *)((char *)&high_scores + 0x3a))[i * 0x3c] = 0;
    }
}
