unsigned long __stdcall func_00192990(void *object);
// Inline form of the release call: the copy of its argument shows in the registers of the second loop.
static inline unsigned long Release(void *object)
{
    return func_00192990(object);
}

// The Direct3D device wrapper (table 0x1E0F00); data_002650D8 points at the one in use.
struct Object_001E0F00 {
    long func_00154F80(void *resource);
};

extern Object_001E0F00 *data_002650D8;

// The base of the classes whose tables are at 0x1E10E8, 0x1E1150 and 0x1E11B8.
struct Object_001E10E8 {
    virtual long __stdcall func_0014D490(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_0014D4A0();  // slot 1
    virtual unsigned long __stdcall func_0014D080();  // slot 2

    void *first;
    void *second;
};

// The class whose table is at 0x1E1150 (created by 0x14D800).
struct Object_001E1150 : Object_001E10E8 {
    void func_0014D5F0();
};

// Releases both held Direct3D objects to refcount zero, clears their pointers, and unregisters from the device.
void Object_001E1150::func_0014D5F0()
{
    if (first) {
        while (Release(first))
            ;
        first = 0;
    }
    if (second) {
        while (Release(second))
            ;
        second = 0;
    }
    data_002650D8->func_00154F80(this);
}
