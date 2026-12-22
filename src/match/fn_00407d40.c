// MATCH: exact
// Oracle function at virtual address 0x00407d40.

int letter_width(unsigned char letter, int font);

int text_width(int text, unsigned int font)
{
    int index_3;
    char ch_2;
    int acc_2;

    acc_2 = 0;
    index_3 = 0;
    while ((ch_2 = *(char *)(index_3++ + text)) != 0) {
        acc_2 += letter_width(ch_2, font);
    }
    return acc_2;
}
