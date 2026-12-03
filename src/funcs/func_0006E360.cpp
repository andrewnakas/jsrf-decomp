/* const: 0x21002 */
/* const: 0x100ff */
struct Entry_0006E130 {
    unsigned int id;
    int count;
    unsigned int value;
    Entry_0006E130 **link;
    Entry_0006E130 *next;
    Entry_0006E130 *nextFree;
};

struct Desc_0006E660 {
    void *data;
    int size;
    int flags;
    int unknown_0c;
};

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
    virtual void __stdcall slot14(unsigned int index, Desc_0006E660 *desc);
};

extern Device_00251D6C *data_00251D6C;

struct Object_0006E130 {
    int unknown_0000[2];
    Entry_0006E130 *freeHead;
    Entry_0006E130 *freeTail;
    int releases;
    Entry_0006E130 *buckets[0x100];
    Entry_0006E130 **tails[0x100];
    int used[500];
    char unknown_0fe4[0x58];
    unsigned int nextId;

    int func_0006E360(int size);
};

// Allocates a fresh unique id (wrapping via 0x100ff), claims a free Entry_0006E130 into its hash bucket, reserves
// the first unused slot of 500 (+0x814), creates a buffer of `size` bytes with flags 0x21002 via slot 14, and returns the id.
int Object_0006E130::func_0006E360(int size)
{
    unsigned int id;
    Entry_0006E130 *entry;
    do {
        id = (nextId + 1) & 0x100ff;
        nextId = id;
        for (entry = buckets[id & 0xff]; entry; entry = entry->next) {
            if (entry->id == id) {
                break;
            }
        }
    } while (entry != 0);

    unsigned int bucket = id & 0xff;
    if (freeHead) {
        Entry_0006E130 *node = freeHead;
        freeHead = node->nextFree;
        if (!freeHead) {
            freeTail = 0;
        }
        releases--;
        node->id = id;
        node->count = 1;
        *tails[bucket] = node;
        node->link = tails[bucket];
        node->next = 0;
        tails[bucket] = &node->next;

        Desc_0006E660 desc;
        desc.data = 0;
        desc.size = size;
        desc.flags = 0x21002;
        desc.unknown_0c = 0;

        unsigned int slot;
        for (slot = 0; slot < 500; slot++) {
            if (!used[slot]) {
                break;
            }
        }
        if (slot < 500) {
            used[slot] = 1;
            data_00251D6C->slot14(slot, &desc);
        }
        node->value = slot;
    }
    return id;
}
