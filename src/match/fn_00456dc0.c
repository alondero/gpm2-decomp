// MATCH: exact
// Oracle function at virtual address 0x00456dc0.

extern unsigned char DAT_006b4780;

int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5)
{
    unsigned char *local_8;

    switch(param_3) {
    case 0:
        local_8 = &DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90;
        break;
    case 1:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 1);
        break;
    case 2:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 2);
        break;
    case 3:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 3);
        break;
    case 4:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 4);
        break;
    case 5:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 5);
        break;
    case 6:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 6);
        break;
    case 8:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 7);
        break;
    case 7:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 8);
        break;
    case 9:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 9);
        break;
    case 10:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 10);
        break;
    case 0xb:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 11);
        break;
    case 0xc:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 12);
        break;
    case 0xd:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 13);
        break;
    case 0xe:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 14);
        break;
    case 0xf:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 15);
        break;
    case 0x10:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 16);
        break;
    case 0x11:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 17);
        break;
    case 0x12:
        local_8 = (unsigned char *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 18);
        break;
    }
    if (param_5 == 1) {
        *local_8 = param_4;
    }
    return *local_8;
}
