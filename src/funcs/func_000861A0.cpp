struct Vector3 {
    float x;
    float y;
    float z;
};

struct Face_000E4540;
struct Edge_000E4540;

struct Hit_00018260 {
    Face_000E4540 *faces;
    unsigned int faceCount;
    Edge_000E4540 *edges;
    unsigned int edgeCount;
};

struct Model_00018260 {
    void *unknown_00;
    unsigned int count;
    int unknown_08;
    int unknown_0c;
    int unknown_10;
    unsigned int unknown_14;
    int unknown_18;
    int unknown_1c;
    int unknown_20;
};

struct Hit_000856D0;
struct Hits_000C4C60;
struct Contact_000C4A90;

struct Object_00016200 {
    int func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit, int mask,
                      int argument, int flags);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

extern Object_00016200 data_0022FCE8;

struct Object_000149B0 {
    void func_000149F0(int value);
};

struct Object_00014A80 : Object_000149B0 {
};

extern Object_00014A80 data_001EB938;

void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);

struct Object_00086060 {
    char unknown_000[0x48];
    Vector3 first;
    Vector3 second;
    char unknown_060[0x18];
    Vector3 velocity;
    char unknown_084[8];
    float unknown_08c;
    char unknown_090[0xc];
    unsigned int flags;
    char unknown_0a0[0x88];
    Model_00018260 model;
    char unknown_14c[0x24];

    void func_000856D0(Hit_000856D0 *hit, int kind);
    void func_000861A0();
};

// Moves the object from its last point (0x48) to its new one (0x54): when its model has faces or edges and the
// sweep (radius 3.5) hits, the nearest contact goes to func_000856D0 (kind 1 for a face) and flag 4 clears with
// data_001EB938's func_000149F0(0); otherwise, unless flag 0x20 is set, the step becomes the direction at 0x78 and
// its length the value at 0x8c. Then the new point becomes the last one.
void Object_00086060::func_000861A0()
{
    Contact_000C4A90 *nearest = 0;
    Hit_00018260 hit;
    int kind;
    int touched = 0;
    if ((model.count > 0 || model.unknown_14 > 0) &&
        data_0022FCE8.func_0001BE50(&model, &first, &second, 3.5f, &hit, 0xffff, 0, -1))
    {
        kind = !data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hit, &nearest);
        touched = 1;
    }
    else if (!(flags & 0x20))
    {
        func_0014C4C0(&velocity, &second, &first);
        unknown_08c = func_0014C460(&velocity, &velocity);
    }
    if (touched)
    {
        func_000856D0((Hit_000856D0 *)nearest, kind);
        if (flags & 4)
        {
            flags &= ~4;
            data_001EB938.func_000149F0(0);
        }
    }
    model.unknown_1c = 0;
    first = second;
    model.unknown_0c = 0;
}
