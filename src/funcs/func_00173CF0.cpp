struct ChunkInfo {
    unsigned long unknown_00;
    long size;
    unsigned long unknown_08[3];
};

// The class whose table is at 0x1E3DE4 (RIFF chunk reader, 0x38 bytes).
struct Object_001E3DE4 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual long __stdcall slot6(ChunkInfo *info);
    virtual void __stdcall slot7();
    virtual long __stdcall func_00173CF0(void *argument1, void *argument2);

    char unknown_04[0x10];
    long position;
};

// Slot 8: seeks within the chunk from the start (0), current position (1), or end (2), clamping negative positions
// to 0. Returns E_INVALIDARG for any other origin.
long __stdcall Object_001E3DE4::func_00173CF0(void *argument1, void *argument2)
{
    ChunkInfo info;
    long result = slot6(&info);
    if (result < 0)
        return result;

    long offset = (long)argument1;
    unsigned long origin = (unsigned long)argument2;
    if (origin == 0) {
        position = offset;
        if (position < 0)
            position = 0;
        return 0;
    }
    if (origin == 1) {
        position += offset;
        if (position < 0)
            position = 0;
        return 0;
    } else {
        if (origin == 2) {
            position = offset + info.size;
            if (position < 0)
                position = 0;
            return 0;
        }
        return 0x80070057;
    }
}
