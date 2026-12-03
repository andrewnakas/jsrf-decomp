struct Client {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6();
};
struct ClientList {
    char allocator;
    Client **first, **last, **end;
    unsigned int size() const { return first ? last - first : 0; }
    void func_0017B050(unsigned int count, Client *value);
};
struct Object_001E41D8 {
    virtual void slot0();
    char unknown_04[8];
    void *thread;
    char unknown_10[0x30];
    ClientList list;
    virtual long __stdcall func_0017B5D0(void *);
};
// Releases one registered entry, or clears entries after the two reserved slots.
long __stdcall Object_001E41D8::func_0017B5D0(void *argument)
{
    if (thread) {
        if (argument) {
            for (Client **at = list.first; at != list.last; ++at) {
                if (*at == argument) {
                    if (*at) { (*at)->slot2(); *at = 0; }
                    list.first[1]->slot6();
                    break;
                }
            }
        } else if (list.size() > 2) {
            for (Client **at = list.first + 2; at != list.last; ++at) {
                if (*at) { (*at)->slot2(); *at = 0; }
            }
            list.func_0017B050(2, 0);
            list.first[1]->slot6();
        }
        return 0;
    }
    return 0x800401f0;
}
