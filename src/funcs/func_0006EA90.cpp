struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual int __stdcall slot16(unsigned int handle, void *data, int flags);
};

extern Device_00251D6C *data_00251D6C;
extern int data_002537D0[];

static __forceinline int createHandle(void *data)
{
    for (unsigned int i = 0; i < 0x1000; i++) {
        if (data_002537D0[i] == 0) {
            return data_00251D6C->slot16(i, data, 0);
        }
    }
    return -1;
}

// Allocates the first unused handle slot (< 0x1000) in data_002537D0, registers `data` on the device via slot 16,
// increments its reference count, and returns the handle (or -1 on failure).
int __stdcall func_0006EA90(void *data)
{
    int handle = createHandle(data);
    if (handle < 0) {
        return -1;
    }
    data_002537D0[handle]++;
    return handle;
}
