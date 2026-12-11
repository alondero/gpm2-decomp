// MATCH: exact
// Oracle function at virtual address 0x00403d60. Workflow: docs/MATCHING.md

int FUN_00403e30(char);
int FUN_00404210(char);
int FUN_00404530(char);
int FUN_00404890(char);
int FUN_00404ba0(char);

int FUN_00403d60(char param_1, int param_2)
{
    int width;

    width = 0;
    switch (param_2) {
    case 7:
        width += FUN_00404890(param_1);
        break;
    case 4:
        width++;
    case 2:
    case 5:
    case 6:
        width += FUN_00404530(param_1);
        break;
    case 9:
    case 10:
        width += FUN_00403e30(param_1);
        break;
    case 8:
        width += FUN_00404ba0(param_1);
        break;
    case 3:
    default:
        width += FUN_00404210(param_1);
        break;
    }
    return width;
}
