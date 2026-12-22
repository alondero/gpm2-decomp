// MATCH: exact
// Oracle function at virtual address 0x0052b420.

extern int page_choice_1;
extern int DAT_0069f621[];
void show_lap_times_of();

void next_running_car(int step)
{
    int this_result;
    int the_value;
    int i;

    the_value = page_choice_1;
    for (i = 0; i < 0x1a; i++) {
        the_value += step;
        if (the_value < 0) {
            the_value = 0x26;
        } else if (the_value >= 0x27) {
            the_value = 0;
        }
        this_result = ((signed char *)&DAT_0069f621[(the_value / 3) * 926])[the_value % 3];
        if (this_result >= 0) {
            show_lap_times_of(this_result);
            break;
        }
    }
}
