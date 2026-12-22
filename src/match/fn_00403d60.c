// MATCH: exact
// Oracle function at virtual address 0x00403d60.

int FUN_00403e30(char);
int label_letter_width(char);
int FUN_00404530(char);
int FUN_00404890(char);
int FUN_00404ba0(char);

int letter_width(char letter, int font)
{
    int width;

    width = 0;
    switch (font) {
    case 7:
        width += FUN_00404890(letter);
        break;
    case 4:
        width++;
    case 2:
    case 5:
    case 6:
        width += FUN_00404530(letter);
        break;
    case 9:
    case 10:
        width += FUN_00403e30(letter);
        break;
    case 8:
        width += FUN_00404ba0(letter);
        break;
    case 3:
    default:
        width += label_letter_width(letter);
        break;
    }
    return width;
}
