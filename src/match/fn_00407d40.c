// MATCH: exact
// Oracle function at virtual address 0x00407d40.

int letter_width(unsigned char letter, int font);

int text_width(int text, unsigned int font)
{
    struct {
        int acc;
        int index;
        char ch;
    } frame;

    frame.acc = 0;
    frame.index = 0;
    while ((frame.ch = *(char *)(frame.index++ + text)) != 0) {
        frame.acc += letter_width(frame.ch, font);
    }
    return frame.acc;
}
