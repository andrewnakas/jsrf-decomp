struct SoundBuffer;
long __stdcall func_0019F1A0(SoundBuffer *);
struct SoundBuffer { long stop() { return func_0019F1A0(this); } };
struct Child {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(unsigned long);
};
struct Object_00174220 {
    struct Node { Node *next, *previous; void *value; };
    struct iterator { Node *node; };
    iterator func_0016E2C0(iterator, iterator) throw();
    char allocator;
    Node *head;
    unsigned int size;
    Node *begin() { return head == 0 ? 0 : head->next; }
    void clear() { iterator first = {begin()}, last = {head}; func_0016E2C0(first, last); }
};
struct Children { char allocator; Child **first, **last, **end; };
struct Object_001E3B90 {
    virtual void slot0();
    char unknown_04[0xc]; SoundBuffer *buffer;
    char unknown_14[0x228]; long level;
    char unknown_240[0xc]; unsigned long pending;
    unsigned long request; char unknown_254[4]; long value; long minimum, maximum;
    char unknown_264[0x20]; unsigned long flags;
    char unknown_288[0x240]; Object_00174220 children;
    Children entries;
    virtual long __stdcall func_0016E3C0(void *);
    // Inlined func_0016B840: retail leaves its success status unset (0x16e4b5/0x16e4c8).
    __forceinline long position(long *output) {
        long result;
        if (buffer) {
            long scaled;
            if (level <= minimum) scaled = 0;
            else if (level >= maximum) scaled = 10000;
            else scaled = (level - minimum) * 10000 / (maximum - minimum);
            if (output) *output = scaled;
        } else result = 0x800401f0;
        return result;
    }
};

// Stops the sound buffer, optionally propagating the request and releasing queued children.
long __stdcall Object_001E3B90::func_0016E3C0(void *argument)
{
    if (buffer) {
        unsigned long mode = (unsigned long)argument;
        if (mode & 0x80000000) { request = mode; return 0; }
        if (mode & 2) {
            for (Object_00174220::Node *at = children.begin(); at != children.head; at = at->next)
                ((Child *)at->value)->slot11(mode & ~2);
            for (Child **entry = entries.first; entry != entries.last; ++entry)
                (*entry)->slot11(mode & ~2);
        }
        if (mode & 1) {
            pending &= ~4;
            request = mode;
            return position(&value);
        }
        if (mode & 2) {
            for (Object_00174220::Node *at = children.begin(); at != children.head; at = at->next) {
                if (at->value) {
                    ((Child *)at->value)->slot2();
                    at->value = 0;
                }
            }
            children.clear();
        }
        request = 0;
        long result = buffer->stop();
        if (result >= 0) { unsigned long state = flags; state &= ~1; flags = state; }
        else request = 0x80000000;
        return result;
    }
    return 0x800401f0;
}
