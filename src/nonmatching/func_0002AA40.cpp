/* fuzzy: 81.7 */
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
struct Header_0006EA40;

void __stdcall func_0006EA40(Header_0006EA40 *header);

// For each of the +0x44 + +0x48 entries not skipped (+0x50): the next entry of the part `data` becomes its table
// entry (+0x60), handed to func_0006EA40.
// Retail passes `event` in esi (custom convention, see the conv column); here it is an ordinary parameter.
void func_0002AA40(Event_0002AD60 *event, char *data)
{
    char *list = data + 0x10;
    char *entry = list + 0x10;
    for (unsigned int i = 0; i < event->count44 + event->count48; i++) {
        if (event->skip50[i] == 0) {
            event->table60[i] = entry + 0x10;
            func_0006EA40((Header_0006EA40 *)event->table60[i]);
            entry = list + *(int *)(entry + 4);
        }
    }
}
