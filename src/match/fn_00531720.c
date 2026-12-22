// MATCH: exact
// Oracle function at virtual address 0x00531720.

int memcpy();

unsigned char *FUN_00531720(unsigned char *param_1, unsigned char *buffer)
{
    *buffer++ = param_1[0x5e];
    *buffer++ = param_1[0x5f];
    *buffer++ = param_1[0x60];
    *buffer++ = param_1[0x61];
    *buffer++ = param_1[0x511];
    *buffer++ = param_1[0x510];
    *buffer++ = param_1[0x16];
    *buffer++ = param_1[0x6e];
    *buffer++ = param_1[0x70];
    *buffer++ = param_1[0x72];
    *buffer++ = param_1[0x64];
    *buffer++ = (*(short *)(param_1 + 0x64) & 0xff00) >> 8;
    *buffer++ = param_1[0x7e];
    *buffer++ = param_1[0x1e];
    *buffer++ = param_1[0x514];
    *buffer++ = param_1[0x5a1];
    memcpy(buffer, param_1 + 0x517, 0x18);
    buffer += 0x18;
    return buffer;
}
