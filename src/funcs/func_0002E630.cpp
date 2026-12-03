/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
struct Frame_000479D0;

struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 1 builds it from model data, slot 2 sets flag 0x10 first.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0x20];
    unsigned int flags;
    char unknown_28[0x10];
    float unknown_38;
    float unknown_3c;
    char unknown_40[0x18];
    float unknown_58;
    char unknown_5c[4];
    void *unknown_60;
    char unknown_64[0x10];
};

// One entry of a model pack: where its chunk is, where the next entry is, and the chunk's size.
struct Entry_0002E630 {
    int offset;
    int next;
    unsigned int size;
};

// A model pack as loaded: how many entries, then the first entry at +0x10.
struct Pack_0002E630 {
    int unknown_00;
    unsigned int count;
    char unknown_08[8];
    Entry_0002E630 first;
};

// Object 0x1de2: a value per keyboard model at +0x26ac and the keyboard models at +0x28dc.
struct Scene_00121880 {
    char unknown_0000[0x26ac];
    void *values[0x8c];
    Object_00047470 *keys[0x8c];
};

struct Object_000265A0 {
    void func_0002E630(Pack_0002E630 *pack);
};

// Makes a model (built by slot 1, flag 0x40, +0x58 = 1, its value from +0x26ac) at +0x28dc of object 0x1de2 for every
// non-empty entry of the pack (keyboard1.dat); empty entries clear it. Does not use `this`.
void Object_000265A0::func_0002E630(Pack_0002E630 *pack)
{
    Scene_00121880 *scene = (Scene_00121880 *)data_0022FCE0->func_000128C0(0x1de2);
    Entry_0002E630 *entry = &pack->first;
    for (unsigned int i = 0; i < pack->count; i++) {
        Entry_0002E630 *current = entry;
        entry = (Entry_0002E630 *)((char *)pack + current->next);
        if (current->size > 0) {
            char *data = (char *)pack + current->offset + 0x10;
            char *chunk = (char *)pack + current->offset;
            func_0006E970((Header_0006E970 *)chunk, (Entry_0006E970 *)data);
            scene->keys[i] = new Object_00047470;
            scene->keys[i]->flags &= ~0x40;
            scene->keys[i]->flags |= 0x40;
            scene->keys[i]->unknown_58 = 1.0f;
            scene->keys[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
            scene->keys[i]->unknown_60 = scene->values[i];
        } else {
            scene->keys[i] = 0;
        }
    }
}
