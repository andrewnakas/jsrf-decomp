/* fuzzy: 99.5 */
extern "C" void *memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual int __stdcall slot54(int kind, unsigned int length, int usage, int format, void **buffer);
};

extern Device_00251D6C *data_00251D6C;
// Retail's bytes come out exactly when data_00251DC0 is a file-static of this unit; units define no data, so it is
// extern here and the order of a load and a store differs:
// retail stores the word after the store to +0x170, ours before.
extern unsigned int data_00251DC0;
extern int data_001FB7D0;

// What the entry's buffers hold, by size.
struct Vertex16_0005F6B0 {
    char unknown_00[0x10];
};

struct Vertex32_0005F6B0 {
    char unknown_00[0x20];
};

struct Quad_0005F6B0 {
    char unknown_00[0x50];
};

struct Strip_0005F6B0 {
    char unknown_00[0x90];
};

struct Particle_0005F6B0;

// The description part this needs (0x66c bytes at +0x17c): the particle count and the mode.
struct Desc_0005F6B0 {
    char unknown_000[0x24c];
    unsigned int count;
    char unknown_250[0x14];
    int mode;
    char unknown_268[0x404];
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

    char unknown_04[0x40];
};

// An entry (table 0x1CB040, destructor 0x62390; 0x1558 bytes).
struct Object_00062390 : Node {
    virtual ~Object_00062390();

    int unknown_044;
    void *buffer;
    char unknown_04c[0x20];
    Vertex16_0005F6B0 *points;
    Vertex32_0005F6B0 *lines;
    Quad_0005F6B0 *quads;
    Strip_0005F6B0 *strips;
    int *order;
    int *ages;
    int *frames;
    Vector3 *velocities;
    unsigned char *alive;
    char unknown_090[0xd8];
    int current;
    char unknown_16c[4];
    int serial;
    char unknown_174[8];
    Desc_0005F6B0 desc;
    char unknown_7e8[0xcec];
    Particle_0005F6B0 **particles;
    Vector3 *previous;
    int *slots;
    char unknown_14e0[0x64];
    float nearDistance;
    float farDistance;
    char unknown_154c[8];
    unsigned int size;

    void func_0005F6B0();
};

// Allocates the entry's buffers for desc.count particles: adds its size to the total at 0x251DC0, takes the next
// serial from 0x1FB7D0 (wrapping to 0 past the top), allocates the cleared particle, previous-position and slot
// arrays, then by mode: 0 a 0x42 buffer of count bytes from the device and 16-byte points, 1 a 0x142 buffer of count * 6
// bytes and 144-byte strips, 2 32-byte lines and 80-byte quads (not cleared). Then the cleared order, age and frame
// arrays, the velocities (not cleared) and the alive flags; the distances become 800 and 1200 and no particle is
// current.
void Object_00062390::func_0005F6B0()
{
    data_00251DC0 += size;
    int next = data_001FB7D0;
    serial = next++;
    data_001FB7D0 = next;
    if (next < 0) {
        data_001FB7D0 = 0;
    }
    particles = (Particle_0005F6B0 **)operator new(desc.count * sizeof(Particle_0005F6B0 *));
    memset(particles, 0, desc.count * sizeof(Particle_0005F6B0 *));
    previous = (Vector3 *)operator new(desc.count * sizeof(Vector3));
    memset(previous, 0, desc.count * sizeof(Vector3));
    slots = (int *)operator new(desc.count * sizeof(int));
    memset(slots, 0, desc.count * sizeof(int));
    switch (desc.mode) {
    case 0:
        data_00251D6C->slot54(0x42, desc.count, 0, 0, &buffer);
        points = (Vertex16_0005F6B0 *)operator new(desc.count * sizeof(Vertex16_0005F6B0));
        memset(points, 0, desc.count * sizeof(Vertex16_0005F6B0));
        break;
    case 1:
        data_00251D6C->slot54(0x142, desc.count * 6, 0, 0, &buffer);
        strips = (Strip_0005F6B0 *)operator new(desc.count * sizeof(Strip_0005F6B0));
        memset(strips, 0, desc.count * sizeof(Strip_0005F6B0));
        break;
    case 2:
        lines = (Vertex32_0005F6B0 *)operator new(desc.count * sizeof(Vertex32_0005F6B0));
        memset(lines, 0, desc.count * sizeof(Vertex32_0005F6B0));
        quads = (Quad_0005F6B0 *)operator new(desc.count * sizeof(Quad_0005F6B0));
        break;
    }
    order = (int *)operator new(desc.count * sizeof(int));
    memset(order, 0, desc.count * sizeof(int));
    ages = (int *)operator new(desc.count * sizeof(int));
    memset(ages, 0, desc.count * sizeof(int));
    frames = (int *)operator new(desc.count * sizeof(int));
    memset(frames, 0, desc.count * sizeof(int));
    velocities = (Vector3 *)operator new(desc.count * sizeof(Vector3));
    alive = (unsigned char *)operator new(desc.count);
    memset(alive, 0, desc.count);
    nearDistance = 800.0f;
    farDistance = 1200.0f;
    current = -1;
}
