// MATCH: exact
// Oracle function at virtual address 0x00475820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_car_design_page(void);
int load_research_pictures(void);
int show_acquire_technology_page(void);
int open_research_projects_page(void);

void open_research_page(int icon)
{
    int the_title;
    int text;

    text_colour = 0xb;
    load_research_pictures();
    switch (icon) {
    case 0:
        open_research_projects_page();
        break;
    case 1:
        show_car_design_page();
        break;
    case 2:
        if (teams[player_team].technology_enquiries > 0) {
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            the_title = (int)&title_buffer;
            LoadStringA(app_instance, 0x1edd, &text_buffer, 0xff);
            text = (int)&text_buffer;
            show_message(main_window, text, the_title, 0);
        }
        else {
            show_acquire_technology_page();
        }
        break;
    }
}
