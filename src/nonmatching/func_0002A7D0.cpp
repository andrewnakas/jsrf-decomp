/* fuzzy: 86.7 */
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

// The part of a model (0x118 bytes), made by func_0002AAA0.
struct Object_00015D50;

// An event (+0xc0c of object 7, one per index).
struct Event_0002AD60 {
    char unknown_00[0xa4];
    unsigned int modelCount;
    Object_00047470 **models;
    Object_00015D50 **parts;
};

// The models of the event file `data` (the func_0002A640 pattern for the pack at +0x10): the count (+0xa4), the model
// table (+0xa8) and the part table func_0002AAA0 fills (+0xac), and per entry the file's offsets resolved by
// func_0006E970, a new Object_00047470 (flag 2 of bits 1-3) set up by its third virtual with the device, the interface
// and the entry's model file, +0x44 from func_0004EAA0(0) and mode 5 with +0xc set, else 2. Retail clears the +0xa8
// table twice (0x2A828 / 0x2A85C; the second `rep stosd` reloads +0xa8) and never clears +0xac.
// Retail passes `event` in ebx (custom convention, see the conv column); here it is an ordinary parameter.
void func_0002A7D0(Event_0002AD60 *event, char *data)
{
    data += 0x10;
    event->modelCount = ((Pack_0002A640 *)data)->count;
    if (event->modelCount > 0) {
        event->models = new Object_00047470 *[event->modelCount];
        memset(event->models, 0, event->modelCount * 4);
        event->parts = new Object_00015D50 *[event->modelCount];
        memset(event->models, 0, event->modelCount * 4);
        Entry_0002A640 *entry = &((Pack_0002A640 *)data)->first;
        for (unsigned int i = 0; i < event->modelCount; i++) {
            Entry_0002A640 *current = entry++;
            func_0006E970((Header_0006E970 *)entry[-1].chunk, (Entry_0006E970 *)entry);
            event->models[i] = new Object_00047470;
            Object_00047470 *model = event->models[i];
            model->flags &= ~2;
            model->flags |= 2;
            model->flags &= ~8;
            model->flags &= ~4;
            model->func_00047470(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
            model->unknown_44 = func_0004EAA0(0);
            model->mode = model->unknown_0c ? 5 : 2;
            entry = (Entry_0002A640 *)(data + current->next);
        }
    }
}
