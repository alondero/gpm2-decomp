// MATCH: exact
typedef struct {
    char pad_0000[0x0511];
    unsigned char byte_0511;
    char pad_0512[0x0005];
    unsigned char byte_0517;
    unsigned char byte_0518;
    unsigned char byte_0519;
    char pad_051a[0x00ec];
} Car4870a0;

extern Car4870a0 *DAT_00638ba8;
int compound_for_weather();

void fit_weather_tyres(int car)
{
    DAT_00638ba8[car].byte_0517 = compound_for_weather();
    DAT_00638ba8[car].byte_0519 = 100;
    DAT_00638ba8[car].byte_0518 = 0;
    DAT_00638ba8[car].byte_0511 = 0;
}
