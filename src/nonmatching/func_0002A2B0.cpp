/* fuzzy: 85.5 */
/* sym: ??0Object_000416C0@@QAE@XZ = 0x000416C0 */
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
struct Frame_000479D0;
struct Surface_000476F0;

// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470()
    {
        func_00047550();
    }
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00048390(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047540();
    virtual void func_00047690(int value, int argument);
    virtual void func_00047820(int value);
    virtual int func_00047550();
    virtual void func_00047600(Frame_000479D0 *frame);

    void func_000476F0(int argument);
    void func_00047710(int first, int second, int third);

    Surface_000476F0 *surface;
    Frame_000479D0 *frames;
    void *unknown_0c;
    int mode;
    int unknown_14;
    int unknown_18;
    int unknown_1c;
    int unknown_20;
    unsigned int flags;
    float unknown_28;
    int unknown_2c;
    int unknown_30;
    float unknown_34;
    float unknown_38;
    int unknown_3c;
    int unknown_40;
    int unknown_44;
    float colour[4];
    float unknown_58;
    int unknown_5c;
    int unknown_60;
    void (Object_00047470::*draw)(int argument);
    void (Object_00047470::*drawAt)(int first, int second, int third);
    void **unknown_6c;
    unsigned int unknown_70;
};

struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entries);
int func_0004EAA0(int value);
extern "C" void *memset(void *destination, int value, unsigned int size);

// An entry of a model pack (0x20 bytes): the offset of the next one from the pack at +0x4, the file chunk at +0x10;
// the model file itself follows the entry.
struct Entry_0002A640 {
    int unknown_00;
    int next;
    char unknown_08[8];
    char chunk[0x10];
};

// A model pack after its 0x10-byte header: how many entries, then the first entry at +0x10.
struct Pack_0002A640 {
    int unknown_00;
    unsigned int count;
    char unknown_08[8];
    Entry_0002A640 first;
};

// The class whose table is at 0x1CA5CC.
struct Object_000416C0 : Object_00047470 {
    Object_000416C0();

    int unknown_74;
    int unknown_78;
    int unknown_7c;
    int unknown_80;
    int unknown_84;
    int unknown_88;
};

// One slot of an event (0x78 bytes, cleared when made): its model first.
struct Slot_0002A2B0 {
    Object_00047470 *model;
    char unknown_04[0x74];
};

extern int data_001EDE14[];
extern int data_001EDE28[];

// An event (+0xc0c of object 7, one per index).
struct Event_0002AD60 {
    char unknown_00[0x64];
    int count;
    int *loaded;
    int *alternate;
    int *modes;
    int *busy;
    int *kinds;
    char unknown_7c[0xc];
    int *used;
    char unknown_8c[0xc];
    int *uses;
    Slot_0002A2B0 **slots;
};

// The slots of the event file `data` (the func_0002A640 pattern for the pack at +0x10), when +0x64 is not 0: a use
// count table (+0x98) and +0x64 cleared 0x78-byte slots (+0x9c); then per slot +0x68 is set and, for those whose
// +0x88 entry is 1, the next pack entry's offsets are resolved by func_0006E970, the use count rises and the slot gets
// a new Object_00047470 (+0x78 entry 0) or Object_000416C0 with +0x84 = 0x102, flag 2 of bits 1-3, set up by its
// third virtual (+0x6c entry set) or second, with the device, the interface and the entry's model file; +0x44 from
// func_0004EAA0 (1 when the +0x74 entry is set), the mode from data_001EDE14 (+0xc set) or data_001EDE28 by the +0x70
// entry, and +0x18 = 1. Retail passes `event` in esi (custom convention, see the conv column); here it is an ordinary
// parameter.
void func_0002A2B0(Event_0002AD60 *event, char *data)
{
    if (event->count) {
        event->uses = (int *)operator new(event->count * 4);
        memset(event->uses, 0, event->count * 4);
        event->slots = (Slot_0002A2B0 **)operator new(event->count * 4);
        memset(event->slots, 0, event->count * 4);
        int i;
        for (i = 0; i < event->count; i++) {
            event->slots[i] = (Slot_0002A2B0 *)operator new(sizeof(Slot_0002A2B0));
            memset(event->slots[i], 0, sizeof(Slot_0002A2B0));
        }
        data += 0x10;
        Entry_0002A640 *entry = &((Pack_0002A640 *)data)->first;
        for (i = 0; i < event->count; i++) {
            event->loaded[i] = 1;
            if (event->used[i] == 1) {
                Entry_0002A640 *current = entry++;
                func_0006E970((Header_0006E970 *)entry[-1].chunk, (Entry_0006E970 *)entry);
                event->uses[i]++;
                if (event->kinds[i] == 0) {
                    event->slots[i]->model = new Object_00047470;
                } else {
                    event->slots[i]->model = new Object_000416C0;
                    ((Object_000416C0 *)event->slots[i]->model)->unknown_84 = 0x102;
                }
                Object_00047470 *model = event->slots[i]->model;
                model->flags &= ~2;
                model->flags |= 2;
                model->flags &= ~8;
                model->flags &= ~4;
                if (event->alternate[i])
                    model->func_00047470(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                else
                    model->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                model->unknown_44 = func_0004EAA0(event->busy[i] ? 1 : 0);
                model->mode = model->unknown_0c ? data_001EDE14[event->modes[i]] : data_001EDE28[event->modes[i]];
                model->unknown_18 = 1;
                entry = (Entry_0002A640 *)(data + current->next);
            }
        }
    }
}
