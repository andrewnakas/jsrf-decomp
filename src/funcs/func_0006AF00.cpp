/* sym: ??0Object_0006A720@@QAE@PAX@Z = 0x0006AF00 */
/* sym: ??1Object_0006A720@@UAE@XZ = 0x0006B270 */

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);

struct Sec0Item_0006AF00 {
    char unknown_00[0x58];
    unsigned int offset_58;
    int unknown_5c;
    unsigned int offset_60;
    char unknown_64[0xc];
};

struct Sec0Entry_0006AF00 {
    char unknown_00[0x18];
    Sec0Item_0006AF00 *items;
    unsigned int itemCount;
};

struct Section0_0006AF00 {
    Sec0Entry_0006AF00 *entries;
    unsigned int count;
};

struct Sec1Node_0006AF00 {
    unsigned int offset;
};

struct Sec1Bucket_0006AF00 {
    Sec1Node_0006AF00 **nodes;
    unsigned int count;
};

struct Section1_0006AF00 {
    Sec1Bucket_0006AF00 *buckets;
};

struct Sec2A_0006AF00 {
    unsigned int offset;
    unsigned int count;
};

struct Sec2B_0006AF00 {
    char unknown_00[0x90];
    unsigned int offset_90;
    int unknown_94;
    unsigned int offset_98;
    char unknown_9c[0x54];
    unsigned int offset_f0;
    int unknown_f4;
    unsigned int offset_f8;
    int unknown_fc;
    unsigned int offset_100;
    int unknown_104;
    unsigned int offset_108;
    char unknown_10c[0x48];
};

struct Section2_0006AF00 {
    Sec2A_0006AF00 *entriesA;
    Sec2B_0006AF00 *entriesB;
    unsigned int count;
};

struct Parts_0006A1B0 {
    unsigned int offset_00;
    unsigned int unknown_04;
    unsigned int offset_08;
    unsigned int size_0c;
    unsigned int offset_10;
    unsigned int unknown_14;
    unsigned int recordCount;
    unsigned int unknown_1c;
    unsigned int unknown_20;
    unsigned int slotCount;
};

struct Record_0006A1F0 {
    int unknown_00;
    void *buffer;
    int unknown_08;
    void *model;
    int references;
};

struct Slot_0006A1B0 {
    void *data;
    void *ids;
};

struct Object_0006A720 {
    Object_0006A720(void *data);
    virtual ~Object_0006A720();

    unsigned int recordCount;
    Section0_0006AF00 *section0;
    Section1_0006AF00 *section1;
    Section2_0006AF00 *section2;
    Record_0006A1F0 *records;
    Slot_0006A1B0 *slots;
    void *pool;
    char unknown_020[0x80c];
    void *things[10][5];
    void *buffers[10][5];
    void *unknown_9bc[10][5];
    void *unknown_a84[10][5];
    void *pool2;
    int textures[40];
    unsigned int textureCount;
    int first[10];
    int second[10];
    int unknown_c44;
    Parts_0006A1B0 *parts;
};

// Constructor of Object_0006A720 (table 0x1CC154, destructor 0x6B270): fixes up relative offsets inside the three
// header sections of `data`, allocates the record/slot arrays and 16-byte-per-entry pool via func_00145A2F, and
// zeroes the 10x5 object/buffer tables and texture lists.
Object_0006A720::Object_0006A720(void *data)
{
    section0 = 0;
    section1 = 0;
    section2 = 0;
    pool = 0;
    parts = (Parts_0006A1B0 *)data;

    section0 = (Section0_0006AF00 *)((unsigned int)data + parts->offset_00);
    if (section0->entries) {
        section0->entries = (Sec0Entry_0006AF00 *)((unsigned int)section0 + (unsigned int)section0->entries);
        for (unsigned int i = 0; i < section0->count; i++) {
            if (section0->entries[i].items) {
                section0->entries[i].items =
                    (Sec0Item_0006AF00 *)((unsigned int)section0 + (unsigned int)section0->entries[i].items);
                for (unsigned int j = 0; j < section0->entries[i].itemCount; j++) {
                    if (section0->entries[i].items[j].offset_58) {
                        section0->entries[i].items[j].offset_58 += (unsigned int)section0;
                    }
                    if (section0->entries[i].items[j].offset_60) {
                        section0->entries[i].items[j].offset_60 += (unsigned int)section0;
                    }
                }
            }
        }
    }

    section1 = (Section1_0006AF00 *)((unsigned int)data + parts->offset_08);
    section1->buckets = (Sec1Bucket_0006AF00 *)((unsigned int)section1 + (unsigned int)section1->buckets);
    for (unsigned int i = 0; i < 0x400; i++) {
        if (section1->buckets[i].nodes) {
            section1->buckets[i].nodes =
                (Sec1Node_0006AF00 **)((unsigned int)section1 + (unsigned int)section1->buckets[i].nodes);
            Sec1Node_0006AF00 **nodes = section1->buckets[i].nodes;
            for (unsigned int j = 0; j < section1->buckets[i].count; j++) {
                nodes[j] = (Sec1Node_0006AF00 *)((unsigned int)section1 + (unsigned int)nodes[j]);
                if (nodes[j]->offset < parts->size_0c) {
                    nodes[j]->offset += (unsigned int)section1;
                }
            }
        }
    }

    section2 = (Section2_0006AF00 *)((unsigned int)data + parts->offset_10);
    section2->entriesA = (Sec2A_0006AF00 *)((unsigned int)section2 + (unsigned int)section2->entriesA);
    section2->entriesB = (Sec2B_0006AF00 *)((unsigned int)section2 + (unsigned int)section2->entriesB);
    for (unsigned int i = 0; i < section2->count; i++) {
        section2->entriesA[i].offset += (unsigned int)section2;
        section2->entriesB[i].offset_90 += (unsigned int)section2;
        section2->entriesB[i].offset_98 += (unsigned int)section2;
        section2->entriesB[i].offset_f0 += (unsigned int)section2;
        section2->entriesB[i].offset_f8 += (unsigned int)section2;
        section2->entriesB[i].offset_100 += (unsigned int)section2;
        section2->entriesB[i].offset_108 += (unsigned int)section2;
    }

    recordCount = parts->recordCount;
    records = new Record_0006A1F0[recordCount];
    for (unsigned int i = 0; i < recordCount; i++) {
        records[i].model = 0;
        records[i].unknown_08 = 0;
        records[i].references = 0;
    }

    slots = new Slot_0006A1B0[parts->slotCount];
    for (unsigned int i = 0; i < parts->slotCount; i++) {
        slots[i].data = 0;
        slots[i].ids = 0;
    }

    unsigned int total = 0;
    for (unsigned int i = 0; i < section2->count; i++) {
        total += section2->entriesA[i].count;
    }
    pool = func_00145A2F(0, total * 0x10, 0x3000, 4);
    pool2 = 0;

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 5; j++) {
            things[i][j] = 0;
            buffers[i][j] = 0;
            unknown_9bc[i][j] = 0;
            unknown_a84[i][j] = 0;
        }
    }
    for (int i = 0; i < 10; i++) {
        first[i] = 0;
        second[i] = 0;
    }
    textureCount = 0;
    unknown_c44 = 0;
}
