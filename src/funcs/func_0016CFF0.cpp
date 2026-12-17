extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Guid;
struct Caps;
// The wave format at +0x248 (WAVEFORMATEX): +0xc is the block size.
struct Format {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short blockAlign;
};

// The controlling object of an aggregate.
struct Unknown {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// The DirectSound object at +0xc and its release (0x19E4DC); the stream at +0x298 of the description and its release
// (0x19E50D, through the interface 0x1c bytes into the object).
struct Sound;
struct Stream;
struct SoundBuffer;
unsigned long __stdcall func_0019E4DC(Sound *sound);
unsigned long __stdcall func_0019E50D(Stream *stream);
long __stdcall func_0019F1A0(SoundBuffer *buffer);
long __stdcall func_0019F1F4(SoundBuffer *buffer, unsigned long *play, unsigned long *write);
long __stdcall func_0019F214(SoundBuffer *buffer, unsigned long position);
long __stdcall func_0019F17C(SoundBuffer *buffer, unsigned long reserved, unsigned long priority, unsigned long flags);
long __stdcall func_0019FE28(void *sound);
struct SoundBuffer {
    long Position(unsigned long *play, unsigned long *write)
    {
        return func_0019F1F4(this, play, write);
    }
    long Play(unsigned long reserved, unsigned long priority, unsigned long flags)
    {
        return func_0019F17C(this, reserved, priority, flags);
    }
    long Stop()
    {
        return func_0019F1A0(this);
    }
    long Seek(unsigned long position)
    {
        return func_0019F214(this, position);
    }
};

// The system library's process heap and heap free.
void *__stdcall func_0014A838();
int __stdcall func_0014A821(void *heap, unsigned long flags, void *memory);

struct Playing;

// A list whose nodes are 0xc bytes: the next and previous links and an object.
struct Object_00174220 {
    struct Node {
        Node *next;
        Node *previous;
        Playing *value;
    };

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
        Playing *&operator*() const
        {
            return node->value;
        }
        iterator &operator++()
        {
            node = node->next;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            return node != other.node;
        }
    };

    iterator begin()
    {
        return iterator(head == 0 ? 0 : head->next);
    }
    iterator end()
    {
        return iterator(head);
    }
    // Erases every node.
    void clear()
    {
        func_0016E2C0(iterator(head == 0 ? 0 : head->next), iterator(head));
    }
    // Erases the node at `where` and returns the next one.
    iterator erase(iterator where)
    {
        Node *node = where.node;
        ++where;
        if (node != head) {
            node->previous->next = node->next;
            node->next->previous = node->previous;
            operator delete(node);
            --size;
        }
        return where;
    }

    iterator func_0016E2C0(iterator first, iterator last) throw();

    char allocator;
    Node *head;
    unsigned int size;
};

// A list whose nodes are 0x10 bytes: the next and previous links and an 8-byte value. Its erase (0x16E2C0) is the
// same function as that of the list with 0xc-byte nodes.
struct Object_0016E310 {
    struct Node {
        Node *next;
        Node *previous;
        int value[2];
    };

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
    };

    // Erases every node.
    void clear()
    {
        func_0016E2C0(iterator(head == 0 ? 0 : head->next), iterator(head));
    }

    iterator func_0016E2C0(iterator first, iterator last) throw();

    char allocator;
    Node *head;
    unsigned int size;
};

// The objects the std::vector at +0x4d4 points at.
struct Voice : Unknown {
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall slot8();
};

// The streams in the list at +0x4c8: slot 8 services one, slot 9 reads its status (bit 0: playing).
struct Playing : Unknown {
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9(unsigned long *status);
};

// The object at +0x960.
struct Pump {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4();
};

// The std::vector of pointers at +0x4d4.
struct VoiceList {
    // Frees the block and leaves the vector empty.
    void tidy()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }

    char allocator;
    Voice **first;
    Voice **last;
    Voice **end;
};

// The entries of the std::vector at +0x4e4 (0x254 bytes each).
struct Item {
    char unknown[0x254];
};

// A std::vector of them.
struct ItemList {
    // Frees the block and leaves the vector empty.
    void tidy()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }

    char allocator;
    Item *first;
    Item *last;
    Item *end;
};

// A vector of three floats.
struct Vector3 {
    float x;
    float y;
    float z;
};

// The listener's 3D parameters (0x40 bytes; the layout of DirectSound's DS3DLISTENER).
struct Listener3D {
    unsigned long size;
    Vector3 position;
    Vector3 velocity;
    Vector3 front;
    Vector3 top;
    float distanceFactor;
    float rolloffFactor;
    float dopplerFactor;
};

// The buffer's 3D parameters (0x4c bytes; the layout of DirectSound's DS3DBUFFER and three factors).
struct Buffer3D {
    unsigned long size;
    Vector3 position;
    Vector3 velocity;
    unsigned long insideConeAngle;
    unsigned long outsideConeAngle;
    Vector3 coneOrientation;
    long coneOutsideVolume;
    float minDistance;
    float maxDistance;
    unsigned long mode;
    float distanceFactor;
    float rolloffFactor;
    float dopplerFactor;
};

// The listener's reverb (0x30 bytes; the layout of the I3DL2 listener properties).
struct Reverb {
    long room;
    long roomHF;
    float roomRolloffFactor;
    float decayTime;
    float decayHFRatio;
    long reflections;
    float reflectionsDelay;
    long reverb;
    float reverbDelay;
    float diffusion;
    float density;
    float hfReference;
};

// The buffer's reverb send (0x24 bytes; the layout of the I3DL2 buffer properties).
struct BufferReverb {
    long direct;
    long directHF;
    long room;
    long roomHF;
    float roomRolloffFactor;
    long obstruction;
    float obstructionLFRatio;
    long occlusion;
    float occlusionLFRatio;
};

// The description at +0x28c (0x23c bytes): +4 is the flags; with flag 0x2000 the object holds the stream at +0xc and
// with flag 0x8000 the object at +0x10.
struct Description {
    unsigned long unknown_00;
    unsigned long flags;
    unsigned long unknown_08;
    Stream *stream;
    Unknown *object;
    char unknown_14[0x228];
};

// The state at +0x50c (0x354 bytes); +0x10 points at the 0x100 bytes after it.
struct State {
    char unknown_00[0xc];
    unsigned long unknown_0c;
    unsigned char *data;
    char unknown_14[0x340];
};

// The class whose table is at 0x1E3B90 (0x970 bytes, 30 slots; the destructor is the last). MGameSound8's 0x1695A0
// creates it, or 0x1E3C08's class with flag 0x10; the two share QueryInterface and Release.
struct Object_001E3B90 {
    virtual long __stdcall func_00170170(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_0016FCE0();
    virtual long __stdcall func_0016FAD0(void *argument);
    virtual long __stdcall func_0016B810(Caps *caps);
    virtual long __stdcall func_0016F390(void *argument);
    virtual long __stdcall func_0016BAE0(void *argument);
    virtual long __stdcall func_0016D300(void *argument);
    virtual long __stdcall func_0016CFF0();
    virtual long __stdcall func_0016B7B0(unsigned long *value);
    virtual long __stdcall func_0016F4B0(void *argument);
    virtual long __stdcall func_0016E3C0(unsigned long flags);
    virtual long __stdcall func_0016C310(void *argument1, void *argument2);
    virtual long __stdcall func_0016C580(unsigned long value1, unsigned long value2);
    virtual long __stdcall func_0016F8F0();
    virtual long __stdcall func_0016E5E0();
    virtual long __stdcall func_0016B8D0(const Format *format);
    virtual long __stdcall func_0016B960(int *value);
    virtual long __stdcall func_001504B0(unsigned long value);
    virtual long __stdcall func_0016E040(void *argument);
    virtual long __stdcall func_0016C440(unsigned __int64 *position, unsigned long flags);
    virtual long __stdcall func_0016FBF0(void *argument);
    virtual long __stdcall func_0016F760(void *argument1, void *argument2);
    virtual long __stdcall func_0016E130(unsigned long flags);
    virtual long __stdcall func_0016B990(int *value);
    virtual long __stdcall func_0016C5D0(unsigned int index);
    virtual long __stdcall func_0016B9B0(void *argument);
    virtual long __stdcall func_0016B9D0(void *argument);
    virtual long __stdcall func_0016B9F0(unsigned __int64 *value, unsigned long flags);

    Unknown *outer;
    long references;
    Sound *sound;
    SoundBuffer *buffer;
    Sound *unknown_14;
    Stream *unknown_18;
    unsigned long unknown_1c[6];
    unsigned long unknown_34[0x12];
    unsigned long unknown_7c[0x38];
    Listener3D listener;
    Buffer3D buffer3D;
    Reverb reverb;
    BufferReverb bufferReverb;
    unsigned long unknown_23c;
    unsigned long unknown_240;
    unsigned long unknown_244;
    Format *format;
    unsigned long unknown_24c;
    unsigned long unknown_250;
    unsigned long unknown_254;
    long unknown_258;
    long unknown_25c;
    unsigned long unknown_260;
    long unknown_264;
    unsigned long unknown_268;
    unsigned long unknown_26c;
    unsigned long unknown_270;
    unsigned long unknown_274;
    unsigned long unknown_278;
    unsigned long unknown_27c;
    unsigned long unknown_280;
    unsigned long unknown_284;
    unsigned long unknown_288;
    Description description;
    Object_00174220 list1;
    VoiceList voices;
    ItemList items;
    unsigned long unknown_4f4;
    Object_0016E310 list2;
    unsigned long unknown_504;
    unsigned long unknown_508;
    State state;
    unsigned char data[0x100];
    Pump *unknown_960;
    void *unknown_964;
    unsigned long unknown_968;
    unsigned long unknown_96c;

    long __stdcall func_0016B720();
    long __stdcall func_0016C4F0(long position);
};

// Slot 8, the service pass: after the update 0x16B720 it ramps the volume (+0x258 by +0x264) down for a pending stop
// (+0x250 bit 0, slot 11) or pause (+0x254 bit 4, slot 23) and up while fading in (+0x24c bit 2) inside the window
// +0x278..+0x27c; unless +0x284 bit 3 is set it checks the play cursor against the loop window and, past its end,
// stops (slot 11 / slot 23) or rewinds to +0x26c for another of the +0x268 loops. Then it lets go of the finished
// streams in the list at +0x4c8 and services the voices.
long __stdcall Object_001E3B90::func_0016CFF0()
{
    long result = func_0016B720();
    if (result >= 0 && buffer && (unknown_284 & 1) && !(unknown_24c & 0x80000000))
    {
        unsigned long play;
        if (unknown_250 & 1)
        {
            long volume = unknown_258 - unknown_264;
            if (volume > 0)
            {
                unknown_258 = volume;
                result = func_0016C4F0(volume);
            }
            else
                result = func_0016E3C0(unknown_250 & ~1);
        }
        else if (unknown_254 & 0x10)
        {
            long volume = unknown_258 - unknown_264;
            if (volume > 0)
            {
                unknown_258 = volume;
                result = func_0016C4F0(volume);
            }
            else
            {
                func_0016E130(unknown_254 & ~0x10);
                unknown_24c |= 4;
            }
        }
        else if (unknown_24c & 4)
        {
            buffer->Position(&play, 0);
            if (play >= unknown_278 && play < unknown_27c)
            {
                if (unknown_264 + unknown_258 >= 10000)
                {
                    unknown_258 = 10000;
                    unknown_24c &= ~4;
                }
                else
                    unknown_258 += unknown_264;
                result = func_0016C4F0(unknown_258);
            }
        }
        if (!(unknown_284 & 8))
        {
            result = buffer->Position(&play, 0);
            if (result >= 0)
            {
                int wrapped = 0;
                if (unknown_960)
                    unknown_960->slot4();
                unsigned long looping = unknown_284 & 4;
                if (looping)
                {
                    if (play < unknown_288 || play >= unknown_270 || play >= unknown_27c)
                    {
                        wrapped = 1;
                        play = unknown_270;
                    }
                }
                else if (play < unknown_288 || play >= unknown_27c)
                {
                    wrapped = 1;
                    play = unknown_27c;
                }
                unknown_288 = play;
                if (wrapped)
                {
                    if (list2.size)
                        func_0016E130(0);
                    else if (looping)
                    {
                        if (unknown_268 == 0xffffffff || ++unknown_274 < unknown_268)
                        {
                            buffer->Stop();
                            unsigned long blockAlign = format->blockAlign;
                            result = buffer->Seek(unknown_26c / blockAlign * blockAlign);
                            if (result >= 0)
                                result = buffer->Play(0, 0, 1);
                            unknown_288 = unknown_26c;
                        }
                        else
                            func_0016E3C0(0);
                    }
                    else
                        func_0016E3C0(0);
                }
            }
        }
    }
    if (list1.size)
    {
        for (Object_00174220::iterator it = list1.begin(); it != list1.end();)
        {
            Playing *object = *it;
            if (object)
            {
                unsigned long status;
                object->slot8();
                if (object->slot9(&status) >= 0 && ((status & 0x80000000) || (status & 1)))
                {
                    ++it;
                    continue;
                }
                if (*it)
                {
                    (*it)->slot2();
                    *it = 0;
                }
                it = list1.erase(it);
                continue;
            }
            it = list1.erase(it);
        }
    }
    for (Voice **voice = voices.first; voice != voices.last; ++voice)
        (*voice)->slot8();
    return result;
}
