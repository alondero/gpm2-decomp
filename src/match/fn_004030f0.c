// MATCH: exact
// Oracle function at virtual address 0x004030f0.

extern int grouped_text;
int _itoa();

void FUN_004030f0(int number)
{
    _itoa(number, &grouped_text, 0xa);
}
