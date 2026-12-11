/* fuzzy: 64.2 */
extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Motion_0006EB20;

void __stdcall func_0006EB20(Motion_0006EB20 *motion);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00119670(int first, int second);
int func_0002ABC0(int id);

struct Event_0002A640;
struct Pack_0002A640;
struct Lists_0002ACE0;
struct Pack_0002ACE0;

void func_0002A640(Event_0002A640 *event, Pack_0002A640 *pack, int kind);
void func_0002ABF0(Lists_0002ACE0 *lists, Pack_0002ACE0 *pack);
void func_0002ACE0(Lists_0002ACE0 *lists, Pack_0002ACE0 *pack);

struct Object_00047470;

// A model of an event: its data at +0x60.
struct Part_0002AD60 {
    char unknown_00[0x60];
    char *data;
};

// An event (+0xc0c of object 7, one per index).
struct Event_0002AD60 {
    char *base;
    char unknown_04[0x40];
    unsigned int count44;
    unsigned int count48;
    int unknown_4c;
    int *skip50;
    char unknown_54[0xc];
    char **table60;
    int count64;
    char unknown_68[0x18];
    int *flags80;
    char unknown_84[4];
    int *kinds88;
    char unknown_8c[0x10];
    Part_0002AD60 ***parts9c;
    Object_00047470 **modelsA0;
    char unknown_a4[4];
    Part_0002AD60 **partsA8;
    char unknown_ac[4];
    unsigned int partCounts[3];
    Part_0002AD60 **parts[3];
    int motionCount;
    char unknown_cc[4];
    char **motions;
    unsigned int idCount;
    int *ids;
    char unknown_dc[4];
    char **table64;
    char *header;

    // Retail passes `data` in eax (custom convention, see the conv column); here it is an ordinary parameter.
    void func_0002A9B0(char *data);
};

// The callees below have `conv` entries; the register retail uses is named on each, here an ordinary parameter.
void func_00028C60(char *data /* eax */, Event_0002AD60 *event, int value);
void func_00029F50(char *data /* eax */, Event_0002AD60 *event, int value);
void func_0002A2B0(Event_0002AD60 *event /* esi */, char *data);
void func_0002A500(Event_0002AD60 *event /* esi */, char *data);
void func_0002A7D0(Event_0002AD60 *event /* ebx */, char *data);
void func_0002A940(Event_0002AD60 *event /* ebx */, char *data);
void func_0002AA10(Event_0002AD60 *event /* esi */, char *data /* eax */);
void func_0002AA40(Event_0002AD60 *event /* esi */, char *data);
void func_0002AAA0(Event_0002AD60 *event /* edi */);

// The table at 0x1EC690: an id and the event's file name under D:\Media\Event\Event\ (20 bytes each).
struct Entry_2ABC0 {
    int id;
    const char *name;
    char unknown_08[0xc];
};

extern Entry_2ABC0 data_001EC690[];

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x748];
    int step;
    int unknown_74c;
    char *file;
    char *files[0x12c];
    int index;
    int unknown_c08;
    Event_0002AD60 *events[0x12c];
    int loaded[0x12c];

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_0002AD60();
};

// Loads the current event (+0xc04) a step at a time (+0x748): <name>.dat (D:\Media\Event\Event\, name from the
// table at 0x1EC690), whose parts the conv helpers read into the event before it is freed; then the event's tables
// (+0xe0, +0x60, +0xd0, cleared) and <name>.bin (kept at +0x754 per index), whose parts give the event's header
// (+0xe4), the data of its three part lists (+0xbc..+0xc4) and its motions (+0xd0, each to func_0006EB20). Step 4
// clears +0xc08, marks the event loaded (+0x10bc) and returns 1; an event already loaded goes straight to step 4.
int Object_000265A0::func_0002AD60()
{
    char path[260] = "";
    Event_0002AD60 *event = events[index];
    char *data;
    switch (step) {
    case 0:
        if (loaded[index]) {
            step = 4;
            return 0;
        }
        strcpy(path, "D:\\Media\\Event\\Event\\");
        strcat(path, data_001EC690[func_0002ABC0(index)].name);
        strcat(path, ".dat");
        if (func_00025DD0(path, (void **)&file))
            step = 1;
        break;
    case 1:
        if (!func_00025400())
            break;
        data = file + 0x10;
        if (unknown_74c)
            func_00028C60(data, event, unknown_74c);
        data = file + *(int *)(data + 4);
        if (!unknown_74c)
            func_00028C60(data, event, 0);
        data = file + *(int *)(data + 4);
        if (*(int *)(data + 0x28))
            func_00029F50(data + 0x30, event, unknown_74c);
        data = file + *(int *)(data + 4);
        func_0002A2B0(event, data);
        data = file + *(int *)(data + 4);
        func_0002A640((Event_0002A640 *)event, (Pack_0002A640 *)data, 0);
        data = file + *(int *)(data + 4);
        func_0002A640((Event_0002A640 *)event, (Pack_0002A640 *)data, 1);
        data = file + *(int *)(data + 4);
        func_0002A640((Event_0002A640 *)event, (Pack_0002A640 *)data, 2);
        data = file + *(int *)(data + 4);
        func_0002A7D0(event, data);
        data = file + *(int *)(data + 4);
        func_0002A500(event, data);
        data = file + *(int *)(data + 4);
        func_0002A940(event, data);
        data = file + *(int *)(data + 4);
        func_0002ABF0((Lists_0002ACE0 *)event, (Pack_0002ACE0 *)data);
        data = file + *(int *)(data + 4) + 0x10;
        if (*(unsigned int *)(data + 4) > 0)
            func_00119670((int)(event->base + 0x64), (int)data);
        func_00145A5D(file, 0, 0x8000);
        file = 0;
        step = 2;
        break;
    case 2: {
        if (event->count64)
            event->table64 = (char **)operator new(event->count64 * 4);
        if (event->count44)
            event->table60 = (char **)operator new((event->count48 + event->count44) * 4);
        if (event->motionCount)
            event->motions = (char **)operator new(event->motionCount * 4);
        memset(event->table64, 0, event->count64 * 4);
        memset(event->table60, 0, event->count44 * 4);
        memset(event->motions, 0, event->motionCount * 4);
        int current = index;
        strcpy(path, "D:\\Media\\Event\\Event\\");
        strcat(path, data_001EC690[func_0002ABC0(current)].name);
        strcat(path, ".bin");
        step = func_00025DD0(path, (void **)&files[current]) ? 3 : 4;
        break;
    }
    case 3: {
        if (!func_00025400())
            break;
        data = files[index] + 0x10;
        event->header = data + 0x30;
        data = files[index] + *(int *)(data + 4);
        event->func_0002A9B0(data);
        char *list;
        char *entry;
        unsigned int i;
        data = files[index] + *(int *)(data + 4);
        list = data + 0x10;
        entry = list + 0x10;
        for (i = 0; i < event->partCounts[0]; i++) {
            event->parts[0][i]->data = entry + 0x10;
            entry = list + *(int *)(entry + 4);
        }
        data = files[index] + *(int *)(data + 4);
        list = data + 0x10;
        entry = list + 0x10;
        for (i = 0; i < event->partCounts[1]; i++) {
            event->parts[1][i]->data = entry + 0x10;
            entry = list + *(int *)(entry + 4);
        }
        data = files[index] + *(int *)(data + 4);
        list = data + 0x10;
        entry = list + 0x10;
        for (i = 0; i < event->partCounts[2]; i++) {
            event->parts[2][i]->data = entry + 0x10;
            entry = list + *(int *)(entry + 4);
        }
        data = files[index] + *(int *)(data + 4);
        func_0002AA10(event, data);
        data = files[index] + *(int *)(data + 4);
        func_0002AA40(event, data);
        data = files[index] + *(int *)(data + 4);
        list = data + 0x10;
        entry = list + 0x10;
        for (int j = 0; j < event->motionCount; j++) {
            event->motions[j] = entry + 0x10;
            event->motions[j] += 8;
            func_0006EB20((Motion_0006EB20 *)event->motions[j]);
            entry = list + *(int *)(entry + 4);
        }
        func_0002ACE0((Lists_0002ACE0 *)event, (Pack_0002ACE0 *)(files[index] + *(int *)(data + 4)));
        func_0002AAA0(event);
        step = 4;
        break;
    }
    case 4:
        unknown_c08 = 0;
        loaded[index] = 1;
        return 1;
    }
    return 0;
}
