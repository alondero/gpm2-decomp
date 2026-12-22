// MATCH: exact
// Oracle function at virtual address 0x004cbb90.

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069eb3b;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_004cbb90(unsigned char param_1, unsigned char param_2, unsigned char param_3, int param_4, ...)
{
    struct {
        unsigned char counter;
        int *cursor;
        int value;
        unsigned char first;
        unsigned char second;
        unsigned char third;
        int values[10];
    } frame;

    frame.counter = 0;
    if (((&DAT_0069eb3b)[(unsigned int)param_2 * 0xe78] != 1) || (param_2 == 0)) {
    }
    else {
        frame.first = param_1;
        frame.second = param_2;
        frame.third = param_3;
        frame.cursor = &param_4;
        do {
            frame.cursor = frame.cursor + 1;
            frame.value = frame.cursor[-1];
            frame.values[frame.counter] = frame.value;
            frame.counter++;
        } while (frame.value != -1 && (unsigned int)frame.counter < 10);
        frame.cursor = 0;
        if (DAT_0057b2ee != 0) {
            FUN_00506c40(0x53, 0, param_2, 0, &frame.first, 0x2c);
        }
    }
}
