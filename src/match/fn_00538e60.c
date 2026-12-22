// MATCH: exact
// Oracle function at virtual address 0x00538e60.

extern int DAT_005425d0;
int FUN_00538440(int, int, int, int, int);
void FUN_00538f30();
void FUN_005391f0();

int poll_link_messages(void)
{
    int the_result;
    unsigned int the_rate;
    int the_second;
    int this_third;

    the_rate = 0x61a8;
    do {
        the_second = 0;
        this_third = 0;
        the_result = FUN_00538440((int)&the_second, (int)&this_third, 1, (int)&DAT_005425d0, (int)&the_rate);
        if (the_result == 0x8877001e) {
            continue;
        }
        if (the_result == 0 && (the_rate >= 1 || the_rate >= 4)) {
            if (the_second == 0) {
                FUN_00538f30((int)&DAT_005425d0, the_rate, the_second, this_third);
            } else {
                FUN_005391f0((int)&DAT_005425d0, the_rate, the_second, this_third);
            }
        } else {
            goto loop_exit;
        }
    } while (1);
loop_exit:
    return the_result;
}
