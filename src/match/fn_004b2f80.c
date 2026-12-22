// MATCH: exact
// Oracle function at virtual address 0x004b2f80.

extern char speech_failed;
extern char speech_file_name[];
extern int speech_header;
extern char speech_wave[];
extern char mixer_wave[];
extern int speech_length;
extern int speech_time;
extern int speech_data_length;
extern char append_speech();
extern int set_speech_path();
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strchr();
extern int strcpy();

char load_speech(int tune, int text, int number)
{
    int local_1;
    int local_3;
    char text_5[252];
    char text_6[228];
    int local_5;
    int text_3;
    int n;
    int local_2;
    unsigned int local_4;
    int this_file;

    strcpy((int)text_5, text);
    strcpy((int)text_6, text);
    local_3 = strchr((int)text_6, 0x21);
    if (local_3 != 0) {
        *(char *)(local_3) = 0;
        text_3 = local_3 + 1;
    }
    set_speech_path((int)text_6);
    this_file = _lopen((int)speech_file_name, 0);
    if (this_file == -1) {
        return 0;
    }
    _hread(this_file, (int)speech_wave, 0x38);
    speech_header = (int)speech_wave;
    speech_data_length = *(int *)(speech_header + 0x2c);
    speech_failed = 0;
    if (speech_data_length > 0x27100 || speech_data_length < 1) {
        speech_failed = 1;
        speech_data_length = *(int *)(speech_header + 0x28);
    }
    speech_length = *(int *)(speech_header + 4);
    if (speech_data_length > 0x27100 || speech_data_length < 1) {
        _lclose(this_file);
        return 0;
    }
    _hread(this_file, (int)(speech_wave + 0x38), speech_data_length);
    _lclose(this_file);
    if (text_3 != 0) {
        local_5 = 0;
        while (local_5 == 0) {
            text = strchr(text_3, 0x21);
            if (text != 0 && *(char *)(text) != 0) {
                strcpy((int)text_6, text_3);
                local_3 = strchr((int)text_6, 0x21);
                if (local_3 != 0) {
                    *(char *)(local_3) = 0;
                }
                text_3 = local_3 + 1;
                set_speech_path((int)text_6);
                if ((char)append_speech(tune, (int)speech_file_name, number) == 0) {
                    return 0;
                }
            }
            else {
                local_5 = 1;
            }
        }
    }
    if (speech_length > 0x27100 || speech_length < 1) {
        return 0;
    }
    local_2 = (int)speech_wave;
    local_2 += 0x38;
    local_1 = (int)mixer_wave;
    for (n = 0; n < speech_length; n++) {
        local_4 = ((&*(unsigned char *)(local_1))[0] + 0) + *(unsigned char *)(local_2);
        *(unsigned int *)&local_4 >>= 1;
        *(char *)(local_2) = (char)local_4;
        local_2++;
        local_1++;
    }
    append_speech(tune, "fade.wav", number);
    speech_time = (unsigned int)((speech_length - 0x38) * 0xa) / 0x2b11;
    return 1;
}
