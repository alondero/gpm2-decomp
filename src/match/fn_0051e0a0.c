// MATCH: exact
// Oracle function at virtual address 0x0051e0a0.

#include "driver.h"

extern int DAT_0054dfe0[];
extern int DAT_0054dfe4[];
extern int DAT_0054dfe8[];
extern int DAT_0054dfec[];
void send_mail();
void add_news();

void FUN_0051e0a0(int mode)
{
    int the_driver;
    int i;
    int the_other_subject;
    int action_2;

    i = 0;
    the_driver = DAT_0054dfe4[i * 4];
    the_other_subject = DAT_0054dfe8[i * 4];
    action_2 = DAT_0054dfec[i * 4];
    for (; i < 0x14; i++) {
        switch (DAT_0054dfe0[i * 4]) {
        case 1:
            if (mode == 1) {
                add_news(0x15, the_driver, the_other_subject);
                send_mail(drivers[the_driver].team, 0, 9, the_driver, the_other_subject, action_2, -1);
            }
            break;
        case 2:
            if (mode == 1) {
            }
            break;
        }
    }
}
