// MATCH: exact
// Oracle function at virtual address 0x00504d70. Written by tools/match_auto.py.

extern int DAT_0054e6c0;
extern int DAT_0057b2ca;
int FUN_00503f90();
int FUN_00504ca0();
int FUN_00505000();
int free();

int FUN_00504d70()
{
    FUN_00503f90(&DAT_0054e6c0);
    FUN_00504ca0();
    FUN_00505000();
    free(DAT_0057b2ca);
    return 1;
}
