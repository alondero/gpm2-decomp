// MATCH: exact
// Oracle function at virtual address 0x0052bc30.

extern short shown_cars[];
extern short two_cars_view_on;
extern short DAT_0067d9d8;
extern short DAT_0067d9da[];
extern short two_cars_message_count;

void clear_two_cars_view()
{
    int i;

    for (i = 0; i < 3; i++) {
        shown_cars[i] = -1;
    }
    for (i = 0; i < 0x27; i++) {
    }
    DAT_0067d9da[i] = -1;
    two_cars_view_on = 0;
    DAT_0067d9d8 = 0;
    two_cars_message_count = 0;
}
