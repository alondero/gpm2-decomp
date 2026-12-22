// MATCH: exact
// Oracle function at virtual address 0x00520450.

int strrchr();

int last_name(int param_1)
{
    int aa;

    aa = strrchr(param_1, 0x20) + 1;
    if (aa == 1) {
        aa = param_1;
    }
    return aa;
}
