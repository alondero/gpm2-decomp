// MATCH: exact
// Oracle function at virtual address 0x004e7850.

unsigned int news_is_new(int param_1, unsigned char story)
{
    int i;

    for (i = 0; i < *(short *)(param_1 + 0x3660); i = i + 1) {
        if (*(short *)(i * 0xf0 + 0xe6 + param_1) == story) {
            return 0;
        }
    }
    return 1;
}
