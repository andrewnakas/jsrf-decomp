extern "C" void *memset(void *destination, int value, unsigned int size);

extern int data_001EFC88[];

// The slot of a stage id (area in the high half, stage in the low half, one decimal digit each).
inline int stage_0003A2F0(unsigned int id)
{
    return data_001EFC88[(id >> 16) % 10 * 10 + (id & 0xffff) % 10];
}

struct Entry_0003A690 {
    union {
        int value;
        float scale;
    };
    unsigned char bytes[3];
};

struct Result_0003A690 {
    union {
        int value;
        float scale;
    };
    int bytes[3];
    int unknown_10[6];
};

struct Object_00039BE0 {
    char unknown_0000[0x2a9c];
    Entry_0003A690 entries_2a9c[16][4][5];
    char unknown_349c[0x35bc];
    int values_6a58[16][4][5];

    int func_0003A690(unsigned int id, int kind, int slot, void *info);
};

// Reads entry `slot` of kind `kind` of the stage's table at +0x2a9c into `info` and returns its value at +0x6a58.
int Object_00039BE0::func_0003A690(unsigned int id, int kind, int slot, void *info)
{
    Result_0003A690 *result = (Result_0003A690 *)info;
    int stage = stage_0003A2F0(id);
    Entry_0003A690 *entry = &entries_2a9c[stage][kind][slot];
    memset(result, 0, sizeof(Result_0003A690));
    switch (kind) {
    case 0:
    case 2:
    case 3:
        result->value = entry->value;
        break;
    case 1:
        result->scale = entry->scale;
        break;
    }
    result->bytes[0] = entry->bytes[0];
    result->bytes[1] = entry->bytes[1];
    result->bytes[2] = entry->bytes[2];
    return values_6a58[stage][kind][slot];
}
