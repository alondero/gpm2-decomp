// MATCH: exact
// Oracle function at virtual address 0x00531720. Workflow: docs/MATCHING.md

int memcpy();

unsigned char *FUN_00531720(unsigned char *param_1, unsigned char *param_2)
{
    *param_2++ = param_1[0x5e];
    *param_2++ = param_1[0x5f];
    *param_2++ = param_1[0x60];
    *param_2++ = param_1[0x61];
    *param_2++ = param_1[0x511];
    *param_2++ = param_1[0x510];
    *param_2++ = param_1[0x16];
    *param_2++ = param_1[0x6e];
    *param_2++ = param_1[0x70];
    *param_2++ = param_1[0x72];
    *param_2++ = param_1[0x64];
    *param_2++ = (*(short *)(param_1 + 0x64) & 0xff00) >> 8;
    *param_2++ = param_1[0x7e];
    *param_2++ = param_1[0x1e];
    *param_2++ = param_1[0x514];
    *param_2++ = param_1[0x5a1];
    memcpy(param_2, param_1 + 0x517, 0x18);
    param_2 += 0x18;
    return param_2;
}
