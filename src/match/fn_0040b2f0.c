// MATCH: exact
// Oracle function at virtual address 0x0040b2f0.

void draw_page_background();

void draw_main_page()
{
    int unread;

    unread = 1;
    draw_page_background(1);
}
