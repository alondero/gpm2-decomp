// MATCH: exact
// Oracle function at virtual address 0x0050ca80.

extern unsigned char *DAT_00638ba8;
void wear_in_tyres();

void fit_new_tyres(int car, int compound, int wear_in)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (DAT_00638ba8[i * 3 + car * 0x606 + 0x517] == 0 || compound == 6) {
            if (compound == 6) {
                i = 7;
            }
            DAT_00638ba8[i * 3 + car * 0x606 + 0x517] = compound;
            DAT_00638ba8[car * 0x606 + 0x511] = i;
            DAT_00638ba8[i * 3 + car * 0x606 + 0x518] = 0;
            DAT_00638ba8[i * 3 + car * 0x606 + 0x519] = 100;
            if (wear_in != 0) {
                wear_in_tyres(car);
            }
            break;
        }
    }
}
