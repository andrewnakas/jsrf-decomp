extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
#pragma intrinsic(memset)

// XAPI library code (0x145B26), handed the event at +0x1c.
int __stdcall func_00145B26(void *event);

// The wave format (its block alignment at +0xc).
struct Format {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
};

// The 0x48-byte information the stream's slot 6 fills in (its size and flags first).
struct Information {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[7];
    unsigned long mark_24;
    unsigned long unknown_28[2];
    unsigned long mark_30;
    unsigned long unknown_34[5];
};

// The stream at +0xc.
struct Stream {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(Information *information);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual long __stdcall slot17(Format **format);
    virtual void slot18();
    virtual void slot19();
    virtual long __stdcall slot20(unsigned __int64 *position, int unknown);
};

typedef void(__stdcall *Callback)(Stream *stream, unsigned long events, void *context);

struct Guid;
struct Info;

// The notification block the object keeps at +0x10 (set by slot 6, 0x172AD0): its size, which marks to watch, the
// time mark (scaled by 1000 / rate unless the top bit of the mask is set), the event (mask 2) and the callback
// with its context (mask 4).
struct Block {
    unsigned long size;
    unsigned long mask;
    unsigned long time;
    void *event;
    Callback callback;
    void *context;
};

#pragma pack(push, 4)
// The class whose table is at 0x1E3C80 (0x30 bytes): the stream it watches (+0xc), the block and the position
// seen last time (+0x28).
struct Object_001E3C80 {
    virtual long __stdcall func_00172B50(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00165570();
    virtual long __stdcall func_00172820(void *handle);
    virtual long __stdcall func_00172870();
    virtual long __stdcall func_00172850();
    virtual long __stdcall func_00172AD0(const Block *block);
    virtual long __stdcall func_00172B20(Info *info);

    void *outer;
    long references;
    Stream *stream;
    Block block;
    unsigned __int64 previous;
};
#pragma pack(pop)

// True when the position passed the mark since the previous one: the previous position is before the mark and the
// position is at or after it, or wrapped around below the previous one.
static __forceinline bool crossed(unsigned __int64 previous, unsigned __int64 position, unsigned __int64 mark)
{
    return previous < mark && (position < previous || position >= mark);
}

// Polls the stream's position (slot 20) and sets an event bit for every watched mark it passed since the last
// poll: 0x10 / 0x20 the information's marks at +0x30 / +0x24, 0x40 / 0x80 the same marks moved back by
// rate / (30 * block) whole blocks, 1 the time mark. Then passes the event to 0x145B26 (mask 2) and calls the
// callback (mask 4) with the bits, and keeps the position. 0 when nothing is watched, 0x800401F0 without a stream.
long __stdcall Object_001E3C80::func_00172870()
{
    if (stream) {
        if (block.mask) {
            Information information;
            memset(&information, 0, sizeof(information));
            information.size = sizeof(information);
            information.flags = 0x2808000;
            stream->slot6(&information);
            Format *format;
            stream->slot17(&format);
            unsigned __int64 position;
            long result = stream->slot20(&position, 1);
            if (result >= 0) {
                unsigned long align = format->blockAlign;
                unsigned long rate = format->bytesPerSecond;
                unsigned long early = rate / (align * 30) * align;
                unsigned long events = 0;
                if ((block.mask & 0x10) && crossed(previous, position, information.mark_30))
                    events = 0x10;
                if ((block.mask & 0x20) && crossed(previous, position, information.mark_24))
                    events |= 0x20;
                if ((block.mask & 0x40) && crossed(previous, position, information.mark_30 - early))
                    events |= 0x40;
                if ((block.mask & 0x80) && crossed(previous, position, information.mark_24 - early))
                    events |= 0x80;
                if (block.mask & 1) {
                    unsigned long mark = (block.mask & 0x80000000)
                                             ? block.time
                                             : (unsigned long)((__int64)(block.time * 1000) / rate);
                    if (crossed(previous, position, mark))
                        events |= 1;
                }
                if (events) {
                    if ((block.mask & 2) && block.event)
                        func_00145B26(block.event);
                    if ((block.mask & 4) && block.callback)
                        block.callback(stream, events, block.context);
                }
                previous = position;
            }
            return result;
        }
        return 0;
    }
    return 0x800401F0;
}
