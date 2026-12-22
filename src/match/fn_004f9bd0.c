// MATCH: exact
// Oracle function at virtual address 0x004f9bd0.

extern char DAT_0071b3b8[];
extern char DAT_0071b3cc[];
extern char DAT_0071b3e0[];
extern char DAT_0071b3f4[];
extern char DAT_0071b408[];
extern char DAT_0071b41c[];
extern char DAT_0071b430[];
extern char DAT_0071b444[];
extern char DAT_0071b458[];
extern char DAT_0071b46c[];

int FUN_004f9bd0(int param_1)
{
    switch (param_1) {
    case 1:
        return (int)"String ";
    case 2:
        return (int)(DAT_0071b3b8 + 4);
    case 4:
        return (int)(DAT_0071b3cc + 4);
    case 8:
        return (int)(DAT_0071b3e0 + 4);
    case 0x10:
        return (int)(DAT_0071b3f4 + 4);
    case 0x20:
        return (int)(DAT_0071b408 + 4);
    case 0x40:
        return (int)(DAT_0071b41c + 4);
    case 0x80:
        return (int)(DAT_0071b430 + 4);
    case 0x100:
        return (int)(DAT_0071b444 + 4);
    case 0x200:
        return (int)(DAT_0071b458 + 4);
    default:
        if ((param_1 & 0x1c) != 0) {
            return (int)(DAT_0071b46c + 4);
        }
    }
}
