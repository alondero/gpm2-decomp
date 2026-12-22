// MATCH: exact
// Oracle function at virtual address 0x0050b630.

extern int graphics_buffer;
extern int draw_picture();
extern int upper_case();
extern int strcpy();

void draw_big_letters(int text, int x, int y)
{
    char the_text[40];
    char the_picture;
    int text_2;
    int local_34;

    strcpy((int)the_text, text);
    upper_case((int)the_text);
    text_2 = (int)the_text;
    while ((the_picture = *(char *)(text_2++)) != 0) {
        switch ((unsigned char)the_picture) {
        case 0x57:
            local_34 = 0x14;
            break;
        case 0x4d:
        case 0x58:
            local_34 = 0x13;
            break;
        case 0x59:
            local_34 = 0x12;
            break;
        case 0x34:
        case 0x41:
            local_34 = 0x11;
            break;
        case 0x4a:
        case 0x4b:
        case 0x4e:
            local_34 = 0x10;
            break;
        case 0x52:
        case 0x56:
        case 0x5a:
            local_34 = 0xf;
            break;
        case 0x4f:
        case 0x51:
        case 0x54:
            local_34 = 0xe;
            break;
        case 0xf3:
            the_picture = 0x4f;
            local_34 = 0xe;
            break;
        case 0x45:
        case 0xe9:
            the_picture = 0x45;
        case 0x46:
        case 0x4c:
            local_34 = 0xb;
            break;
        case 0x31:
            local_34 = 8;
            break;
        case 0x2d:
        case 0x49:
            local_34 = 6;
            break;
        case -0x24:
            the_picture = 0x55;
            local_34 = 0xd;
            break;
        case 0x20:
            local_34 = 0xa;
            break;
        default:
            local_34 = 0xd;
        }
        if (the_picture >= 0x41) {
            the_picture = the_picture - 0x41;
        }
        else {
            if (the_picture >= 0x30 && the_picture <= 0x39) {
                the_picture = the_picture - 0x16;
            }
            else {
                the_picture = 0x24;
            }
        }
        draw_picture(the_picture, x, y, 0x14, 0x10, graphics_buffer);
        x += local_34;
    }
}
