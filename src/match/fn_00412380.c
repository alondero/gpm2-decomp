// MATCH: exact
// Oracle function at virtual address 0x00412380.

extern int picture_area[4];

int unpack_pcx(int screen, int data, int screen_width, int width, int height, int flags)
{
    int screen_width_2;
    int i;
    int run;
    int bottom;
    int first_row;
    unsigned char pixel;
    int right_edge;
    int the_left;

    if ((*(int *)((char *)&flags + 1) & 2) != 0) {
        the_left = picture_area[0];
        right_edge = picture_area[2] + the_left;
        first_row = picture_area[1];
        bottom = picture_area[3] + first_row;
    }
    screen += screen_width;
    if ((*(int *)((char *)&flags + 1) & 2) != 0) {
        for (i = 0; i < height; i++) {
            screen_width_2 = screen_width;
            while (screen_width_2 < width) {
                pixel = *(char *)(data);
                data++;
                if ((unsigned char)(pixel & 0xc0) == 0xc0) {
                    run = pixel & 0x3f;
                    pixel = *(char *)(data);
                    data++;
                    if (pixel != 0) {
                        while (run-- != 0) {
                            if (screen_width_2 >= the_left && screen_width_2 <= right_edge && i >= first_row && i <= bottom) {
                                *(char *)(screen) = (char)pixel;
                                screen++;
                            }
                            else {
                                screen++;
                            }
                            screen_width_2++;
                        }
                    }
                    else {
                        screen_width_2 += run;
                        screen += run;
                    }
                }
                else {
                    if (screen_width_2 >= the_left && screen_width_2 <= right_edge && i >= first_row && i <= bottom && pixel != 0) {
                        *(char *)(screen) = (char)pixel;
                        screen++;
                    }
                    else {
                        screen++;
                    }
                    screen_width_2++;
                }
            }
            screen -= width - screen_width;
            screen += 0x280;
        }
    }
    else {
        if ((flags & 0x20) == 0) {
            for (i = 0; i < height; i++) {
                screen_width_2 = screen_width;
                while (screen_width_2 < width) {
                    pixel = *(char *)(data);
                    data++;
                    if ((unsigned char)(pixel & 0xc0) == 0xc0) {
                        run = pixel & 0x3f;
                        pixel = *(char *)(data);
                        data++;
                        screen_width_2 += run;
                        while (run-- != 0) {
                            *(char *)(screen) = (char)pixel;
                            screen++;
                        }
                    }
                    else {
                        *(char *)(screen) = (char)pixel;
                        screen++;
                        screen_width_2++;
                    }
                }
                screen -= width - screen_width;
                screen += 0x280;
            }
        }
        else {
            for (i = 0; i < height; i++) {
                screen_width_2 = screen_width;
                while (screen_width_2 < width) {
                    pixel = *(char *)(data);
                    data++;
                    if ((unsigned char)(pixel & 0xc0) == 0xc0) {
                        run = pixel & 0x3f;
                        pixel = *(char *)(data);
                        data++;
                        screen_width_2 += run;
                        if (pixel != 0) {
                            while (run-- != 0) {
                                *(char *)(screen) = (char)pixel;
                                screen++;
                            }
                        }
                        else {
                            screen += run;
                        }
                    }
                    else {
                        if (pixel != 0) {
                            *(char *)(screen) = (char)pixel;
                            screen++;
                        }
                        else {
                            screen++;
                        }
                        screen_width_2++;
                    }
                }
                screen -= width - screen_width;
                screen += 0x280;
            }
        }
    }
    return 1;
}
