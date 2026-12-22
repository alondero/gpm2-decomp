// MATCH: exact
// Oracle function at virtual address 0x00504d70.

extern int link_choice;
extern int link_app;
int FUN_00503f90();
int FUN_00504ca0();
int FUN_00505000();
int free();

int FUN_00504d70()
{
    FUN_00503f90(&link_choice);
    FUN_00504ca0();
    FUN_00505000();
    free(link_app);
    return 1;
}
