// MATCH: exact
// Oracle function at virtual address 0x00429910.

#include "team.h"
#include "staff.h"
#include "driver.h"

extern int network_mode;
extern char page_text;
extern int page_choice_1;
extern int page_choice_3;
extern char mechanic_names;
extern char DAT_0069eb30;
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
    int the_other_driver;
    struct {
        unsigned char driver;
        unsigned char local_b3;
        unsigned char buffer_2[174];
    } the_packet;
    struct {
        unsigned char team;
        unsigned char local_eb;
        unsigned char buffer[52];
        unsigned char local_b6[2];
    } this_packet;

    if (staff_kind == 8) {
        the_other_driver = put_driver_in_seat(page_choice_1, (int)player_team, page_choice_3,
            atol(&page_text + 0x32), atoi(&page_text + 0x64),
            atol(&page_text + 0x96), atol(&page_text + 0xc8));
        if (network_mode != 0) {
            memcpy(the_packet.buffer_2, &drivers[page_choice_1], 0xae);
            the_packet.driver = (unsigned char)page_choice_1;
            the_packet.local_b3 = 0;
            send_packet(0x4b, 0, 0xfb, 0, &the_packet.driver, 0xb0);
            if (the_other_driver != -1) {
                the_packet.driver = (unsigned char)the_other_driver;
                memcpy(the_packet.buffer_2, &drivers[the_other_driver], 0xae);
                send_packet(0x4b, 0, 0xfb, 0, &the_packet.driver, 0xb0);
            }
            send_driver_teams();
        }
        page_choice_1 = (int)player_team;
        page_subject = page_choice_1;
        load_team_drivers_page();
    }
    else {
        teams[player_team].contracts[staff_kind - 4].salary =
            atol(&page_text + 0x64);
        teams[player_team].contracts[staff_kind - 4].races =
            (unsigned char)atoi(&page_text + 0x96);
        teams[player_team].contracts[staff_kind - 4].race_bonus =
            atol(&page_text + 0xc8);
        teams[player_team].contracts[staff_kind - 4].championship_bonus =
            atol(&page_text + 0xfa);
        teams[player_team].contracts[staff_kind - 4].person = (unsigned char)page_choice_1;
        teams[player_team].contracts[staff_kind - 4].field_10 = contract_role;
        switch(staff_kind) {
        case 4:
            teams[player_team].contracts[staff_kind - 4].ability =
                designers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &designer_names + page_choice_1 * 0x14);
            break;
        case 5:
            teams[player_team].contracts[staff_kind - 4].ability =
                engineers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &engineer_names + page_choice_1 * 0x14);
            break;
        case 6:
            teams[player_team].contracts[staff_kind - 4].ability =
                mechanics[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &mechanic_names + page_choice_1 * 0x14);
            break;
        case 7:
            teams[player_team].contracts[staff_kind - 4].ability =
                commercial_managers[page_choice_1].ability;
            strcpy((char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &commercial_manager_names + page_choice_1 * 0x14);
            break;
        }
        if (network_mode != 0) {
            memcpy(this_packet.buffer, (char *)(player_team * 0xe78 + (staff_kind - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3b4), 0x34);
            this_packet.team = (unsigned char)player_team;
            this_packet.local_eb = staff_kind - 4;
            send_packet(0x48, 0, 0xfb, 0, &this_packet.team, 0x36);
        }
        letter_staff_kind = (int)staff_kind;
        page_choice_1 = (int)player_team;
        show_letter_page();
    }
}
