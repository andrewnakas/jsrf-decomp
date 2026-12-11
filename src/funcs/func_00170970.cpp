struct Guid;

// The sound buffer's play position (0x19F1F4), called through an inline wrapper.
struct SoundBuffer;
long __stdcall func_0019F1F4(SoundBuffer *buffer, unsigned long *play, unsigned long *write);

struct SoundBuffer {
    long position(unsigned long *play, unsigned long *write)
    {
        return func_0019F1F4(this, play, write);
    }
};

// A sound format: +8 is the bytes per second.
struct Format {
    unsigned short unknown_00[4];
    unsigned long bytesPerSecond;
};

// One of the two blocks the streaming buffer is split in (0x18 bytes): the stream position it holds.
#pragma pack(push, 4)
struct Block {
    __int64 start;
    unsigned long unknown_08[4];
};
#pragma pack(pop)

// The streaming sound class whose table is at 0x1E3C08.
struct Object_001E3C08 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11(); virtual void slot12();
    virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19();
    virtual long __stdcall func_00170970(void *argument1, void *argument2);

    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0xe0];
    Format *format;
    char unknown_f8[0x28];
    unsigned long blockSize;
    char unknown_124[8];
    void *stream;
    char unknown_130[0x258];
    Block blocks[2];
};

// Slot 20: the stream position being played: the start of the block the sound buffer plays from plus the
// play position inside it, in bytes for flag 1, otherwise in milliseconds by the bytes per second of the format.
// 0x80070057 (invalid argument) for a null pointer, 0x800401F0 (not initialised) without the stream.
// Without a sound buffer the result is never assigned: retail returns the zeroed play position from the stack
// slot the compiler gave both (`mov ebp, [esp + 0x14]`).
long __stdcall Object_001E3C08::func_00170970(void *argument1, void *argument2)
{
    long result;
    if (stream)
    {
        unsigned __int64 *position = (unsigned __int64 *)argument1;
        if (position)
        {
            unsigned long block = 0;
            unsigned long play = 0;
            if (buffer)
            {
                result = buffer->position(&play, 0);
                if (result >= 0)
                {
                    block = play / blockSize;
                    play = play % blockSize;
                }
            }
            if ((unsigned long)argument2 & 1)
                *position = blocks[block].start + play;
            else
                *position = (blocks[block].start + play) * 1000 / format->bytesPerSecond;
        }
        else
            result = 0x80070057;
    }
    else
        result = 0x800401F0;
    return result;
}
