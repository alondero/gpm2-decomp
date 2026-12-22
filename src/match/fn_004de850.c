// MATCH: exact
// Oracle function at virtual address 0x004de850.

#include "mail.h"

extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
extern short page_context;
extern unsigned int active_control;
int advance_game(char key);
int show_mail_list_page(void);
int show_new_mail_page(void);
int remove_deleted_mail(int team);
int abs();

void mail_from_action(void)
{
    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        mail[(unsigned int)DAT_005c9489][(unsigned int)DAT_005c9488].kind =
            -abs((int)mail[(unsigned int)DAT_005c9489][(unsigned int)DAT_005c9488].kind);
        remove_deleted_mail(DAT_005c9489);
    case 2:
        if (page_context == 10) {
            show_new_mail_page();
        }
        else {
            show_mail_list_page();
        }
        break;
    }
}
