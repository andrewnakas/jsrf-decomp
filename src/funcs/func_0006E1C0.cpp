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
    unsigned int size;
    unsigned int flags;
    unsigned int levels;
};

struct Record_0006E1C0 {
    unsigned int id;
    char unknown_04[0xc];
    Desc_0006E660 desc;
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

    int func_0006E1C0(void *record);
};

// Registers a texture record by its id at +0x00: increments refcount if already present, otherwise claims a free
// Entry_0006E130, prepares the descriptor at +0x10 (setting 0x1000000, clamping mip levels for 0x400), reserves a
// slot of 500 (+0x814), uploads via device slot 14, and returns the id.
int Object_0006E130::func_0006E1C0(void *record)
{
    Record_0006E1C0 *rec = (Record_0006E1C0 *)record;
    unsigned int id = rec->id;
    unsigned int bucket = id & 0xff;
    Desc_0006E660 *header = &rec->desc;
    for (Entry_0006E130 *entry = buckets[bucket]; entry; entry = entry->next) {
        if (entry->id == id) {
            entry->count++;
            return id;
        }
    }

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

        Desc_0006E660 desc = *header++;
        desc.data = header;
        desc.flags |= 0x1000000;
        if ((desc.flags & 0x400) && desc.levels > 0) {
            for (unsigned int level = desc.levels - 1; level > 0; level--) {
                if ((desc.size >> level) >= 4) {
                    desc.levels = level + 1;
                    break;
                }
            }
        }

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
