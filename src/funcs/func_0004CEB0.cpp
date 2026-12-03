void operator delete(void *memory);
void func_000FE550(int index);

struct Item_0006F820;
struct Item_00065730;
struct Item_00066A00;
struct Item_0001DCA0;
struct Item_00066CB0;
struct Item_000399C0;
struct Item_00024A70;
struct Item_0001DEA0;
struct Entry_00014ED0;

struct Object_0001DEF0 {
    void func_0006F820(Item_0006F820 *item);
    void func_00024A70(Item_00024A70 *item);
    void func_0001DEA0(Item_0001DEA0 *item);
};

struct Object_00065730 {
    void func_00065730(Item_00065730 *item);
    void func_00066CB0(Item_00066CB0 *item);
};

struct Object_00039A10 {
    void func_00066A00(Item_00066A00 *item);
    void func_0001DCA0(Item_0001DCA0 *item);
    void func_000399C0(Item_000399C0 *item);
};

struct Object_00015130 {
    void func_00014F20(Entry_00014ED0 *entry);
};

extern Object_0001DEF0 data_0020CC58;
extern Object_00065730 data_001FB804;
extern Object_00039A10 data_001FB8CC;
extern Object_00039A10 data_001EBAA8;
extern Object_00065730 data_001FB8E8;
extern Object_00039A10 data_001EFC74;
extern Object_0001DEF0 data_001EC050;
extern Object_0001DEF0 data_001EBABC;
extern Object_00015130 data_001EB994;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The stage's counts of each kind of thing it loads.
struct Info_0004CEB0 {
    char unknown_00[0x60];
    unsigned int blockCount;
    char unknown_64[0x4];
    unsigned int soundCount;
    char unknown_6c[0x4];
    unsigned int modelCount;
    char unknown_74[0x4];
    unsigned int listCount;
    char unknown_7c[0x4];
    unsigned int motionCount;
    char unknown_84[0xc];
    unsigned int groupCount;
    char unknown_94[0x4];
    unsigned int otherGroupCount;
    char unknown_9c[0x1c];
    unsigned int entryCount;
    char unknown_bc[0xc];
    unsigned int effectCount;
    char unknown_cc[0x4];
    unsigned int voiceCount;
    char unknown_d4[0x4];
    unsigned int shadowCount;
    char unknown_dc[0x1c];
    unsigned int partCount;
};

// A loaded block (8 bytes).
struct Block_0004CEB0 {
    void *data;
    int unknown_04;
};

// A group of object ids (8 bytes).
struct Group_0004CEB0 {
    int *ids;
    unsigned int count;
};

// Object 9.
struct Object_0004ABA0 {
    char unknown_0000[0x74];
    Item_0006F820 **models;
    Item_00065730 **sounds;
    Item_00066A00 **motions;
    Item_0001DCA0 **effects;
    Item_00066CB0 **voices;
    Item_000399C0 **shadows;
    Item_00024A70 **parts;
    Item_0001DEA0 **lists;
    Entry_00014ED0 **entries;
    char unknown_0098[0x180];
    Block_0004CEB0 *blocks;
    Group_0004CEB0 *groups;
    Group_0004CEB0 *otherGroups;
    void *unknown_224;
    void *unknown_228;
    void *unknown_22c;
    void *unknown_230;
    void *unknown_234;
    char unknown_0238[0x10];
    int unknown_248;
    char unknown_024c[0x18];
    int unknown_264;
    char unknown_0268[0x18];
    int unknown_280;
    char unknown_0284[0xdbc];
    Info_0004CEB0 *info;
    void *unknown_1044;

    void func_0004C350();
    void func_0004CEB0();
};

// Releases what the stage loaded: each model, sound, motion, effect, voice, shadow, part, list and entry through its
// owner (and frees the tables), frees the blocks, takes out every object of the two id groups, frees the buffers at
// +0x224 to +0x234 and +0x1044, stops the three sound streams that are playing (func_000FE550) and empties the list
// at +0x240 (func_0004C350).
void Object_0004ABA0::func_0004CEB0()
{
    unsigned int i;
    unsigned int j;
    if (models) {
        for (i = 0; i < info->modelCount; i++) {
            if (models[i])
                data_0020CC58.func_0006F820(models[i]);
        }
        operator delete(models);
        models = 0;
    }
    if (sounds) {
        for (i = 0; i < info->soundCount; i++) {
            if (sounds[i])
                data_001FB804.func_00065730(sounds[i]);
        }
        operator delete(sounds);
        sounds = 0;
    }
    if (motions) {
        for (i = 0; i < info->motionCount; i++) {
            if (motions[i])
                data_001FB8CC.func_00066A00(motions[i]);
        }
        operator delete(motions);
        motions = 0;
    }
    if (effects) {
        for (i = 0; i < info->effectCount; i++) {
            if (effects[i])
                data_001EBAA8.func_0001DCA0(effects[i]);
        }
        operator delete(effects);
        effects = 0;
    }
    if (voices) {
        for (i = 0; i < info->voiceCount; i++) {
            if (voices[i])
                data_001FB8E8.func_00066CB0(voices[i]);
        }
        operator delete(voices);
        voices = 0;
    }
    if (shadows) {
        for (i = 0; i < info->shadowCount; i++) {
            if (shadows[i])
                data_001EFC74.func_000399C0(shadows[i]);
        }
        operator delete(shadows);
        shadows = 0;
    }
    if (parts) {
        for (i = 0; i < info->partCount; i++) {
            if (parts[i])
                data_001EC050.func_00024A70(parts[i]);
        }
        operator delete(parts);
        parts = 0;
    }
    if (lists) {
        for (i = 0; i < info->listCount; i++) {
            if (lists[i])
                data_001EBABC.func_0001DEA0(lists[i]);
        }
        operator delete(lists);
        lists = 0;
    }
    if (entries) {
        for (i = 0; i < info->entryCount; i++) {
            if (entries[i])
                data_001EB994.func_00014F20(entries[i]);
        }
        operator delete(entries);
        entries = 0;
    }
    if (blocks) {
        for (i = 0; i < info->blockCount; i++) {
            if (blocks[i].data)
                operator delete(blocks[i].data);
        }
        operator delete(blocks);
        blocks = 0;
    }
    if (groups) {
        for (i = 0; i < info->groupCount; i++) {
            if (groups[i].ids) {
                for (j = 0; j < groups[i].count; j++) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(groups[i].ids[j]);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                }
                operator delete(groups[i].ids);
            }
        }
        operator delete(groups);
        groups = 0;
    }
    if (otherGroups) {
        for (i = 0; i < info->otherGroupCount; i++) {
            if (otherGroups[i].ids) {
                for (j = 0; j < otherGroups[i].count; j++) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(otherGroups[i].ids[j]);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                }
                operator delete(otherGroups[i].ids);
            }
        }
        operator delete(otherGroups);
        otherGroups = 0;
    }
    if (unknown_224) {
        operator delete(unknown_224);
        unknown_224 = 0;
    }
    if (unknown_228) {
        operator delete(unknown_228);
        unknown_228 = 0;
    }
    if (unknown_22c) {
        operator delete(unknown_22c);
        unknown_22c = 0;
    }
    if (unknown_1044) {
        operator delete(unknown_1044);
        unknown_1044 = 0;
    }
    if (unknown_230) {
        operator delete(unknown_230);
        unknown_230 = 0;
    }
    if (unknown_234) {
        operator delete(unknown_234);
        unknown_234 = 0;
    }
    if (unknown_248)
        func_000FE550(1);
    if (unknown_264)
        func_000FE550(0);
    if (unknown_280)
        func_000FE550(2);
    func_0004C350();
}
