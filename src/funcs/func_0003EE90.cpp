extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Object_00039BE0 {
    int func_0003A340(unsigned int id, unsigned int entry, int field);
};

extern Object_00039BE0 data_001EFFB0;

struct EffectHeader_0003EE90 {
    char data[0x90];
};

struct PartDesc_0003EE90 {
    char data[0xa8];
};

struct Block50_0003EE90 {
    char data[0x50];
};

struct Block90_0003EE90 {
    char data[0x90];
};

struct Block40_0003EE90 {
    char data[0x40];
};

struct EffectDesc_0003EE90 {
    EffectHeader_0003EE90 header;
    int unknown_90;
    int unknown_94;
    int unknown_98;
    PartDesc_0003EE90 *parts;
    unsigned int partCount;
    int unknown_a4;
    int unknown_a8;
    Block50_0003EE90 *blockA;
    Block90_0003EE90 *blockB;
    Block40_0003EE90 *blockC;
};

struct PartState_0003EE90 {
    char unknown_00[0x90];
    int unknown_90;
    char unknown_94[0x18];
    int unknown_ac;
    int unknown_b0;
    int unknown_b4;
};

struct Entry_0003E720 {
    EffectDesc_0003EE90 *desc;
    char unknown_04[0x90];
    PartState_0003EE90 *partStates;
    unsigned int partCount;
    int key;
    int unknown_a0;
    int first;
    int second;
    int unknown_ac;
    int unknown_b0;
    int unknown_b4;
    unsigned int slotA;
    unsigned int slotB;
    int unknown_c0;
    int unknown_c4;
    float unknown_c8;
    float unknown_cc;
    int unknown_d0;
    char unknown_d4[0xc];
    int unknown_e0;
    int unknown_e4;
    int unknown_e8;
    int unknown_ec;
    int unknown_f0;
    Block50_0003EE90 *stateA;
    Block90_0003EE90 *stateB;
    Block40_0003EE90 *stateC;
    Entry_0003E720 **link;
    Entry_0003E720 *next;
    Entry_0003E720 **link2;
    Entry_0003E720 *next2;
    Entry_0003E720 **link3;
    Entry_0003E720 *next3;
};

struct Object_0003E750 {
    void *vtable;
    int unknown_04;
    Entry_0003E720 *buckets[0x100];
    Entry_0003E720 **tails[0x100];
    Entry_0003E720 *head2;
    Entry_0003E720 **tail2;
    Entry_0003E720 *head3;
    Entry_0003E720 **tail3;

    void func_0003EA80(Entry_0003E720 *entry);
    int func_0003EE90(void *effect, int first, int second, int third, float scale, int kind, int owner, int fourth);
};

// Allocates a contiguous entry + copied effect descriptor + part states + optional blocks,
// registers it in the bucket hash list and two traversal lists, initializes it via func_0003EA80,
// and returns its key.
int Object_0003E750::func_0003EE90(void *effect, int first, int second, int third, float scale, int kind, int owner, int fourth)
{
    EffectDesc_0003EE90 *src = (EffectDesc_0003EE90 *)effect;
    unsigned int size = sizeof(Entry_0003E720) + sizeof(EffectDesc_0003EE90) +
                        src->partCount * (sizeof(PartDesc_0003EE90) + sizeof(PartState_0003EE90));
    if (src->blockA)
        size += sizeof(Block50_0003EE90) * 2;
    if (src->blockB)
        size += sizeof(Block90_0003EE90) * 2;
    if (src->blockC)
        size += sizeof(Block40_0003EE90) * 2;

    Entry_0003E720 *entry = (Entry_0003E720 *)new char[size];
    memset(entry, 0, size);

    EffectDesc_0003EE90 *desc = (EffectDesc_0003EE90 *)(entry + 1);
    desc->header = src->header;
    desc->unknown_90 = src->unknown_90;
    desc->unknown_94 = src->unknown_94;
    desc->unknown_98 = src->unknown_98;
    desc->unknown_a4 = src->unknown_a4;
    desc->partCount = src->partCount;
    desc->parts = (PartDesc_0003EE90 *)(desc + 1);
    for (unsigned int i = 0; i < desc->partCount; i++) {
        desc->parts[i] = src->parts[i];
    }

    char *cursor = (char *)&desc->parts[desc->partCount];
    if (src->blockA) {
        desc->blockA = (Block50_0003EE90 *)cursor;
        *desc->blockA = *src->blockA;
        cursor += sizeof(Block50_0003EE90);
    }
    if (src->blockB) {
        desc->blockB = (Block90_0003EE90 *)cursor;
        *desc->blockB = *src->blockB;
        cursor += sizeof(Block90_0003EE90);
    }
    if (src->blockC) {
        desc->blockC = (Block40_0003EE90 *)cursor;
        *desc->blockC = *src->blockC;
        cursor += sizeof(Block40_0003EE90);
    }

    entry->desc = desc;
    entry->partStates = (PartState_0003EE90 *)cursor;
    entry->slotA = first;
    entry->slotB = second;
    cursor += desc->partCount * sizeof(PartState_0003EE90);
    entry->partCount = desc->partCount;
    entry->key = unknown_04 << 4;
    entry->unknown_a0 = 1;
    entry->unknown_c0 = desc->unknown_a4;
    entry->unknown_c4 = third;
    entry->unknown_c8 = scale * 60.0f;
    entry->unknown_cc = scale * 60.0f;
    entry->unknown_d0 = kind;
    entry->unknown_e0 = fourth;
    entry->unknown_e4 = 0;
    entry->unknown_e8 = owner;
    entry->unknown_ec = -1;
    entry->unknown_f0 = -1;

    if (entry->slotA != -1 && entry->slotB != -1) {
        entry->first = data_001EFFB0.func_0003A340(entry->slotA, entry->slotB, 0);
        entry->second = data_001EFFB0.func_0003A340(entry->slotA, entry->slotB, 1);
    } else {
        entry->first = -1;
        entry->second = -1;
    }

    entry->unknown_ac = entry->first;
    entry->unknown_b0 = entry->second;
    entry->unknown_b4 = -1;

    for (unsigned int j = 0; j < entry->partCount; j++) {
        entry->partStates[j].unknown_90 = 0;
        entry->partStates[j].unknown_ac = 0;
        entry->partStates[j].unknown_b0 = 0;
        entry->partStates[j].unknown_b4 = 0;
    }

    if (src->blockA) {
        entry->stateA = (Block50_0003EE90 *)cursor;
        cursor += sizeof(Block50_0003EE90);
    }
    if (src->blockB) {
        entry->stateB = (Block90_0003EE90 *)cursor;
        cursor += sizeof(Block90_0003EE90);
    }
    if (src->blockC) {
        entry->stateC = (Block40_0003EE90 *)cursor;
    }

    int index = entry->key & 0xff;
    *tails[index] = entry;
    entry->link = tails[index];
    tails[index] = &entry->next;
    entry->next = 0;

    *tail2 = entry;
    entry->link2 = tail2;
    tail2 = &entry->next2;
    entry->next2 = 0;

    *tail3 = entry;
    entry->link3 = tail3;
    tail3 = &entry->next3;
    entry->next3 = 0;

    func_0003EA80(entry);
    unknown_04++;
    return entry->key;
}
