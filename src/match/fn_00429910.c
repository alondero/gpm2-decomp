// MATCH: exact
// Oracle function at virtual address 0x00429910.

#include "staff.h"
#include "driver.h"

extern int network_mode;
extern char page_text;
extern int page_choice_1;
extern int page_choice_3;
extern char mechanic_names;
extern char DAT_0069eb30;
extern char DAT_0069eee4;
extern char DAT_0069eee6;
extern char DAT_0069eeea;
extern char DAT_0069eeec;
extern char DAT_0069eef0;
extern char DAT_0069eef4;
extern char DAT_0069eef5;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int DAT_006b7420;
extern char DAT_006b7574;
extern short player_team;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_00413200(void);
int FUN_00424860(void);
int FUN_00427330(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned char param_5, unsigned int param_6, unsigned int param_7);
int FUN_0042b430(void);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int atoi();
int atol();
int memcpy();
int strcpy();

void FUN_00429910(void)
{
    struct {
        unsigned char local_ec;
        unsigned char local_eb;
        unsigned char local_ea [52];
        unsigned char local_b6 [2];
        unsigned char local_b4;
        unsigned char local_b3;
        unsigned char local_b2 [174];
        int local_8;
    } frame;

    if (DAT_006e9328 == 8) {
        frame.local_8 = FUN_00427330(page_choice_1, (int)player_team, page_choice_3,
            atol(&page_text + 0x32), atoi(&page_text + 0x64),
            atol(&page_text + 0x96), atol(&page_text + 0xc8));
        if (network_mode != 0) {
            memcpy(frame.local_b2, &drivers[page_choice_1], 0xae);
            frame.local_b4 = (unsigned char)page_choice_1;
            frame.local_b3 = 0;
            send_packet(0x4b, 0, 0xfb, 0, &frame.local_b4, 0xb0);
            if (frame.local_8 != -1) {
                frame.local_b4 = (unsigned char)frame.local_8;
                memcpy(frame.local_b2, &drivers[frame.local_8], 0xae);
                send_packet(0x4b, 0, 0xfb, 0, &frame.local_b4, 0xb0);
            }
            FUN_0042b430();
        }
        page_choice_1 = (int)player_team;
        DAT_006e8b04 = page_choice_1;
        FUN_00413200();
    }
    else {
        *(long *)(&DAT_0069eee6 + (DAT_006e9328 - 4) * 0x34 + player_team * 0xe78) =
            atol(&page_text + 0x64);
        (&DAT_0069eeea)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] =
            (unsigned char)atoi(&page_text + 0x96);
        *(long *)(&DAT_0069eeec + (DAT_006e9328 - 4) * 0x34 + player_team * 0xe78) =
            atol(&page_text + 0xc8);
        *(long *)(&DAT_0069eef0 + (DAT_006e9328 - 4) * 0x34 + player_team * 0xe78) =
            atol(&page_text + 0xfa);
        (&DAT_0069eee4)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] = (unsigned char)page_choice_1;
        (&DAT_0069eef4)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] = DAT_006b7574;
        switch(DAT_006e9328) {
        case 4:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] =
                designers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &designer_names + page_choice_1 * 0x14);
            break;
        case 5:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] =
                engineers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &engineer_names + page_choice_1 * 0x14);
            break;
        case 6:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] =
                mechanics[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &mechanic_names + page_choice_1 * 0x14);
            break;
        case 7:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78] =
                commercial_managers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &commercial_manager_names + page_choice_1 * 0x14);
            break;
        }
        if (network_mode != 0) {
            memcpy(frame.local_ea, (char *)(player_team * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3b4), 0x34);
            frame.local_ec = (unsigned char)player_team;
            frame.local_eb = DAT_006e9328 - 4;
            send_packet(0x48, 0, 0xfb, 0, &frame.local_ec, 0x36);
        }
        DAT_006b7420 = (int)DAT_006e9328;
        page_choice_1 = (int)player_team;
        FUN_00424860();
    }
}
