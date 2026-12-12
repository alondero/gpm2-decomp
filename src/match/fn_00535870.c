// MATCH: exact
// Oracle function at virtual address 0x00535870. Workflow: docs/MATCHING.md

int FUN_00535870(int message)
{
    switch (message) {
    case 0x4:
    case 0x17:
    case 0x18:
    case 0x1d:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x32:
    case 0x3a:
    case 0x3c:
    case 0x42:
    case 0x47:
    case 0x4d:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x88:
    case 0x89:
    case 0x8a:
    case 0xfc:
        return 1;
    default:
        return 0;
    }
}
