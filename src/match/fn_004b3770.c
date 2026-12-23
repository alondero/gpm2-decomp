// MATCH: exact
// Oracle function at virtual address 0x004b3770.

#define WIN32_LEAN_AND_MEAN
#define mciGetErrorStringA mciGetErrorStringA_hidden
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
typedef DWORD MCIERROR;
typedef unsigned long DWORD_PTR;
#undef mciGetErrorStringA
#undef mciSendCommandA

extern unsigned int sound_result;
extern unsigned int sound_is_playing;
extern unsigned short music_device;
int stop_wave(void);
int __stdcall mciGetErrorStringA(int, int, int);
int __stdcall mciSendCommandA(int, int, int, int);

MCIERROR play_with_mci(int flags, unsigned int handle, unsigned int file_name)
{
    struct frame {
        unsigned char open_parameters [4];
        int device;
        char *device_type;
        unsigned int file_name;
        unsigned int gap_dc;
        unsigned int handle;
        unsigned int sound_result;
        unsigned int gap_d0;
        CHAR error_text [199];
        unsigned char pad_5;
        MCIERROR result;
    } f;

    Sleep(3);
    stop_wave();
    if (music_device == 0) {
        f.device_type = "waveaudio";
        f.file_name = file_name;
        f.result = mciSendCommandA(0, 0x803, 0x2200, (DWORD_PTR)f.open_parameters);
        if (f.result != 0) {
            mciGetErrorStringA(f.result, f.error_text, 200);
            return f.result;
        }
        else {
            music_device = f.device;
        }
    }
    f.handle = handle;
    if ((flags & 1) != 0) {
        f.sound_result = sound_result;
    }
    else {
        f.sound_result = 0;
    }
    Sleep(3);
    f.result = mciSendCommandA((unsigned int)music_device, 0x806, 1, (DWORD_PTR)&f.handle);
    if (f.result != 0) {
        sound_is_playing = 0;
        mciGetErrorStringA(f.result, f.error_text, 200);
        return f.result;
    }
    else {
        sound_is_playing = 1;
    }
    Sleep(3);
    return 0;
}
