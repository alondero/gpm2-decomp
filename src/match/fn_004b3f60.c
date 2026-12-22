// MATCH: exact
// Oracle function at virtual address 0x004b3f60.

int play_sound_file();

int play_silence()
{
    return play_sound_file("null.wav", 0);
}
