// MATCH: exact
// Oracle function at virtual address 0x004e59b0.

extern unsigned char latest_news;
extern unsigned short DAT_005b7960;
extern unsigned char race_news;
extern unsigned char DAT_0071ac6c;
extern unsigned char DAT_0071ac70;
extern unsigned char DAT_0071ac74;
extern unsigned short _DAT_005b42f0;
extern unsigned short _DAT_005bb140;
extern unsigned short _DAT_005be7b0;
int write_news_story(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4);
unsigned int news_is_new(int param_1, unsigned char param_2);

void add_news(unsigned int param_1, unsigned int param_2, unsigned int param_3)
{
    switch(param_1) {
    case 0:
        DAT_005b7960 = 0;
        _DAT_005bb140 = 0;
        _DAT_005be7b0 = 0;
        _DAT_005b42f0 = 0;
        DAT_0071ac6c = 0;
        DAT_0071ac74 = 0;
        DAT_0071ac70 = 0;
        break;
    case 0x22:
        write_news_story(&race_news, param_1, param_2, param_3);
        break;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        write_news_story(&latest_news, param_1, param_2, param_3);
        break;
    default:
        if (news_is_new(&latest_news, param_1) != 0) {
            write_news_story(&latest_news, param_1, param_2, param_3);
        }
        break;
    }
}
