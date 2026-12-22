// MATCH: exact
// Oracle function at virtual address 0x005315d0.

int memcpy();

unsigned char *read_car_setup_bytes(unsigned char *car, unsigned char *buffer)
{
    car[0x5e] = *buffer; buffer++;
    car[0x5f] = *buffer; buffer++;
    car[0x60] = *buffer; buffer++;
    car[0x61] = *buffer; buffer++;
    car[0x511] = *buffer; buffer++;
    car[0x510] = *buffer; buffer++;
    car[0x16] = *buffer; buffer++;
    *(short *)(car + 0x6e) = *(signed char *)buffer; buffer++;
    *(short *)(car + 0x70) = *(signed char *)buffer; buffer++;
    *(short *)(car + 0x72) = *(signed char *)buffer; buffer++;
    *(short *)(car + 0x64) = *buffer; buffer++;
    *(short *)(car + 0x64) = (*buffer << 8) + *(short *)(car + 0x64); buffer++;
    car[0x7e] = *buffer; buffer++;
    *(short *)(car + 0x1e) = *buffer; buffer++;
    car[0x514] = *buffer; buffer++;
    car[0x5a1] = *buffer; buffer++;
    memcpy(car + 0x517, buffer, 0x18);
    buffer += 0x18;
    return buffer;
}
