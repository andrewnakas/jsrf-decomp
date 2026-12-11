/* const: 0x10000 */
/* const: 0x80000 */
/* const: 0x100000 */
/* const: 0x200000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

// A part of a collision mesh (0x24 bytes): two words at +0x1c and +0x20 (the owner's id and the part's flags).
struct Part_0008A530 {
    char unknown_00[0x1c];
    int unknown_1c;
    unsigned int id;
};

// A collision mesh: its parts and their count.
struct Mesh_00017F60 {
    Part_0008A530 *parts;
    unsigned int count;
};

// A collision body (0x24 bytes): its kinds and its mesh.
struct Item_000162A0 {
    unsigned int kind;
    unsigned int mask;
    Mesh_00017F60 *mesh;
    char unknown_0c[0x18];
};

struct Object_00016200 {
    void func_000162A0(Item_000162A0 *item);
    void func_00019570(Mesh_00017F60 *mesh, const Mesh_00017F60 *source);
};

extern Object_00016200 data_0022FCE8;

// The flags each of the player's mesh parts gets.
extern unsigned int data_0020DAAC[];

// The player.
struct Object_000A1C50 {
    char unknown_000[0x248];
    Mesh_00017F60 *mesh;
    Item_000162A0 body;
    char unknown_270[0x3c];
    Mesh_00017F60 *source;
    char unknown_2b0[0x9ec];
    int unknown_c9c;
    int unknown_ca0;
    Vector3 position;
    char unknown_cb0[0x18];
    int angleX;
    int angleY;
    int angleZ;
    char unknown_cd4[0x18c];
    unsigned int unknown_e60;
    char unknown_e64[0x134];
    int unknown_f98;
    int unknown_f9c;
    int unknown_fa0;
    int unknown_fa4;
    char unknown_fa8[0xc];
    int unknown_fb4;
    char unknown_fb8[0x1b0];
    int unknown_1168;

    int func_0007F4E0();
    int func_0007F520();
    void func_0008A530();
};

// Sets up the player's collision body: every mesh part gets its flag (0x20DAAC) with the player's ids (+0xca0, +0xc9c)
// in the high word and a mode (1, 2 or 3 by func_0007F4E0, +0x1168 and +0xe60) in the second byte; the body's kinds
// and mask by func_0007F520 and the counters at +0xf98 / +0xfa0 and +0xfb4. Then places the mesh at the player's
// position and angles and hands it and the body to 0x22FCE8.
void Object_000A1C50::func_0008A530()
{
    unsigned int id;
    if (func_0007F4E0()) {
        id = (unknown_ca0 << 8 | unknown_c9c) << 16 | 0x100;
    } else if (unknown_1168) {
        id = (unknown_ca0 << 8 | unknown_c9c) << 16 | 0x200;
    } else if (unknown_e60 > 0) {
        id = (unknown_ca0 << 8 | unknown_c9c) << 16 | 0x300;
    } else {
        id = (unknown_ca0 << 8 | unknown_c9c) << 16;
    }
    body.kind = 1;
    for (unsigned int i = 0; i < mesh->count; i++) {
        mesh->parts[i].unknown_1c = 0;
        mesh->parts[i].id = data_0020DAAC[i] | id;
    }
    body.mask = 0x17f3;
    if (!func_0007F520()) {
        body.kind |= 0x820000;
        body.mask |= 0x1040000;
    }
    if (unknown_fa0 < unknown_fa4) {
        body.kind |= 0x2000;
        body.mask |= 0x4000;
    }
    if (unknown_f98 < unknown_f9c) {
        body.kind |= 0x8000;
        body.mask |= 0x10000;
    }
    if (unknown_fb4 < 0 && unknown_fb4 != 10) {
        body.kind |= 0x80000;
        body.mask |= 0x100000;
    }
    body.kind |= 0x200000;
    body.mask |= 0x400000;
    func_001BA9C0();
    func_001BAAA0(&position.x);
    func_001BB2E0(angleX);
    func_001BB380(angleZ);
    func_001BB330(angleY);
    data_0022FCE8.func_00019570(mesh, source);
    data_0022FCE8.func_000162A0(&body);
    func_001BAA50();
}
