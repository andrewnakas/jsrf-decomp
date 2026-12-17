struct Guid;
struct SoundBuffer;

// The library's buffer calls: 0x19F1D8 (status), 0x19F1F4 (play and write positions), 0x19F17C (play).
long __stdcall func_0019F1D8(SoundBuffer *buffer, unsigned long *status);
long __stdcall func_0019F1F4(SoundBuffer *buffer, unsigned long *play, unsigned long *write);
long __stdcall func_0019F17C(SoundBuffer *buffer, unsigned long reserved1, unsigned long reserved2, unsigned long flags);
struct SoundBuffer {
    long Status(unsigned long *status)
    {
        return func_0019F1D8(this, status);
    }
    long Position(unsigned long *play, unsigned long *write)
    {
        return func_0019F1F4(this, play, write);
    }
    long Play(unsigned long reserved, unsigned long priority, unsigned long flags)
    {
        return func_0019F17C(this, reserved, priority, flags);
    }
};

// The stream the buffer is filled from (+0x12c).
struct Stream {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual long __stdcall slot14(unsigned long *status);
    virtual void slot15();
    virtual long __stdcall slot16();
};

// The object notified after every update (+0x838).
struct Listener {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4();
};

// One of the two halves of the buffer (0x18 bytes at +0x388): +0x10 is cleared once it has been played, +0x14 is
// the stream that filled it.
struct Block {
    unsigned long unknown_00[4];
    unsigned long filled;
    Stream *stream;
};

// The streaming sound class whose table is at 0x1E3C08.
struct Object_001E3C08 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall func_00171B50();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(unsigned long flags);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual long __stdcall slot23(unsigned long flags);

    long __stdcall func_0016FD10();
    long __stdcall func_00170890(long position);
    long __stdcall func_00170A50();
    long __stdcall func_00171A20(unsigned long value);

    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0xe4];
    unsigned long fadeFlags;
    unsigned long stopFlags;
    unsigned long pauseFlags;
    long fade;
    char unknown_108[8];
    long fadeStep;
    char unknown_114[0xc];
    unsigned long blockSize;
    char unknown_124[8];
    Stream *stream;
    char unknown_130[0x240];
    unsigned long lastPosition;
    char unknown_374[0xc];
    unsigned long caps;
    char unknown_384[4];
    Block blocks[2];
    char unknown_3b8[0x480];
    Listener *listener;
};

// The update: applies pending settings (0x16FD10), then while playing steps a fade out (stop or pause at the end)
// or a fade in, refills from the stream (0x170A50, flagging a failure with caps bit 0x40), restarts a stopped
// buffer, notifies the listener, and once the play position moves on to the other half marks that half played
// and fills the next one (0x171A20).
long __stdcall Object_001E3C08::func_00171B50()
{
    long result = func_0016FD10();
    if (result >= 0 && buffer && caps)
    {
        unsigned long status;
        unsigned long position;
        buffer->Status(&status);
        buffer->Position(&position, 0);
        if (status & 1)
        {
            if (stopFlags & 1)
            {
                long next = fade - fadeStep;
                if (next > 0)
                {
                    fade = next;
                    func_00170890(next);
                }
                else
                    slot11(stopFlags & ~1);
            }
            else if (pauseFlags & 0x10)
            {
                long next = fade - fadeStep;
                if (next > 0)
                {
                    fade = next;
                    func_00170890(next);
                }
                else
                {
                    slot23(pauseFlags & ~0x10);
                    fadeFlags |= 4;
                }
            }
            else if (fadeFlags & 4)
            {
                if (blocks[position / blockSize & 1].stream == stream)
                {
                    if (fade + fadeStep >= 10000) {
                        fade = 10000;
                        fadeFlags &= ~4;
                    } else {
                        fade += fadeStep;
                    }
                    func_00170890(fade);
                }
            }
        }
        result = stream->slot16();
        if (result == 0)
        {
            result = func_00170A50();
            if (result >= 0)
            {
                if (caps & 0x40)
                    caps &= ~0x40;
                if (caps & 0x20)
                {
                    caps &= ~0x20;
                    slot11(0);
                }
                else if ((caps & 1) && !(caps & 4) && !(status & 1))
                {
                    result = buffer->Play(0, 0, 1);
                    if (result >= 0)
                        result = func_00171A20(position / blockSize - 1 & 1);
                }
            }
            else
                caps |= 0x40;
        }
        if (listener)
            listener->slot4();
        if (result >= 0 && !(caps & 4) && (status & 1))
        {
            long wait;
            if (lastPosition / blockSize != position / blockSize)
                wait = 0;
            else
                wait = 0x102;
            lastPosition = position;
            if (wait == 0 && (caps & 1))
            {
                if (caps & 0x10)
                    slot11(0);
                else
                {
                    unsigned long streamStatus;
                    stream->slot14(&streamStatus);
                    if (streamStatus & 1)
                        caps |= 0x10;
                    blocks[position / blockSize].filled = 0;
                    result = func_00171A20(position / blockSize - 1 & 1);
                }
            }
        }
    }
    return result;
}
