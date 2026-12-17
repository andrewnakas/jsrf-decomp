extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

// An entry of the table at data_00264F78 (0x10 bytes): an object, two words and its reference count.
struct Slot_0014E580 {
    void *object;
    unsigned long unknown_04;
    unsigned long unknown_08;
    unsigned long references;
};

extern void **data_00264F68;
extern void **data_00264F6C;
extern unsigned long data_00264F78[0x20];

unsigned long __stdcall func_00192990(void *object);
long __stdcall func_0018CE80(unsigned long index, unsigned long *out);
long __stdcall func_0018E160(unsigned long index, void *object);
void __stdcall func_00199B60(void *memory);
void operator delete(void *memory);

// Inline form of the release call.
static inline unsigned long Release(void *object)
{
    return func_00192990(object);
}

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_0014CF20(const void *iid, void **object);  // slot 0
    void func_0014F640(unsigned int index);
    int func_00154B00(unsigned int index);
};

static void func_0014E580(Slot_0014E580 *slot, void *object);

// Drops one reference to `object` in the slot table at `slot` (searching slots 2 to 7; it decrements the word past
// slot 7 when the object is not there). On the last reference it reads the 6-word record of that slot index
// (func_0018CE80), clears the index (func_0018E160 with null), frees the record's second word (func_00199B60) and
// `object` (operator delete, 0x4A900), and empties the slot.
static void func_0014E580(Slot_0014E580 *slot, void *object)
{
    if (object) {
        unsigned long index;
        slot += 2;
        for (index = 2; index < 8; index++) {
            if (slot->object == object)
                break;
            slot++;
        }
        if (--slot->references == 0) {
            unsigned long record[6];
            memset(record, 0, sizeof(record));
            func_0018CE80(index, record);
            func_0018E160(index, 0);
            func_00199B60((void *)record[1]);
            operator delete(object);
            memset(slot, 0, sizeof(*slot));
        }
    }
}

// Rides along: the body of src/funcs/func_0014F640.cpp, the only caller. The function below is static, so it needs the
// caller in view; that is also why the compiler passes `slot` in eax.
// Releases entry index of the table at data_00264F68 (func_00192990 until it returns 0) and drops the
// matching entry of data_00264F6C from the slot table at data_00264F78 (func_0014E580).
// func_00154B00's result chooses between two identical release loops.
void Object_001E0F00::func_0014F640(unsigned int index)
{
    if (data_00264F68[index]) {
        if (!func_00154B00(index)) {
            while (Release(data_00264F68[index]))
                ;
            data_00264F68[index] = 0;
        } else {
            while (Release(data_00264F68[index]))
                ;
            data_00264F68[index] = 0;
        }
    }
    if (data_00264F6C[index]) {
        func_0014E580((Slot_0014E580 *)data_00264F78, data_00264F6C[index]);
        data_00264F6C[index] = 0;
    }
}
