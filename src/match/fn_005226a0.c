// MATCH: exact
// Oracle function at virtual address 0x005226a0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;

int FUN_005226a0(int record,int part)
{
    int result;

    switch (part) {
    case 0:
        result = (int)(DAT_00638ba8 + record * 0x606 + 0x594);
        break;
    case 1:
        result = (int)(DAT_00638ba8 + record * 0x606 + 0x57c);
        break;
    case 2:
        result = (int)(DAT_00638ba8 + record * 0x606 + 0x588);
        break;
    }
    return result;
}
