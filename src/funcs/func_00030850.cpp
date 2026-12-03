/* sym: ??0Object_00042E80@@QAE@XZ = 0x00042E80 */
extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Header_0006E970 {
    char unknown_00[4];
    unsigned int count;
    char unknown_08[8];
};

struct Entry_0006E970;
struct Mesh_00042D80;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entries);

struct Batch_00042EA0 {
    unsigned int count;
    int first;

    void func_00042EA0(int unknown1, int unknown2, Mesh_00042D80 **mesh);
};

struct Object_00042E80 {
    char unknown_00[0xbc];

    Object_00042E80();
};

struct Object_00042CC0 {
    long func_00042CC0();
    void func_00042D20();
};

extern Object_00042CC0 data_001F90C0;
struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

// The head of a mission file record (0x50 bytes): its slot and its size; a model file follows it.
struct Item_00030850 {
    int index;
    int size;
    char unknown_08[0x48];
};

struct Record_00030850 {
    Item_00030850 item;
    Header_0006E970 header;
};

// A loaded mission: a value, its link in the list at +0x1b0 of object 7, the items and batches of its slots.
struct Mission_00030850 {
    int value;
    Mission_00030850 **link;
    Mission_00030850 *next;
    Item_00030850 **items;
    Batch_00042EA0 **batches;
    int count;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1a8];
    int value;
    char unknown_01ac[4];
    Mission_00030850 **tail;
    Mission_00030850 *mission;
    int missionStep;
    unsigned int missionKey;
    void *missionFile;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_00030850();
};

// Entry 5 of the table at 0x1EC150: loads the mission file named by the four digits of +0x1bc (two per half) a step
// at a time (+0x1b8): copies the head of each record of the file into the slot it names in the mission at +0x1b4 and
// makes a batch of its model (func_00042EA0, between func_00042CC0 and func_00042D20), frees the file, appends the
// mission to the list at +0x1b0 and returns 1.
int Object_000265A0::func_00030850()
{
    char path[0x104];
    switch (missionStep) {
    case 0:
        func_00145CCB(path, "D:\\Media\\Mission\\mssn%1d%1d%1d%1d.dat", (missionKey >> 16) / 10 % 10,
                      (missionKey >> 16) % 10, (missionKey & 0xffff) / 10 % 10, (missionKey & 0xffff) % 10);
        if (!func_00025DD0(path, &missionFile))
            break;
        missionStep = 1;
    case 1: {
        if (!func_00025400())
            break;
        mission->items = new Item_00030850 *[mission->count];
        memset(mission->items, 0, mission->count * 4);
        mission->batches = new Batch_00042EA0 *[mission->count];
        memset(mission->batches, 0, mission->count * 4);
        Record_00030850 *next = (Record_00030850 *)missionFile;
        if (data_001F90C0.func_00042CC0() >= 0) {
            Record_00030850 *record;
            do {
                record = next;
                if (record->item.index >= 0 && record->item.index < mission->count) {
                    mission->items[record->item.index] = new Item_00030850;
                    *mission->items[record->item.index] = record->item;
                    Header_0006E970 *header = &record->header;
                    Entry_0006E970 *entries = (Entry_0006E970 *)(header + 1);
                    func_0006E970(header, entries);
                    mission->batches[record->item.index] = (Batch_00042EA0 *)new Object_00042E80;
                    mission->batches[record->item.index]->func_00042EA0((int)data_00251D6C, (int)data_00251D74,
                                                                       (Mesh_00042D80 **)entries);
                }
                next = (Record_00030850 *)((char *)next + next->item.size);
            } while (record->item.index >= 0);
            data_001F90C0.func_00042D20();
        }
        func_00145A5D(missionFile, 0, 0x8000);
        missionFile = 0;
        missionStep = 2;
    }
    case 2:
        mission->link = tail;
        *tail = mission;
        tail = &mission->next;
        mission->value = value;
        mission = 0;
        missionStep = 3;
    case 3:
        return 1;
    }
    return 0;
}
