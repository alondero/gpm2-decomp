// MATCH: exact
// Oracle function at virtual address 0x0046ec20.

extern int page_draw;
int FUN_004544d0();
int FUN_00457870();
void FUN_00453b20();
void FUN_00453a20();
void show_page_busy();

void FUN_0046ec20()
{
    if (page_draw == (int)FUN_004544d0) {
        FUN_00453b20();
    } else if (page_draw == (int)FUN_00457870) {
        FUN_00453a20();
    }
    show_page_busy(0);
}
