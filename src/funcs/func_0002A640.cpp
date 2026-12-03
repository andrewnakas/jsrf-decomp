/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memset(void *, int, unsigned int);

struct Frame_000479D0;

struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);
int func_0004EAA0(int index);

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 2 builds it from model data.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[8];
    void *unknown_0c;
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    char unknown_48[0x2c];
};

// One entry of an event's model pack: where the next entry is (from the pack), its chunk at +0x10 and the chunk's
// data right after the entry.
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

// The event the packs belong to.
struct Event_0002A640 {
    char unknown_00[0xa4];
    unsigned int size;
    void *list;
    char unknown_ac[4];
    unsigned int counts[3];
    Object_00047470 **first;
    Object_00047470 **second;
    Object_00047470 **third;
};

// Makes the models of pack `kind` (0, 1 or 2; the pack starts after a 0x10-byte header): records their count at
// +0xb0, allocates their table at +0xbc / +0xc0 / +0xc4 (clearing the +0xa4 words at +0xa8), and builds each with
// slot 2 (flags 2 set, 8 and 4 cleared, +0x44 from func_0004EAA0(0), +0x10 = 5 with +0xc set, else 2).
void func_0002A640(Event_0002A640 *event, Pack_0002A640 *pack, int kind)
{
    pack = (Pack_0002A640 *)((char *)pack + 0x10);
    unsigned int count = pack->count;
    event->counts[kind] = count;
    if (count > 0) {
        Object_00047470 **models;
        switch (kind) {
        case 0:
            event->first = new Object_00047470 *[count];
            models = event->first;
            memset(event->list, 0, event->size * 4);
            break;
        case 1:
            event->second = new Object_00047470 *[count];
            models = event->second;
            memset(event->list, 0, event->size * 4);
            break;
        case 2:
            event->third = new Object_00047470 *[count];
            models = event->third;
            memset(event->list, 0, event->size * 4);
            break;
        }
        Entry_0002A640 *entry = &pack->first;
        for (unsigned int i = 0; i < event->counts[kind]; i++) {
            Entry_0002A640 *current = entry++;
            func_0006E970((Header_0006E970 *)entry[-1].chunk, (Entry_0006E970 *)entry);
            models[i] = new Object_00047470;
            models[i]->flags &= ~2;
            models[i]->flags |= 2;
            models[i]->flags &= ~8;
            models[i]->flags &= ~4;
            models[i]->func_00047470(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
            models[i]->unknown_44 = func_0004EAA0(0);
            models[i]->mode = models[i]->unknown_0c ? 5 : 2;
            entry = (Entry_0002A640 *)((char *)pack + current->next);
        }
    }
}
