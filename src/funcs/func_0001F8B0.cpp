struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);

struct BankTable_0001F8B0 {
    unsigned int group;
    int count;
    int first;
    int extraIndex;
};

extern BankTable_0001F8B0 data_001EBAF0[];

struct Model_0001F8B0 {
    char unknown_00[0x24];
    unsigned int flags;
    char unknown_28[0xc];
    float unknown_34;
    char unknown_38[0x20];
    float unknown_58;
};

struct AssetPack_0001F8B0 {
    Model_0001F8B0 **models;
    unsigned int count;
};

struct State_0001F8B0 {
    char unknown_00[0x68];
    int *active;
    int *flag_6c;
    char unknown_70[0xc];
    int *slot_7c;
    int *flag_80;
    char unknown_84[4];
    int *kinds;
    int *param_8c;
    char unknown_90[8];
    int *counts;
    Model_0001F8B0 ***models;
    void **extra;
};

struct Object_00022990 {
    char unknown_00[0xdc];
    State_0001F8B0 *state;

    void func_0001F8B0(int index);
};

// Resolves and binds the model/extra pointers for entry `index` of state according to its kind
// (using func_00025700 and the descriptor table data_001EBAF0), then initializes each bound model's
// scales (+0x58, +0x34) to 1.0f and updates flag bit 0x10 at +0x24.
void Object_00022990::func_0001F8B0(int index)
{
    State_0001F8B0 *s = state;
    if (!s->active[index])
        return;

    switch (state->kinds[index]) {
    case 0:
        s->active[index] = 0;
        break;
    case 2: {
        s->counts[index] = 0xd;
        int bank = s->param_8c[index];
        if (s->slot_7c[index] >= 0) {
            bank = data_0022FCE0->func_000127E0(s->slot_7c[index] + 0x2d);
        }
        if (func_00025700(1, bank, 0, 0)) {
            for (int i = 0; i < s->counts[index]; i++) {
                s->models[index][i] = (Model_0001F8B0 *)func_00025700(1, bank, 0, i);
            }
            if (s->flag_80[index]) {
                s->extra[index] = func_00025700(1, bank, 1, 0);
            }
        } else if (func_00025700(2, bank, 0, 0)) {
            for (int i = 0; i < s->counts[index]; i++) {
                s->models[index][i] = (Model_0001F8B0 *)func_00025700(2, bank, 0, i);
            }
            if (s->flag_80[index]) {
                s->extra[index] = func_00025700(2, bank, 1, 0);
            }
        } else {
            s->active[index] = 0;
        }
        break;
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 20:
    case 22:
    case 23:
    case 24: {
        BankTable_0001F8B0 *entry = &data_001EBAF0[s->kinds[index]];
        s->counts[index] = entry->count;
        AssetPack_0001F8B0 *pack = (AssetPack_0001F8B0 *)func_00025700(entry->group, entry->first, 0, 0);
        if (pack) {
            for (int i = 0; i < entry->count; i++) {
                s->models[index][i] = pack->models[i];
            }
            if (s->flag_80[index] && entry->extraIndex >= 0) {
                s->extra[index] = pack->models[entry->extraIndex];
            }
        } else {
            s->active[index] = 0;
        }
        break;
    }
    case 18: {
        BankTable_0001F8B0 *entry = &data_001EBAF0[s->kinds[index]];
        s->counts[index] = entry->count;
        AssetPack_0001F8B0 *pack = (AssetPack_0001F8B0 *)func_00025700(entry->group, entry->first, 0, 0);
        if (pack) {
            for (int i = 0; i < entry->count; i++) {
                s->models[index][i] = pack->models[i];
            }
            if (s->flag_80[index] && entry->extraIndex >= 0) {
                s->extra[index] = pack->models[entry->extraIndex];
            }
            s->models[index][0] = pack->models[6];
        } else {
            s->active[index] = 0;
        }
        break;
    }
    case 19: {
        BankTable_0001F8B0 *entry = &data_001EBAF0[s->kinds[index]];
        AssetPack_0001F8B0 *pack = (AssetPack_0001F8B0 *)func_00025700(entry->group, entry->first, 0, 0);
        if (pack) {
            s->counts[index] = 1;
            s->models[index][0] = pack->models[4];
        } else {
            s->active[index] = 0;
        }
        break;
    }
    case 21: {
        BankTable_0001F8B0 *entry = &data_001EBAF0[s->kinds[index]];
        AssetPack_0001F8B0 *pack = (AssetPack_0001F8B0 *)func_00025700(entry->group, entry->first, 0, 0);
        if (pack) {
            s->counts[index] = 1;
            s->models[index][0] = pack->models[1];
        } else {
            s->active[index] = 0;
        }
        break;
    }
    case 12: {
        AssetPack_0001F8B0 *pack = (AssetPack_0001F8B0 *)func_00025700(0xc, 0, 0, 0);
        if (pack) {
            s->counts[index] = 1;
            s->models[index][0] = pack->models[(unsigned int)index % pack->count];
        } else {
            s->active[index] = 0;
        }
        break;
    }
    }

    BankTable_0001F8B0 *entry = &data_001EBAF0[s->kinds[index]];
    for (int i = 0; i < s->counts[index]; i++) {
        if (s->active[index] && s->models[index][i]) {
            s->models[index][i]->unknown_58 = 1.0f;
            s->models[index][i]->unknown_34 = 1.0f;
            if (s->flag_6c[index]) {
                if (i != entry->extraIndex) {
                    s->models[index][i]->flags &= ~0x10;
                    s->models[index][i]->flags |= 0x10;
                }
            } else {
                s->models[index][i]->flags &= ~0x10;
            }
        }
    }
}
