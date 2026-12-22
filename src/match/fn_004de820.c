// MATCH: exact
// Oracle function at virtual address 0x004de820.

extern unsigned char viewed_mail_message;
extern unsigned char viewed_mail_team;
void draw_page_background();
void draw_mail_message();

void draw_mail_from()
{
    draw_page_background(0x1d);
    draw_mail_message(viewed_mail_team, viewed_mail_message);
}
