/* sym: ?func_00011C90@Object_000ACFB0@@UAEXXZ = 0x000AD7C0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int index);
};

extern Object_0006A960 data_0020C6C0;

struct MeshAInner_000AD7C0 {
    Vector3 pos;
    int unknown_0c;
    Vector3 vel;
};

struct Mesh_00017F60 {
    MeshAInner_000AD7C0 *ptr;
    char unknown_04[0x14];
};

struct MeshBInner_000AD7C0 {
    Vector3 verts[8];
    Vector3 vel;
};

struct Mesh_000181F0 {
    MeshBInner_000AD7C0 *ptr;
    char unknown_04[0x14];
};

struct Item_000162A0 {
    int flags;
    int kind;
    void *mesh;
    char unknown_0c[0x18];
};

struct Item_00016200 {
    int unknown_00[2];
};

struct Object_00016200 {
    void func_00016240(Item_00016200 *item);
    void func_000162A0(Item_000162A0 *item);
    void func_00016320(Item_000162A0 *item);
    void func_00017F60(Mesh_00017F60 *mesh);
    void func_000181F0(Mesh_000181F0 *mesh);
    void func_0001D940(void **reference);
};

extern Object_00016200 data_0022FCE8;

float __fastcall func_0014C6F0(const Vector3 *vector);
void func_001BA8A0();
void func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int order);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    unsigned int flags;
    int id;
    char unknown_0c[0x34];

    Node *func_00011BD0();
};

struct Path_000AD7C0 {
    int unknown_00;
    unsigned int count;
};

struct Object_000ACFB0;
struct Object_000B4A70;

struct Object_000B45A0 : Node {
    char unknown_040[0xfc];
    Path_000AD7C0 *paths[4];

    void func_000B46E0(Object_000ACFB0 *object);
};

struct Object_000ACFB0 : Node {
    virtual ~Object_000ACFB0();
    virtual void func_00011C90();

    int unknown_040;
    int zone_44;
    char unknown_048[8];
    float pos_50[3];
    int rot_5c[3];
    float vec_68[3];
    float vec_74[3];
    char unknown_080[0x1c];
    Vector3 vel_9c;
    char unknown_0a8[0x4c];
    unsigned int state_f4;
    unsigned int timer_f8;
    int soundBank_fc;
    int soundHandle_100;
    int unknown_104;
    void **ref_108;
    Item_00016200 itemC_10c;
    Item_000162A0 itemA_114;
    Mesh_00017F60 meshA_138;
    Vector3 *boxVerts_150;
    Item_000162A0 itemB_154;
    Mesh_000181F0 meshB_178;
    unsigned int flags_190;
    int unknown_194;
    int sound_198;
    char unknown_19c[8];
    float speed_1a4;
    int active_1a8;
    int unknown_1ac;
    unsigned int flags_1b0;
    int seg_1b4;
    int pathIdx_1b8;
    float time_1bc;
    int unknown_1c0;
    float offset_1c4;
    char unknown_1c8[0x18];
    float pos_1e0[3];
    int rot_1ec[3];
    char unknown_1f8[0xc];
    float vec_204[3];
    float vec_210[3];

    void func_000ACDB0(Object_000B45A0 *path);
    void func_000ACE60(Object_000B45A0 *path);
    void func_000ACEF0(Object_000B4A70 *path);
    void func_000AD2D0();
    void func_000AD340();
    void func_000B4090(int id);
};

// Slot 1: steps the vehicle/mover state machine (states 0..6), computes frame velocity, updates zone/collision
// meshes (func_00017F60 / func_000162A0 / func_0001D940), and transforms the optional 8-vertex box mesh.
void Object_000ACFB0::func_00011C90()
{
    if (!active_1a8) {
        return;
    }

    for (int i = 0; i < 3; i++) {
        pos_50[i] = pos_1e0[i];
        rot_5c[i] = rot_1ec[i];
        vec_68[i] = vec_204[i];
        vec_74[i] = vec_210[i];
    }

    Object_000B45A0 *owner = (Object_000B45A0 *)func_00011BD0();
    switch (state_f4) {
    case 0:
        func_000AD2D0();
        state_f4 = 1;
        if (meshA_138.ptr) {
            itemA_114.kind = 3;
            itemA_114.flags = 0x800;
            itemA_114.mesh = &meshA_138;
        }
        if (boxVerts_150) {
            itemB_154.kind = 3;
            itemB_154.flags = 0x10;
            itemB_154.mesh = &meshB_178;
        }
    case 1:
        owner->func_000B46E0(this);
        if (flags_1b0 & 0x4000000) {
            for (int i = 0; i < 3; i++) {
                pos_50[i] = pos_1e0[i];
            }
            flags_1b0 &= ~0x4000000;
        }
        time_1bc += speed_1a4;
        if (time_1bc >= (float)owner->paths[pathIdx_1b8]->count - offset_1c4) {
            time_1bc = 0.0f;
            seg_1b4 = 0;
            offset_1c4 = 0.0f;
            pathIdx_1b8 = 0;
            if (flags_190 & 0x40000000) {
                state_f4 = 6;
                break;
            }
        }
        func_000AD340();
        break;
    case 2:
        func_000ACEF0((Object_000B4A70 *)owner);
        if (!(flags_1b0 & 0x80000000)) {
            state_f4 = 1;
            pathIdx_1b8 = (pathIdx_1b8 == 0);
        }
        break;
    case 3:
        func_000ACDB0(owner);
        if (!(flags_1b0 & 0x40000000)) {
            flags_1b0 |= 0x10000000;
            state_f4 = 4;
            timer_f8 = 0;
        }
        break;
    case 4:
        if (++timer_f8 > 600) {
            if (sound_198 != -1) {
                soundHandle_100 = func_000BA800(soundBank_fc, 1, sound_198, pos_1e0, soundHandle_100);
            }
            timer_f8 = 0;
        }
        break;
    case 5:
        func_000ACE60(owner);
        if (!(flags_1b0 & 0x8000000)) {
            state_f4 = 1;
        }
        break;
    case 6:
        ((Object_000ACFB0 *)owner)->func_000B4090(id);
        break;
    }

    vel_9c.x = pos_1e0[0] - pos_50[0];
    vel_9c.y = pos_1e0[1] - pos_50[1];
    vel_9c.z = pos_1e0[2] - pos_50[2];
    zone_44 = data_0020C6C0.func_0006AAA0((Vector3 *)pos_1e0, zone_44);
    data_0022FCE8.func_00017F60(&meshA_138);
    meshA_138.ptr->pos.x = pos_1e0[0];
    meshA_138.ptr->pos.y = pos_1e0[1];
    meshA_138.ptr->pos.z = pos_1e0[2];
    meshA_138.ptr->vel = vel_9c;
    data_0022FCE8.func_000162A0(&itemA_114);
    func_001BA9C0();
    func_001BA8A0();
    func_001BAAA0(pos_50);
    func_001BAC50(rot_5c, 0);
    data_0022FCE8.func_0001D940(ref_108);
    if (boxVerts_150 && func_0014C6F0(&vel_9c) >= 2.0f) {
        for (int i = 0; i < 8; i++) {
            func_001BAB20(&meshB_178.ptr->verts[i], &boxVerts_150[i]);
        }
        meshB_178.ptr->vel = vel_9c;
        data_0022FCE8.func_000181F0(&meshB_178);
        data_0022FCE8.func_00016320(&itemB_154);
    }
    func_001BAA50();
    data_0022FCE8.func_00016240(&itemC_10c);
}
