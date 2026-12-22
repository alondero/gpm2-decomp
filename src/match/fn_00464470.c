// MATCH: exact
// Oracle function at virtual address 0x00464470.

extern unsigned char seller_has_refused;
int rand();

unsigned int team_will_sell_part(void)
{
    int roll;

    roll = (rand() * 10) / 0x7fff;
    if ((roll < 4) || (seller_has_refused == 1)) {
        seller_has_refused = 1;
        return 0;
    }
    else {
        return 1;
    }
}
