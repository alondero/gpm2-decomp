// MATCH: exact
// Oracle function at virtual address 0x0040bc70.

extern unsigned char secret_letters_typed;
extern int pressed_key;
extern char DAT_00715434[];
struct block_10 { char bytes[10]; };
extern int ignore_key();
extern int show_cheat_panel();
extern int tolower();

void main_page_key(void)
{
    char local_c[12];

    *(struct block_10 *)local_c = *(struct block_10 *)DAT_00715434;
    if (*(char *)(local_c + secret_letters_typed) == tolower(pressed_key)) {
        secret_letters_typed++;
        if (*(char *)(local_c + secret_letters_typed) == 0) {
            secret_letters_typed = 0;
            show_cheat_panel();
        }
    }
    else {
        secret_letters_typed = 0;
    }
    ignore_key();
}
