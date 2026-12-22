// MATCH: exact
// Oracle function at virtual address 0x004ef0b0.

extern int DAT_005b04b4;
void show_title_page();

void FUN_004ef0b0()
{
    show_title_page();
    goto done;
    if (DAT_005b04b4 != 0) {
    } else {
        show_title_page();
    }
done:
    ;
}
