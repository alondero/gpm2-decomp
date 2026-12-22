// MATCH: exact
// Oracle function at virtual address 0x00457e40.

unsigned int FUN_00457e40(int param_1)
{
    unsigned int result;

    if (param_1 == -3) {
        result = 0x26ae;
    }
    else if (param_1 == 0) {
        result = 0x26ad;
    }
    else if (param_1 == -1) {
        result = 0x26af;
    }
    else if (param_1 == 1) {
        result = 0x26b1;
    }
    else if (param_1 == 2) {
        result = 0x26b2;
    }
    else {
        result = 0x26b0;
    }
    return result;
}
