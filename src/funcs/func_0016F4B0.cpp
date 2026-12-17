struct Guid;
struct SoundBuffer;

// The library's buffer calls 0x19F1B8 (set the loop region), 0x19F17C (play) and 0x19F214 (set the position).
long __stdcall func_0019F1B8(SoundBuffer *buffer, unsigned long start, unsigned long length);
long __stdcall func_0019F17C(SoundBuffer *buffer, unsigned long reserved1, unsigned long reserved2, unsigned long flags);
long __stdcall func_0019F214(SoundBuffer *buffer, unsigned long position);

// The sound buffer, called through inline wrappers of the library's functions.
struct SoundBuffer {
    long setLoopRegion(unsigned long start, unsigned long length)
    {
        return func_0019F1B8(this, start, length);
    }
    long play(unsigned long reserved1, unsigned long reserved2, unsigned long flags)
    {
        return func_0019F17C(this, reserved1, reserved2, flags);
    }
    long rewind(unsigned long position)
    {
        return func_0019F214(this, position);
    }
};

// A list of 4-byte values: the one at +0x4c8.
struct PointerList {
    struct Node;

    void func_0016EEB0(void *const &value);

    char allocator;
    Node *head;
    unsigned int size;
};

struct Object_001E3B90;

// The std::vector of the voices (clones of the object) at +0x4d4.
struct VoiceList {
    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }

    char allocator;
    Object_001E3B90 **first;
    Object_001E3B90 **last;
    Object_001E3B90 **end;
};

// The sound buffer class whose table is at 0x1E3B90.
struct Object_001E3B90 {
    virtual long __stdcall func_00170170(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_0016FCE0();
    virtual long __stdcall func_0016FAD0(void *argument);
    virtual long __stdcall func_0016B810(void *caps);
    virtual long __stdcall func_0016F390(void *argument);
    virtual long __stdcall func_0016BAE0(void *argument);
    virtual long __stdcall func_0016D300(void *argument);
    virtual long __stdcall func_0016CFF0();
    virtual long __stdcall func_0016B7B0(unsigned long *value);
    virtual long __stdcall func_0016F4B0(unsigned long flags);
    virtual long __stdcall func_0016E3C0(void *argument);
    virtual long __stdcall func_0016C310(void *argument1, void *argument2);
    virtual long __stdcall func_0016C580(unsigned long value1, unsigned long value2);
    virtual long __stdcall func_0016F8F0();
    virtual long __stdcall func_0016E5E0();
    virtual long __stdcall func_0016B8D0(const void *format);
    virtual long __stdcall func_0016B960(int *value);
    virtual long __stdcall func_001504B0(unsigned long value);
    virtual long __stdcall func_0016E040(void *argument);
    virtual long __stdcall func_0016C440(unsigned __int64 *position, unsigned long flags);

    long __stdcall func_0016B840(long *position);

    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0x10];
    unsigned long length;
    char unknown_28[0x224];
    unsigned long mode;
    unsigned long unknown_250;
    unsigned long unknown_254;
    long unknown_258;
    char unknown_25c[0xc];
    unsigned long unknown_268;
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned long unknown_274;
    unsigned long start;
    char unknown_27c[8];
    unsigned long state;
    char unknown_288[0x238];
    unsigned long defaultFlags;
    unsigned long unknown_4c4;
    PointerList clones;
    VoiceList voices;
};

// Slot 10, play: flag 0x20 adds the default flags; flag 0x10 plays on a free voice instead (one not playing, or with
// 0x80 the one furthest on, or a new clone kept in the list at +0x4c8). Otherwise records the flags, resets, sets
// the loop region (flag 0x40 with no loop index: the stored one, else the whole buffer), plays, and with flag 1
// moves to the start; flag 4 also runs 0x16B840.
long __stdcall Object_001E3B90::func_0016F4B0(unsigned long flags)
{
    long result = 0;
    if (buffer) {
        if (flags & 0x20)
            flags = (defaultFlags | flags) & ~0x20;
        if ((flags & 0x10) && (!(flags & 0x80) || voices.size() != 0)) {
            Object_001E3B90 *voice = 0;
            for (Object_001E3B90 **at = voices.first; at != voices.last; at++) {
                unsigned long status;
                if ((*at)->func_0016B7B0(&status) >= 0 && !(status & 1)) {
                    voice = *at;
                    break;
                }
            }
            if (voice)
                result = voice->func_0016F4B0((flags & ~0x10) | 1);
            else if (flags & 0x80) {
                unsigned __int64 position;
                result = func_0016C440(&position, 1);
                if (result >= 0) {
                    voice = this;
                    for (Object_001E3B90 **at = voices.first; at != voices.last; at++) {
                        unsigned __int64 other;
                        if ((*at)->func_0016C440(&other, 1) >= 0 && other >= position)
                            voice = *at;
                    }
                    result = voice->func_0016F4B0((flags & ~0x10) | 1);
                }
            } else {
                result = func_0016F390(&voice);
                if (result >= 0) {
                    result = voice->func_0016F4B0(flags & ~0x10);
                    if (result >= 0) {
                        voice->func_00177FE0();
                        clones.func_0016EEB0(reinterpret_cast<void *const &>(voice));
                    }
                    if (voice)
                        voice->func_0016FCE0();
                }
            }
        } else {
            mode = flags;
            if (!(flags & 0x80000000)) {
                if (flags & 1)
                    func_0016C310(0, 0);
                else
                    func_0016C310(0, (void *)1);
                if ((flags & 0x40) && unknown_268 == 0xFFFFFFFF)
                    buffer->setLoopRegion(loopStart, loopEnd - loopStart);
                else
                    buffer->setLoopRegion(0, length);
                result = buffer->play(0, 0, 1);
                if (flags & 1)
                    result = buffer->rewind(start);
                if (result >= 0) {
                    if (flags & 0x40)
                        state = 0xd;
                    else if (flags & 2)
                        state = 5;
                    else
                        state = 1;
                    if (flags & 4) {
                        if (unknown_258)
                            unknown_250 &= ~1;
                        result = func_0016B840(&unknown_258);
                    }
                }
            }
        }
    } else
        result = 0x800401F0;
    return result;
}
