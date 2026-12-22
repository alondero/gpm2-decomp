// MATCH: exact
// Oracle function at virtual address 0x004110d0.

extern int strlen();
extern int toupper();

int capitalise_words(int text)
{
    int i;
    unsigned char local_1;
    int the_text;

    local_1 = 1;
    the_text = text;
    for (i = 0; strlen(text) > i; i++) {
        if (local_1 != 0) {
            *(char *)(the_text) = toupper(*(char *)(the_text));
            local_1 = 0;
        }
        switch (*(char *)(the_text)) {
        case 0x20:
        case 0x2a:
        case 0x2c:
        case 0x2e:
        case 0x3a:
        case 0x3b:
            local_1 = 1;
            break;
        default:
            break;
        }
        the_text++;
    }
    return text;
}
