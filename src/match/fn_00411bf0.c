// MATCH: exact
// Oracle function at virtual address 0x00411bf0.

extern int toupper();

void upper_case(int text)
{
    char the_letter;

    while ((the_letter = *(char *)(text)) != 0) {
        if ((unsigned char)the_letter > 0x7f) {
            switch (the_letter) {
            case -4:
                the_letter = 0xdc;
                break;
            case -0x17:
                the_letter = 0xc9;
                break;
            case -0x1c:
                the_letter = 0xc4;
                break;
            case -0xa:
                the_letter = 0xd6;
                break;
            }
            *(char *)(text) = the_letter;
            text++;
        }
        else {
            *(char *)(text) = toupper(the_letter);
            text++;
        }
    }
}
