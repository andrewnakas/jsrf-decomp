extern "C" unsigned int __cdecl strlen(const char *text);

struct String {
    int func_00179AE0(unsigned int position, unsigned int count, const char *other, unsigned int otherCount) const;
    int compare(const char *other) const
    {
        return func_00179AE0(0, size, other, strlen(other));
    }

    char allocator;
    union {
        char buffer[16];
        char *pointer;
    } text;
    unsigned int size;
    unsigned int reserved;
};

struct Listener {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();

    char unknown_04[0x1c];
    String name;
};

struct ListenerList {
    unsigned int size() const
    {
        return first ? (unsigned int)(last - first) : 0;
    }

    char allocator;
    Listener **first;
    Listener **last;
    Listener **end;
};

struct Object_001E4130 {
    virtual void slot0();
    virtual long __stdcall func_00179C70(void *argument1, void *argument2, void *argument3);

    char unknown_04[8];
    void *event;
    ListenerList listeners;
};

// Finds the nth listener matching the given name, or the nth listener overall when name is null.
long __stdcall Object_001E4130::func_00179C70(void *argument1, void *argument2, void *argument3)
{
    long result;
    if (event) {
        if ((unsigned int)argument2 < listeners.size() && argument3) {
            if (argument1) {
                *(Listener **)argument3 = 0;
                unsigned int count = 0;
                result = 0x80004005;
                for (Listener **at = listeners.first; at != listeners.last; ++at) {
                    Listener *listener = *at;
                    if (listener && listener->name.compare((const char *)argument1) == 0) {
                        if (count == (unsigned int)argument2) {
                            listener->slot1();
                            *(Listener **)argument3 = listener;
                            result = 0;
                            break;
                        }
                        ++count;
                    }
                }
            } else {
                Listener *listener = listeners.first[(unsigned int)argument2];
                if (listener) {
                    listener->slot1();
                    *(Listener **)argument3 = listener;
                    result = 0;
                } else {
                    *(Listener **)argument3 = 0;
                    result = 0x80004005;
                }
            }
        } else {
            *(Listener **)argument3 = 0;
            result = 0x80004005;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
