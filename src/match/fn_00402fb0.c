// MATCH: exact
// Oracle function at virtual address 0x00402fb0.

extern int framebuffer;
extern char DAT_006e8f00[];
void FUN_00402f30();

void FUN_00402fb0(void)
{
    int screen;
    int i;
    int j;

    screen = framebuffer;
    for (j = 0xa; j < 0xf6; j++) {
        for (i = 0; i < 0x27e; i++) {
            *(char *)screen = (char)j;
            screen++;
        }
        screen += 2;
    }
    for (j = 0xa; j < 0xe8; j++) {
        for (i = 0; i < 0x27e; i++) {
            *(char *)screen = (char)j;
            screen++;
        }
        screen += 2;
    }
    FUN_00402f30(DAT_006e8f00, framebuffer, 0, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 2, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 6, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 0x47, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 0x1ca, 0xff);
}
