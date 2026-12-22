// One part of an effect entry (0xb8 bytes).
struct Part_0003EE90 {
    char unknown_00[0x90];
    float scale;
    char unknown_94[0x24];
};

// An effect entry: its parts (+0x94) and their count (+0x98), its key (+0x9c), a flag (+0xa0), three bits per part
// (+0xa4) and the next entry of its bucket (+0x104).
struct Entry_0003E720 {
    char unknown_00[0x94];
    Part_0003EE90 *parts;
    unsigned int count;
    int key;
    int unknown_a0;
    unsigned int slots;
    char unknown_a8[0x5c];
    Entry_0003E720 *next;
};

// The table at 0x2314B0: entries hashed by the low byte of their key (heads at +0x8).
struct Object_0003E750 {
    void *vtable;
    unsigned int count;
    Entry_0003E720 *buckets[0x100];

    Entry_0003E720 *find(int key)
    {
        int hash = key;
        hash &= 0xff;
        for (Entry_0003E720 *entry = buckets[hash]; entry; entry = entry->next)
            if (entry->key == key)
                return entry;
        return 0;
    }

    // The flag (+0xa0) of the entry with this key; 0 when there is none.
    int flagged(int key)
    {
        Entry_0003E720 *entry = find(key);
        if (!entry)
            return 0;
        return entry->unknown_a0;
    }
};

extern Object_0003E750 data_002314B0;

// An item of the list at +0x94 (0x3c bytes): shown (+0x0), the part kind it fades (+0x8), its fade (+0xc), its
// distance (+0x10) and the fade of each part.
struct Item_0003F7F0 {
    int shown;
    char unknown_04[4];
    unsigned int kind;
    float fade;
    float distance;
    float fades[10];
};

// The node class whose table is at 0x1CA558.
struct Object_0003F760 {
    char unknown_00[0x58];
    int key;
    char unknown_5c[0x38];
    Item_0003F7F0 items[4];
    unsigned int count;

    void func_0003F7F0();
};

// While the effect entry (key at +0x58) is flagged (+0xa0), marks every item shown and fades it in (nearer than 200)
// or out by 1/30, and fades out by 1/30 the parts whose three bits are the item's kind (the others are set to 1).
// Then drops the items that are not shown from the list.
void Object_0003F760::func_0003F7F0()
{
    unsigned int kept = 0;
    unsigned int i;
    for (i = 0; i < count; i++) {
        Item_0003F7F0 *item = &items[i];
        if (data_002314B0.flagged(key)) {
            item->shown = 1;
            if (item->distance < 200.0f) {
                item->fade += 1.0f / 30.0f;
                if (item->fade > 1.0f)
                    item->fade = 1.0f;
            } else {
                item->fade -= 1.0f / 30.0f;
                if (item->fade < 0.0f)
                    item->fade = 0.0f;
            }
            Entry_0003E720 *entry = data_002314B0.find(key);
            for (unsigned int j = 0; j < entry->count; j++) {
                if ((entry->slots >> (j * 3) & 7) != item->kind) {
                    item->fades[j] = 1.0f;
                } else {
                    if (item->fades[j] > 0.0f)
                        item->fades[j] -= 1.0f / 30.0f;
                    if (item->fades[j] < 0.0f)
                        item->fades[j] = 0.0f;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        if (items[kept].shown) {
            kept++;
        } else {
            for (unsigned int j = kept; j < count - 1; j++)
                items[j] = items[j + 1];
        }
    }
    count = kept;
}
