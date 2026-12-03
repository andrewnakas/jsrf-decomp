struct Listener {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long);
};
struct ListenerList {
    char allocator;
    Listener **first, **last, **end;
    unsigned int size() const { return first ? last - first : 0; }
    void func_0017B0D0(unsigned int count, Listener *value);
};
struct Object_001E420C {
    virtual void slot0();
    char unknown_04[8];
    void *thread;
    char unknown_10[0x30];
    ListenerList list;
    virtual long __stdcall func_0017BE70(void *);
};
// Releases one registered entry, or clears entries after the two reserved slots.
long __stdcall Object_001E420C::func_0017BE70(void *argument)
{
    if (thread) {
        if (argument) {
            for (Listener **at = list.first; at != list.last; ++at) {
                if (*at == argument) {
                    if (*at) { (*at)->slot2(); *at = 0; }
                    list.first[1]->slot6(0);
                    break;
                }
            }
        } else if (list.size() > 2) {
            for (Listener **at = list.first + 2; at != list.last; ++at) {
                if (*at) { (*at)->slot2(); *at = 0; }
            }
            list.func_0017B0D0(2, 0);
            list.first[1]->slot6(0);
        }
        return 0;
    }
    return 0x800401f0;
}
