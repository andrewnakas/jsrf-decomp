extern "C" char *__cdecl func_0017C880(const char *text, const char *pattern);
void *func_00025700(unsigned int index, int first, int second, int third);

// What a model's first word points at: a value at +0x44.
struct Part_0001E600 {
    char unknown_00[0x44];
    int unknown_44;
};

// The block at +0xdc: per model (count at +0x64) a kind (+0x74), a type (+0x88), a file name (+0x94) and the model
// (+0x9c); the entry count at +0x18.
struct State_0001E600 {
    char unknown_00[0x18];
    unsigned int entryCount;
    char unknown_1c[0x48];
    unsigned int modelCount;
    char unknown_68[0xc];
    int *kinds;
    char unknown_78[0x10];
    int *types;
    char unknown_8c[8];
    char **names;
    char unknown_98[4];
    Part_0001E600 ***models;
};

// What +0x8 of an entry points at: the entry's model at +0x4.
struct Info_0001E600 {
    char unknown_00[4];
    unsigned int model;
};

struct Entry_0001E600 {
    char unknown_00[8];
    Info_0001E600 *info;
    char unknown_0c[0x5c];
    int unknown_68;
    char unknown_6c[0x14];
    int unknown_80;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0xdc];
    State_0001E600 *state;
    Entry_0001E600 **entries;

    void func_0001E600();
};

// Called by func_000233A0: marks models by file name. Type 1 models of "gosousha_run.mdb" get func_00025700 (6, 0, 0,
// 4) at +0x44 of their part, those of "dl_01_yakuza_.mdb" kind 2 and 2 there; entries from 2 on whose model is one of
// four names get 0xd at +0x80, and those of "gosousha_run.mdb" or "slight.mdb" 0x19 or 0x1a at +0x68.
void Object_00022990::func_0001E600()
{
    State_0001E600 *state = this->state;
    unsigned int i;
    for (i = 0; i < state->modelCount; i++) {
        if (state->types[i] == 1 && func_0017C880(state->names[i], "gosousha_run.mdb"))
            (*state->models[i])->unknown_44 = (int)func_00025700(6, 0, 0, 4);
    }
    for (i = 0; i < state->modelCount; i++) {
        if (state->types[i] == 1 && func_0017C880(state->names[i], "dl_01_yakuza_.mdb")) {
            state->kinds[i] = 2;
            (*state->models[i])->unknown_44 = 2;
        }
    }
    for (i = 2; i < state->entryCount; i++) {
        Entry_0001E600 *entry = entries[i];
        if (func_0017C880(state->names[entry->info->model], "_sl_03_ori_.mdb"))
            entry->unknown_80 = 0xd;
    }
    for (i = 2; i < state->entryCount; i++) {
        Entry_0001E600 *entry = entries[i];
        if (func_0017C880(state->names[entry->info->model], "e_searchlight_light.mdb"))
            entry->unknown_80 = 0xd;
    }
    for (i = 2; i < state->entryCount; i++) {
        Entry_0001E600 *entry = entries[i];
        if (func_0017C880(state->names[entry->info->model], "e_tower_wind.mdb"))
            entry->unknown_80 = 0xd;
    }
    for (i = 2; i < state->entryCount; i++) {
        Entry_0001E600 *entry = entries[i];
        if (func_0017C880(state->names[entry->info->model], "ntank_break_eye.mdb"))
            entry->unknown_80 = 0xd;
    }
    for (i = 2; i < state->entryCount; i++) {
        if (func_0017C880(state->names[entries[i]->info->model], "gosousha_run.mdb"))
            entries[i]->unknown_68 = 0x19;
    }
    for (i = 2; i < state->entryCount; i++) {
        if (func_0017C880(state->names[entries[i]->info->model], "slight.mdb"))
            entries[i]->unknown_68 = 0x1a;
    }
}
