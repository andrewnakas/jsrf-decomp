/* fuzzy: 97.6 */
/* sym: ?func_000F51A0@Object_000E2F60@@UAEXXZ = 0x000E2BF0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Three angles.
struct Rotation_000E2BF0 {
    int x;
    int y;
    int z;
};

struct Mesh_00017F60;

struct Object_00016200 {
    Mesh_00017F60 *func_00019680(const Mesh_00017F60 *mesh);
};

struct Object_0003E750 {
    int func_0003EE90(void *effect, int first, int second, int third, float scale, int kind, int owner, int fourth);
    void func_0003F410(int effect, int value);
};

struct Object_00046670 {
    float func_000466C0(Vector3 *position, int index);
};

extern Object_00016200 data_0022FCE8;
extern Object_0003E750 data_002314B0;
extern Object_00046670 data_001F93C8;
extern Mesh_00017F60 data_002186D0;
extern char data_00218550[];

struct Node {
    virtual ~Node();

    unsigned int flags;
    int id;
    char unknown_0c[0x38];
};

// The object the factories of the table at 0x215D68 serve: its flags at 0xa4.
struct Desc_000E2BF0 : Node {
    char unknown_44[0x60];
    unsigned int flags_a4;
};

struct Desc_000E5380;

// The link of a chain (the second base, at 0x44).
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
};

// The child of Node whose table is at 0x1CF220 (0x200 bytes), a link of the chain at 0x44.
struct Object_000F55E0 : Node, Object_000C60C0 {
    virtual void func_000F51A0();

    Vector3 position_48;
    Rotation_000E2BF0 rotation;
    int unknown_060;
    int unknown_064;
    char unknown_068[0x20];
    float height;
    char unknown_08c[0x4];
    unsigned int flags_90;
    char unknown_094[0x8];
    int unknown_09c;
    int unknown_0a0;
    char unknown_0a4[0xc];
    Desc_000E2BF0 *owner;
    char unknown_0b4[0x8];
    int unknown_0bc;
    char unknown_0c0[0xc];
    Vector3 position_cc;
    int unknown_0d8;
    char unknown_0dc[0x30];
    int unknown_10c;
    float unknown_110;
    float unknown_114;
    char unknown_118[0x8];
    Vector3 position;
    int value_12c;
    char unknown_130[0x10];
    int unknown_140;
    int unknown_144;
    char unknown_148[0xc];
    int unknown_154;
    int unknown_158;
    int unknown_15c;
    char unknown_160[0x8];
    int mode;
    int unknown_16c;
    int phase;
    char unknown_174[0x4];
    int unknown_178;
    Mesh_00017F60 *item;
    const Mesh_00017F60 *mesh;
    char unknown_184[0x44];
    int unknown_1c8;
    int unknown_1cc;
    Mesh_00017F60 *item_1d0;
    char unknown_1d4[0x18];
    int effect;
    char unknown_1f0[0x10];
};

// The Object_000F55E0 child whose table is at 0x1CEAC0 (0x204 bytes), built by the factory func_000E2F60.
struct Object_000E2F60 : Object_000F55E0 {
    virtual void func_000F51A0();

    int unknown_200;
};

// Slot 16: when the owner has flag 0x4000 at 0xa4, an effect; then the placement's position and angle become the
// current ones, the counters clear, flag 0x1000 at 0x90, state 3 at 0x200, the mesh at 0x2186D0 and the ground
// height under the position (func_000466C0) at 0x88.
void Object_000E2F60::func_000F51A0()
{
    if (owner->flags_a4 & 0x4000)
    {
        effect = data_002314B0.func_0003EE90(data_00218550, -1, -1, 1, 1.0f, 1, id, -1);
        data_002314B0.func_0003F410(effect, 0);
    }
    position_cc = position;
    position_48 = position;
    rotation.z = 0;
    rotation.x = 0;
    unknown_16c = 0;
    mode = 0;
    phase = 0;
    unknown_140 = 0;
    unknown_144 = 0;
    unknown_154 = 0;
    unknown_15c = 0;
    unknown_158 = 0;
    unknown_178 = 0;
    unknown_10c = 0;
    unknown_060 = 0;
    unknown_0a0 = 0;
    unknown_0d8 = 0;
    unknown_09c = 0;
    rotation.y = value_12c;
    unknown_0bc = 1;
    unknown_064 = 0;
    unknown_110 = 1.0f;
    unknown_114 = 1.0f;
    flags_90 |= 0x1000;
    unknown_200 = 3;
    item = data_0022FCE8.func_00019680(&data_002186D0);
    mesh = &data_002186D0;
    item_1d0 = item;
    unknown_1c8 = 2;
    unknown_1cc = 1;
    height = data_001F93C8.func_000466C0(&position_48, -1);
}
