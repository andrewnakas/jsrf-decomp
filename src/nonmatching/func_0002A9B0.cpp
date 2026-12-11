/* fuzzy: 86.6 */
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
// For each of the +0x64 entries of kind 1 (+0x88): the next entry of the part `data` becomes its table entry
// (+0xe0) and the data of its first model (+0x9c).
// Retail passes `data` in eax (custom convention, see the conv column); here it is an ordinary parameter.
void Event_0002AD60::func_0002A9B0(char *data)
{
    char *list = data + 0x10;
    char *entry = list + 0x10;
    for (unsigned int i = 0; i < count64; i++) {
        if (kinds88[i] == 1) {
            table64[i] = entry + 0x10;
            parts9c[i][0]->data = table64[i];
            entry = list + *(int *)(entry + 4);
        }
    }
}
