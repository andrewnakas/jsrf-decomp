/* sym: ??0Object_00069F00@@QAE@XZ = 0x00069A30 */
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
/* sym: ??1Object_00047470@@UAE@XZ = 0x00048180 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Frame_000479D0;
struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 1 builds it from model data.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0x20];
    unsigned int flags;
    char unknown_28[0x4c];
};

struct Object_00069F00 : Object_00047470 {
    Object_00069F00();

    char unknown_74[0x10];
};

/* fuzzy: 74.7 */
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
// The event's models (+0xa0, +0x64 of them, cleared): for each entry with +0x80 set and kind 1 (+0x88), the next
// entry of the part `data` is set up by func_0006E970 and builds an Object_00069F00 with flag 2.
// Retail passes `event` in esi (custom convention, see the conv column); here it is an ordinary parameter.
void func_0002A500(Event_0002AD60 *event, char *data)
{
    if (!event->count64)
        return;
    event->modelsA0 = (Object_00047470 **)operator new(event->count64 * 4);
    memset(event->modelsA0, 0, event->count64 * 4);
    char *list = data + 0x10;
    char *entry = list + 0x10;
    for (int i = 0; i < event->count64; i++) {
        if (event->flags80[i] != 0 && event->kinds88[i] == 1) {
            Frame_000479D0 *frame = (Frame_000479D0 *)(entry + 0x20);
            func_0006E970((Header_0006E970 *)(entry + 0x10), (Entry_0006E970 *)frame);
            event->modelsA0[i] = new Object_00069F00;
            event->modelsA0[i]->flags &= ~2;
            event->modelsA0[i]->flags |= 2;
            event->modelsA0[i]->func_00048190(data_00251D6C, data_00251D74, frame);
            entry = list + *(int *)(entry + 4);
        }
    }
}
