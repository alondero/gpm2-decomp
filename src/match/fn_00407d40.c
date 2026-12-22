// MATCH: exact
// Oracle function at virtual address 0x00407d40.

int FUN_00403d60(unsigned char param_1, int param_2);

int FUN_00407d40(int param_1, unsigned int param_2)
{
    struct {
        int acc;
        int index;
        char ch;
    } frame;

    frame.acc = 0;
    frame.index = 0;
    while ((frame.ch = *(char *)(frame.index++ + param_1)) != 0) {
        frame.acc += FUN_00403d60(frame.ch, param_2);
    }
    return frame.acc;
}
