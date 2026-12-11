struct Mesh_000CE5A0;
struct Mesh_00017F60 { Mesh_000CE5A0 *model; };
struct Mesh_000CE5A0 { char unknown_00[0x1c]; int first; char unknown_20[0x20]; int second; };
struct Probe_000CE9D0 { int kind, count; Mesh_00017F60 *mesh; int unused; };
struct Item_000162A0;
struct Object_00016200 {
    void func_00019570(Mesh_00017F60 *, const Mesh_00017F60 *);
    void func_000162A0(Item_000162A0 *);
};
extern Object_00016200 data_0022FCE8;
extern Mesh_00017F60 data_00216580, data_002165BC;
struct Game { void *func_000128C0(int); };
extern Game *data_0022FCE0;
struct Player_000D4860 { char unknown_00[0xe60]; unsigned int count; };
struct Object_000C5B50 { char unknown_00[0xa4]; unsigned int flags; };
struct Object_00047470 { void func_000480C0(unsigned int); };
struct Models_000CED90 { Object_00047470 *body; };
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
struct Object_000CE9D0 {
    char unknown_00[4]; Object_000C5B50 *owner; int state;
    char unknown_0c[0x4c]; Models_000CED90 *models;
    char unknown_5c[0x48]; Probe_000CE9D0 probe;
    char unknown_b4[0x14]; Probe_000CE9D0 first;
    char unknown_d8[0x14]; Probe_000CE9D0 second;
    void func_000CE5A0();
};

// Selects collision probe masks and refreshes the posed meshes while the owner's flag is set.
void Object_000CE9D0::func_000CE5A0()
{
    unsigned int flags = owner->flags;
    if ((flags & 0x1000000) && !(flags & 0x4000000)) {
        Player_000D4860 *player = (Player_000D4860 *)data_0022FCE0->func_000128C0(0x2c);
        int occupied = 0;
        if (player && player->count > 0) occupied = 1;
        if (!occupied) {
            probe.kind = 0x10;
            probe.mesh->model->first = 4;
            probe.mesh->model->second = 4;
        } else {
            probe.kind = 2;
            probe.mesh->model->first = 1;
            probe.mesh->model->second = 1;
        }
        data_0022FCE8.func_00019570((Mesh_00017F60 *)probe.mesh, &data_00216580);
        data_0022FCE8.func_000162A0((Item_000162A0 *)&probe);
        if (state == 6 || state == 5) {
            func_001BA9C0();
            models->body->func_000480C0(0xf);
            data_0022FCE8.func_00019570((Mesh_00017F60 *)first.mesh, &data_002165BC);
            models->body->func_000480C0(0x13);
            data_0022FCE8.func_00019570((Mesh_00017F60 *)second.mesh, &data_002165BC);
            func_001BAA50();
            if (state == 6) {
                data_0022FCE8.func_000162A0((Item_000162A0 *)&first);
                data_0022FCE8.func_000162A0((Item_000162A0 *)&second);
            }
        }
    } else probe.unused = 0;
}
