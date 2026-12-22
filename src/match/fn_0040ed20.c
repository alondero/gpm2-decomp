// MATCH: exact
// Oracle function at virtual address 0x0040ed20.

extern unsigned char DAT_0069c880;
extern unsigned char DAT_006b9558;
extern unsigned char toolbar_choices;
extern unsigned char toolbar_choice_is_on;
extern unsigned char icons_on_toolbar;

void list_toolbar_icons(void)
{
    int this_count;
    unsigned char the_auStack[48];
    unsigned int i;
    unsigned int j;

    this_count = 0;
    DAT_006b9558 = 0;
    icons_on_toolbar = 0;
    for (j = 0; (int)j < 10; j = j + 1) {
        if (*(unsigned short *)(&DAT_0069c880 + j * 4) != 0xfa) {
            (&toolbar_choices)[this_count * 2] = (&DAT_0069c880)[j * 4];
            (&toolbar_choice_is_on)[this_count * 2] = 1;
            this_count = this_count + 1;
            icons_on_toolbar++;
        }
    }
    for (j = 0; (int)j < 0x30; j = j + 1) {
        i = 0;
        for (; (int)(unsigned int)icons_on_toolbar > (int)i; i = i + 1) {
            if ((unsigned int)(unsigned char)(&toolbar_choices)[i * 2] == j) {
                break;
            }
        }
        if (icons_on_toolbar == i) {
            the_auStack[DAT_006b9558] = (unsigned char)j;
            DAT_006b9558++;
        }
    }
    for (j = 0; (int)j < (int)(unsigned int)DAT_006b9558; j = j + 1) {
        (&toolbar_choices)[this_count * 2] = the_auStack[j];
        (&toolbar_choice_is_on)[this_count * 2] = 0;
        this_count = this_count + 1;
    }
}
