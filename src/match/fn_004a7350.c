// MATCH: exact
// Oracle function at virtual address 0x004a7350.

#include "staff.h"

extern unsigned char DAT_006515b0;
extern unsigned char DAT_006515d6[];
extern unsigned int page_choice_1;
int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);

void FUN_004a7350(void)
{
    struct {
        int remaining;
        int current;
        int outer;
        int result;
        int values[6];
        int inner;
    } frame;

    frame.inner = 0;
    frame.outer = 0;
    frame.values[0] = 1;
    frame.values[1] = 0;
    frame.values[2] = 0;
    frame.values[3] = 0;
    frame.values[4] = 0;
    frame.values[5] = 0;
    for (; frame.outer < 3; frame.outer = frame.outer + 1) {
        switch (frame.outer) {
        case 0:
            frame.result = find_designer(page_choice_1);
            frame.values[1] = (int)designers[frame.result].assistants[4];
            frame.values[2] = (int)designers[frame.result].assistants[3];
            frame.values[3] = (int)designers[frame.result].assistants[2];
            frame.values[4] = (int)designers[frame.result].assistants[1];
            frame.values[5] = (int)designers[frame.result].assistants[0];
            break;
        case 1:
            frame.result = find_engineer(page_choice_1);
            frame.values[1] = (int)engineers[frame.result].assistants[4];
            frame.values[2] = (int)engineers[frame.result].assistants[3];
            frame.values[3] = (int)engineers[frame.result].assistants[2];
            frame.values[4] = (int)engineers[frame.result].assistants[1];
            frame.values[5] = (int)engineers[frame.result].assistants[0];
            break;
        case 2:
            frame.result = find_mechanic(page_choice_1);
            frame.values[1] = (int)mechanics[frame.result].assistants[4];
            frame.values[2] = (int)mechanics[frame.result].assistants[3];
            frame.values[3] = (int)mechanics[frame.result].assistants[2];
            frame.values[4] = (int)mechanics[frame.result].assistants[1];
            frame.values[5] = (int)mechanics[frame.result].assistants[0];
            break;
        }
        frame.remaining = (int)*(short *)(&DAT_006515b0 + page_choice_1 * 0x62 + frame.outer * 2);
        for (frame.inner = 0; frame.inner < 6; frame.inner = frame.inner + 1) {
            frame.current = frame.values[frame.inner];
            if (frame.current > frame.remaining) {
                frame.current = frame.remaining;
            }
            frame.remaining = frame.remaining - -(-frame.current);
            *(short *)(DAT_006515d6 + (page_choice_1 * 0x62 + sizeof(char) - 1) + (frame.inner * 2 + sizeof(char) - 1) + frame.outer * 0xc) = (short)frame.current;
        }
    }
}
