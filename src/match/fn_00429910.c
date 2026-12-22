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
extern int letter_staff_kind;
extern char contract_role;
extern short player_team;
extern int page_subject;
extern char staff_kind;
int load_team_drivers_page(void);
int show_letter_page(void);
int put_driver_in_seat(int driver, unsigned int team, unsigned int seat, unsigned int salary, unsigned char races, unsigned int race_bonus, unsigned int championship_bonus);
int send_driver_teams(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int atoi();
int atol();
int memcpy();
int strcpy();

void sign_contract(void)
{
    struct {
        unsigned char team;
        unsigned char local_eb;
        unsigned char buffer [52];
        unsigned char local_b6 [2];
        unsigned char driver;
        unsigned char local_b3;
        unsigned char buffer_2 [174];
        int other_driver;
    } frame;

    if (staff_kind == 8) {
        frame.other_driver = put_driver_in_seat(page_choice_1, (int)player_team, page_choice_3,
            atol(&page_text + 0x32), atoi(&page_text + 0x64),
            atol(&page_text + 0x96), atol(&page_text + 0xc8));
        if (network_mode != 0) {
            memcpy(frame.buffer_2, &drivers[page_choice_1], 0xae);
            frame.driver = (unsigned char)page_choice_1;
            frame.local_b3 = 0;
            send_packet(0x4b, 0, 0xfb, 0, &frame.driver, 0xb0);
            if (frame.other_driver != -1) {
                frame.driver = (unsigned char)frame.other_driver;
                memcpy(frame.buffer_2, &drivers[frame.other_driver], 0xae);
                send_packet(0x4b, 0, 0xfb, 0, &frame.driver, 0xb0);
            }
            send_driver_teams();
        }
        page_choice_1 = (int)player_team;
        page_subject = page_choice_1;
        load_team_drivers_page();
    }
    else {
        *(long *)(&DAT_0069eee6 + (staff_kind - 4) * 0x34 + player_team * 0xe78) =
            atol(&page_text + 0x64);
        (&DAT_0069eeea)[(staff_kind - 4) * 0x34 + player_team * 0xe78] =
            (unsigned char)atoi(&page_text + 0x96);
        *(long *)(&DAT_0069eeec + (staff_kind - 4) * 0x34 + player_team * 0xe78) =
            atol(&page_text + 0xc8);
        *(long *)(&DAT_0069eef0 + (staff_kind - 4) * 0x34 + player_team * 0xe78) =
            atol(&page_text + 0xfa);
        (&DAT_0069eee4)[(staff_kind - 4) * 0x34 + player_team * 0xe78] = (unsigned char)page_choice_1;
        (&DAT_0069eef4)[(staff_kind - 4) * 0x34 + player_team * 0xe78] = contract_role;
        switch(staff_kind) {
        case 4:
            (&DAT_0069eef5)[(staff_kind - 4) * 0x34 + player_team * 0xe78] =
                designers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &designer_names + page_choice_1 * 0x14);
            break;
        case 5:
            (&DAT_0069eef5)[(staff_kind - 4) * 0x34 + player_team * 0xe78] =
                engineers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &engineer_names + page_choice_1 * 0x14);
            break;
        case 6:
            (&DAT_0069eef5)[(staff_kind - 4) * 0x34 + player_team * 0xe78] =
                mechanics[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &mechanic_names + page_choice_1 * 0x14);
            break;
        case 7:
            (&DAT_0069eef5)[(staff_kind - 4) * 0x34 + player_team * 0xe78] =
                commercial_managers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &commercial_manager_names + page_choice_1 * 0x14);
            break;
        }
        if (network_mode != 0) {
            memcpy(frame.buffer, (char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3b4), 0x34);
            frame.team = (unsigned char)player_team;
            frame.local_eb = staff_kind - 4;
            send_packet(0x48, 0, 0xfb, 0, &frame.team, 0x36);
        }
        letter_staff_kind = (int)staff_kind;
        page_choice_1 = (int)player_team;
        show_letter_page();
    }
}
