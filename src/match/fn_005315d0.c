// MATCH: exact
// Oracle function at virtual address 0x005315d0.

int memcpy();

unsigned char *FUN_005315d0(unsigned char *param_1, unsigned char *buffer)
{
    param_1[0x5e] = *buffer; buffer++;
    param_1[0x5f] = *buffer; buffer++;
    param_1[0x60] = *buffer; buffer++;
    param_1[0x61] = *buffer; buffer++;
    param_1[0x511] = *buffer; buffer++;
    param_1[0x510] = *buffer; buffer++;
    param_1[0x16] = *buffer; buffer++;
    *(short *)(param_1 + 0x6e) = *(signed char *)buffer; buffer++;
    *(short *)(param_1 + 0x70) = *(signed char *)buffer; buffer++;
    *(short *)(param_1 + 0x72) = *(signed char *)buffer; buffer++;
    *(short *)(param_1 + 0x64) = *buffer; buffer++;
    *(short *)(param_1 + 0x64) = (*buffer << 8) + *(short *)(param_1 + 0x64); buffer++;
    param_1[0x7e] = *buffer; buffer++;
    *(short *)(param_1 + 0x1e) = *buffer; buffer++;
    param_1[0x514] = *buffer; buffer++;
    param_1[0x5a1] = *buffer; buffer++;
    memcpy(param_1 + 0x517, buffer, 0x18);
    buffer += 0x18;
    return buffer;
}
