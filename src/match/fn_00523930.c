// MATCH: exact
// Oracle function at virtual address 0x00523930.

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern short DAT_006811a0;
extern short DAT_006811aa;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006ac4d1;
int FUN_004a0a20(int param_1);

void FUN_00523930(int param_1)
{
    struct {
        int target;
        char *curve;
        unsigned int gear;
        int speed;
    } frame;

    frame.curve = (char *)&DAT_006b4780 +
        (unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x26 + DAT_00638ba8) * 0x90 +
        *(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0;
    frame.target = (int)*(short *)((int)&DAT_006811aa +
        ((int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) >> 1) * 0xe);
    if (*(short *)(param_1 * 0x606 + 0x7a + DAT_00638ba8) == 1) {
        frame.target = frame.target - *(short *)(param_1 * 0x606 + 0x5a2 + DAT_00638ba8);
    }
    if (((DAT_0066dc37 == 5) && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) <= 1)) &&
        (*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) < DAT_006811a0 >> 1)) {
        *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
            *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) +
            *(short *)(FUN_004a0a20(0) * 0x606 + 0x53a + DAT_00638ba8) * 4;
        frame.target = (int)DAT_006811aa;
    }
    *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
        *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) +
        (int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8);
    if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
        switch (*(short *)(frame.curve + 0x2a)) {
        case 6:
            *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
                *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
                ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 2);
            break;
        case 5:
            *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
                *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
                ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 1);
            break;
        case 4:
            *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
                *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
                ((((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 2) >> 2) + ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 1));
            if (DAT_006ac4d1 == 0) {
                *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
                    *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) -
                    ((int)*(short *)(param_1 * 0x606 + 0x53a + DAT_00638ba8) >> 2);
            }
            break;
        }
    }
    if (14000 < *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) {
        if (*(unsigned char *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) <
            *(unsigned char *)(param_1 * 0x606 + 0x535 + DAT_00638ba8)) {
            (*(unsigned char *)(param_1 * 0x606 + 0x534 + DAT_00638ba8))++;
            *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 8000;
            if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
                if (DAT_006ac4d1 == 0) {
                    if (*(short *)(frame.curve + 0x2a) == 5) {
                        *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 2000;
                    }
                    else if (*(short *)(frame.curve + 0x2a) == 4) {
                        *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 1000;
                    }
                }
                else if (*(short *)(frame.curve + 0x2a) == 4) {
                    *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 4000;
                }
            }
        }
        else if (16000 < *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) {
            *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 16000;
        }
    }
    frame.gear = (unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x534 + DAT_00638ba8);
    frame.speed = *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8) +
        (unsigned int)((*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
        *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) *
        *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) / 16000;
    if (frame.target < frame.speed) {
        if (*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8) < frame.target) {
            if (700 < frame.speed) {
                frame.speed = frame.speed - 700;
            }
            while ((frame.speed < *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            *(unsigned char *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) = (unsigned char)frame.gear;
            *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
                ((frame.speed - *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) * 16000) /
                (*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
                *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8));
        }
        else {
            while ((frame.target < *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            *(unsigned char *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) = (unsigned char)frame.gear;
            if (*(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) == 0) {
                *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 1;
            }
            else {
                *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) =
                    ((frame.target - *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) * 16000) /
                    (*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
                    *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8));
            }
            if (*(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) < 1000) {
                *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 1000;
            }
        }
    }
    frame.speed = *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8) +
        (unsigned int)((*(int *)(param_1 * 0x606 + frame.gear * 8 + 0x540 + DAT_00638ba8) -
        *(int *)(param_1 * 0x606 + frame.gear * 8 + 0x53c + DAT_00638ba8)) *
        *(int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8)) / 16000;
    *(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8) = (short)frame.speed;
}
