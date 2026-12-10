// MATCH: partial - 81.6%. STUCK remaining: (1) struct local ww lands at ebp-0x14 but oracle has result pair at ebp-0x10 - VC2 slot allocation is NAME-DETERMINED hash-bucket order (proven by probe: declaration order irrelevant), scalars pp mm jj ww gg tt sort in that exact order, but a struct among scalars consistently demotes one slot later than its pure-scalar palette position; no tested struct name reached ebp-0x10. (2) comparison operand orders flip (cmp mem,reg vs reg,mem) possibly cascading from layout. Probe harness: build/probe/probe*.c compile through tools/match.py runner + CoffObject disassembly.
// Oracle function at virtual address 0x0049d640. Workflow: docs/MATCHING.md
// Local names chosen from the VC2 slot-ordering palette (pp mm jj ww gg tt)
// so hash-bucket allocation matches the oracle layout.

struct pair49d640
{
    short first;
    short second;
};

int FUN_004e2bd0(void);
int FUN_004e2c10(void);

struct pair49d640 FUN_0049d640(int unused, int x, int y)
{
    int pp;
    int mm;
    int jj;
    struct pair49d640 ww;
    int gg;
    int tt;

    tt = 0;
    gg = 0;
    pp = FUN_004e2bd0();
    jj = FUN_004e2c10();
    if (pp > x || y < jj)
    {
        if (pp > x)
        {
            mm = pp - x;
        }
        else if (y < jj)
        {
            mm = jj - y;
        }
        mm >>= 2;
        if (mm < 1)
        {
            mm = 1;
        }
        tt -= mm;
        gg -= mm;
    }
    if (pp < x || y > jj)
    {
        if (pp < x)
        {
            mm = x - pp;
        }
        else if (y > jj)
        {
            mm = y - jj;
        }
        mm >>= 2;
        if (mm < 1)
        {
            mm = 1;
        }
        tt -= mm;
        gg -= mm;
    }
    if (x >= y)
    {
        mm = x - y;
    }
    else
    {
        mm = y - x;
    }
    if (mm > 0x14)
    {
        tt -= mm - 0xa;
    }
    ww.first = (short)tt;
    ww.second = (short)gg;
    return ww;
}
