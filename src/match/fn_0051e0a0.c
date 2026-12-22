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
    struct frame {
        int action;
        int yy;
        int i;
        int driver;
    } f;

    f.i = 0;
    f.driver = DAT_0054dfe4[f.i * 4];
    f.yy = DAT_0054dfe8[f.i * 4];
    f.action = DAT_0054dfec[f.i * 4];
    for (; f.i < 0x14; f.i++) {
        switch (DAT_0054dfe0[f.i * 4]) {
        case 1:
            if (mode == 1) {
                add_news(0x15, f.driver, f.yy);
                send_mail(drivers[f.driver].team, 0, 9, f.driver, f.yy, f.action, -1);
            }
            break;
        case 2:
            if (mode == 1) {
            }
            break;
        }
    }
}
