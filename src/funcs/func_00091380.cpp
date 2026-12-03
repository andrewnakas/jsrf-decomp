struct Object_0007F540 {
    int func_0007F540();
};

struct Entry_00091380 {
    unsigned int kind;
    char unknown_04;
    unsigned char subkind;
    char unknown_06[0x13];
    unsigned char state;
    char unknown_1a[0x1e];
    Entry_00091380 *next;
};

extern unsigned int data_0020DADC[8];

// The player (object 0x2c).
struct Object_000A1C50 {
    int func_0007F4E0();
    char unknown_000[0x258];
    Entry_00091380 *entries;
    char unknown_25c[0x3c];
    int value_298;
    int value_29c;

    int func_0008DF80(int *result, float *length, float scale);
    int func_0008E130(int *result, float *length);
    int func_0008E200(int *result, float *length);
    int func_0008E2C0(int *result, float *length);
    int func_0008E380(int *result, float *length);
    int func_0008E400(int *result, float *length);
    int func_0008E480(int *result, float *length);
    int func_0008E510(int *result, float *length);
    int func_00091380(int *first, int *second);
};

// Scans the player's contact list at 0x258 in the priority order of data_0020DADC and dispatches the first matching
// entry to its handler (func_0008DF80..func_0008E510), returning 0 if busy or blocked by the entry's state.
int Object_000A1C50::func_00091380(int *first, int *second)
{
    if (func_0007F4E0()) {
        return 0;
    }
    if (((Object_0007F540 *)this)->func_0007F540()) {
        return 0;
    }
    value_298 = -1;
    value_29c = -1;
    for (unsigned int i = 0; i < 8; i++) {
        for (Entry_00091380 *entry = entries; entry; entry = entry->next) {
            if (entry->kind == data_0020DADC[i]) {
                switch (data_0020DADC[i]) {
                case 0:
                    switch (entry->state) {
                    case 1:
                        return 0;
                    }
                    switch (entry->subkind) {
                    case 0:
                    case 2:
                    case 3:
                        return func_0008DF80(first, (float *)second, 0.5f);
                    case 1:
                        func_0008DF80(first, (float *)second, 1.0f);
                        return 0;
                    default:
                        return 0;
                    }
                case 1:
                    switch (entry->state) {
                    case 1:
                    case 3:
                        return 0;
                    }
                    return func_0008E130(first, (float *)second);
                case 4:
                    {
                        unsigned int s = entry->state;
                        switch (s) { case 1: case 2: return 0; }
                    }
                    return func_0008E200(first, (float *)second);
                case 5:
                    {
                        unsigned int s = entry->state;
                        switch (s) { case 1: case 2: return 0; }
                    }
                    return func_0008E2C0(first, (float *)second);
                case 9:
                    {
                        unsigned int s = entry->state;
                        switch (s) { case 1: case 2: return 0; }
                    }
                    return func_0008E380(first, (float *)second);
                case 6:
                    {
                        unsigned int s = entry->state;
                        switch (s) { case 1: case 2: return 0; }
                    }
                    return func_0008E400(first, (float *)second);
                case 7:
                    {
                        unsigned int s = entry->state;
                        switch (s) { case 1: case 2: return 0; }
                    }
                    return func_0008E480(first, (float *)second);
                case 8:
                    {
                        unsigned int s = entry->state;
                        switch (s) { case 1: case 2: return 0; }
                    }
                    return func_0008E510(first, (float *)second);
                }
            }
        }
    }
    return 0;
}
