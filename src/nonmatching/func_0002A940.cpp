/* fuzzy: 52.6 */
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

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

// The ids of the part `data`: its count (+0xd4) and one id per entry from func_0006E1C0 of 0x252790 (+0xd8).
// Retail passes `event` in ebx (custom convention, see the conv column); here it is an ordinary parameter.
void func_0002A940(Event_0002AD60 *event, char *data)
{
    char *list = data + 0x10;
    char *entry = list + 0x10;
    event->idCount = *(unsigned int *)(list + 4);
    if (event->idCount > 0) {
        event->ids = (int *)operator new(event->idCount * 4);
        for (unsigned int i = 0; i < event->idCount; i++) {
            event->ids[i] = data_00252790.func_0006E1C0(entry + 0x10);
            entry = list + *(int *)(entry + 4);
        }
    }
}
