/* fuzzy: 82.4 */
/* sym: ??0Object_00015D50@@QAE@PAX@Z = 0x00015420 */
void __cdecl operator delete(void *memory) throw();

// A 16-byte record kept by Object_00015D50.
struct Record_00015D10 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    int unknown_0c;
};

// The class whose table at 0x1C454C holds only its scalar deleting destructor 0x15D50 (constructor 0x15420; 0x118
// bytes, made by 0x1FD50 and others).
struct Object_00015D50 {
    Object_00015D50(void *owner);
    void func_00015480();
    void func_00015D90();
    virtual ~Object_00015D50()
    {
        if (buffer) {
            operator delete(buffer);
        }
    }

    int unknown_04;
    float unknown_08;
    float unknown_0c;
    float unknown_10;
    int unknown_14;
    int unknown_18;
    int unknown_1c;
    int unknown_20;
    int unknown_24;
    int unknown_28;
    int unknown_2c;
    int unknown_30;
    int unknown_34;
    void *owner;
    char unknown_3c[4];
    int random;
    char unknown_44[0x40];
    void *buffer;
    unsigned int count;
    Record_00015D10 records[8];
    char unknown_10c[0xc];
};

// A model of an event (Object_00047470): the word at +0x3c.
struct Model_0002AAA0 {
    char unknown_00[0x3c];
    int unknown_3c;
};

// The settings of one part (0x250 bytes): what func_0002AAA0 hands to the part, used when +0x38 is set.
struct Setting_0002AAA0 {
    int part_04;
    float part_08;
    float part_0c;
    int part_14;
    int part_18;
    int part_1c;
    int part_20;
    int unknown_1c;
    int part_28;
    int part_2c;
    int part_30;
    int unknown_2c;
    int model_3c;
    int unknown_34;
    int used;
    float part_10;
    char unknown_40[0x210];
};

// The event file's header (+0xe4): the part settings at +0x1648.
struct Header_0002AAA0 {
    char unknown_0000[0x1648];
    Setting_0002AAA0 settings[1];
};

// An event (+0xc0c of object 7, one per index).
struct Event_0002AD60 {
    char unknown_00[0xa4];
    unsigned int modelCount;
    Model_0002AAA0 **models;
    Object_00015D50 **parts;
    char unknown_b0[0x34];
    Header_0002AAA0 *header;
};

// One Object_00015D50 per model of the event (+0xac, owner the model), set up by func_00015D90; when the model's
// settings in the header (+0xe4, 0x250 bytes each from +0x1648) are in use (+0x38), they go to the part (+0x4 ..
// +0x30, +0x24 / +0x34 cleared), +0x30 of them to +0x3c of the model, and func_00015480 applies them.
// Retail passes `event` in edi (custom convention, see the conv column); here it is an ordinary parameter.
void func_0002AAA0(Event_0002AD60 *event)
{
    if (event->modelCount > 0) {
        for (unsigned int i = 0; i < event->modelCount; i++) {
            Object_00015D50 *part = new Object_00015D50(event->models[i]);
            event->parts[i] = part;
            part->func_00015D90();
            Setting_0002AAA0 *setting = &event->header->settings[i];
            if (setting->used) {
                part->unknown_04 = setting->part_04;
                part->unknown_08 = setting->part_08;
                part->unknown_0c = setting->part_0c;
                part->unknown_14 = setting->part_14;
                part->unknown_18 = setting->part_18;
                part->unknown_28 = setting->part_28;
                part->unknown_1c = setting->part_1c;
                part->unknown_2c = setting->part_2c;
                part->unknown_20 = setting->part_20;
                part->unknown_30 = setting->part_30;
                part->unknown_24 = 0;
                part->unknown_34 = 0;
                part->unknown_10 = setting->part_10;
                event->models[i]->unknown_3c = setting->model_3c;
                part->func_00015480();
            }
        }
    }
}
