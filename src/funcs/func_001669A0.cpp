extern "C" void * __cdecl memset(void *, int, unsigned int);
extern char data_001BC860[];
unsigned long __stdcall func_001BD5FF(void *);
int __stdcall func_001BD621(void *, unsigned long *, unsigned long *);
struct Description { unsigned long size; char fields[0x240]; };
struct Registration {
    void *owner;
    unsigned short port;
    unsigned short unknown_06;
    unsigned long unknown_08, unknown_0c;
};
struct Entry {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14();
    virtual long __stdcall describe(Description *);
    virtual void slot16();
    virtual long __stdcall initialise(void *, void *, Registration *);
};
struct DirectInput8 {
    virtual void slot0();
    char unknown_04[8]; void *ready; void *argument; unsigned long unknown_14;
    Entry *entries[4];
    virtual long __stdcall func_001669A0(void *, void *, void *, void *);
};

// Enumerates the four input ports, initialising unavailable descriptions before invoking the callback.
long __stdcall DirectInput8::func_001669A0(void *kindArgument, void *callbackArgument, void *context, void *flagsArgument)
{
    __declspec(align(8)) Description description;
    if (ready) {
        if (callbackArgument) {
            unsigned long inserted, removed;
            if (!func_001BD621(data_001BC860, &inserted, &removed)) {
                unsigned long kind = (unsigned long)kindArgument;
                if (kind != 0 && kind != 4) return 0;
                unsigned long mask = func_001BD5FF(data_001BC860);
                int keepGoing = 1;
                long result = 0;
                for (unsigned int i = 0; i < 4; ++i) {
                    if (((unsigned long)flagsArgument & 1) && !(mask & (1 << i))) continue;
                    memset(&description, 0, sizeof(description));
                    description.size = sizeof(description);
                    result = entries[i]->describe(&description);
                    if (result < 0) {
                        Registration registration;
                        memset(&registration, 0, sizeof(registration));
                        registration.owner = this;
                        registration.port = i + 1;
                        result = entries[i]->initialise(argument, ready, &registration);
                        if (result >= 0) result = entries[i]->describe(&description);
                    }
                    if (result >= 0) {
                        keepGoing = ((int (__stdcall *)(Description *, void *))callbackArgument)(&description, context);
                    } else if (result == (long)0x800401f0 || result == (long)0x8007048f) {
                        result = 1;
                    }
                    if (result < 0 || !keepGoing) break;
                }
                return result;
            }
            return 0x80004005;
        }
        return 0x80070057;
    }
    return 0x800401f0;
}
