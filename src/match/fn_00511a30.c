// MATCH: exact
extern unsigned char DAT_006789d0[];
extern unsigned char driver_message_shown[];
extern unsigned char DAT_00645e10[];
extern unsigned char driver_message_first[];
extern unsigned char DAT_00651b20[];
extern unsigned char driver_message_next[];
extern unsigned char race_message_texts[][151];
extern short race_message_shown;

void clear_driver_messages()
{
    int i;
    int j;

    for (i = 0; i < 39; i++) {
        DAT_006789d0[i] = 0;
        driver_message_shown[i] = 0;
        DAT_00645e10[i] = 0;
        driver_message_first[i] = 0;
        DAT_00651b20[i] = 0;
        driver_message_next[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 151; j++) {
            race_message_texts[i][j] = 0;
        }
    }
    race_message_shown = 9;
}
