extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

// The key table the interpolators walk (func_0015F3D0 and its neighbours).
struct Keys {
    unsigned long unknown_00;
    unsigned long count;  // the last key's number
    const void *data;
    unsigned long stride;
    void *neighbours[4];
};

// A key table with its own room, aligned to 32 bytes inside it, and the length of the track.
struct Storage {
    char room[0x40];
    Keys *keys;
    float length;
};

extern unsigned long data_00265150;

// Sets a track up on an array of keys: at least four, 16-byte aligned, with a stride that is a multiple of four
// (E_INVALIDARG otherwise). Returns 0x8000FFFF when the SSE rounding mode is not round-to-nearest.
long __stdcall func_0015F0F0(Storage *track, void *data, unsigned long stride, unsigned long count)
{
    // FAKEMATCH: retail stores the register with one instruction (0x0015F0F1); the built-in _mm_getcsr() goes through
    // a stack temporary.
    __asm stmxcsr data_00265150
    if (data_00265150 & 0x6000)
        return 0x8000FFFF;
    if (data && !(stride & 3) && !((unsigned long)data & 0xf) && count >= 4) {
        track->keys = (Keys *)(((unsigned long)track + 0x1f) & ~0x1f);
        memset(track->keys, 0, sizeof(Keys));
        track->keys->unknown_00 = 0;
        track->keys->count = count - 1;
        track->keys->data = data;
        track->keys->stride = stride;
        track->length = (float)track->keys->count;
        return 0;
    }
    // FAKEMATCH: both returns are the same. The extra use of `data` makes the compiler save esi on entry (0x0015F0F0)
    // and still load `count` only for the last test (0x0015F120).
    if (data)
        return 0x80070057;
    return 0x80070057;
}
