/* fuzzy: 96.9 */
/* sym: ??1Object_00062390@@UAE@XZ = 0x00062390 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_00062390@@UAEXXZ = 0x00062F50 */
/* sym: ?func_00011C80@Object_00062390@@UAEXH@Z = 0x00064E30 */
/* sym: ?func_00011C90_2@Object_00062390@@UAEXXZ = 0x0005FD70 */
/* sym: ?func_00011C80_1@Object_00062390@@UAEXH@Z = 0x00060200 */
/* sym: ?func_00011C90_6@Object_00062390@@UAEXXZ = 0x0005FD90 */
/* sym: ?func_00011C80_3@Object_00062390@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_00062390@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_00062390@@UAEXH@Z = 0x000B3DE0 */
// Retail's bytes come out exactly when data_00251DC0 is a file-static of this unit; units define no data, so it is
// extern here and the order of a load and a store differs:
// retail reads +0x1554 before the load of the word, ours after.
extern unsigned int data_00251DC0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    char unknown_04[0x40];
};

struct VertexBuffer_00062390 {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

struct Particle_00062390 {
    char unknown_00[0x78];
    void *trail;
};

struct Object_00062390 : Node {
    virtual ~Object_00062390();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int unknown_044;
    VertexBuffer_00062390 *vertexBuffer;
    char unknown_04c[0x20];
    void *buf_6c;
    void *buf_70;
    void *buf_74;
    void *buf_78;
    void *buf_7c;
    void *buf_80;
    void *buf_84;
    void *buf_88;
    void *buf_8c;
    char unknown_090[0x338];
    int particleCount;
    char unknown_3cc[0x1108];
    Particle_00062390 **particles;
    void *buf_14d8;
    void *buf_14dc;
    char unknown_14e0[0x74];
    unsigned int size;
};

// Destructor: frees all particles and their trail buffers, deletes internal arrays (+0x14d4..+0x14dc, +0x6c..+0x8c),
// releases the vertex buffer (+0x48) until refcount reaches 0, and subtracts `size` from data_00251DC0.
Object_00062390::~Object_00062390()
{
    for (int i = 0; i < particleCount; i++) {
        Particle_00062390 *particle = particles[i];
        if (particle) {
            if (particle->trail) {
                operator delete(particle->trail);
            }
            operator delete(particle);
        }
    }
    if (particles) {
        operator delete(particles);
    }
    if (buf_14d8) {
        operator delete(buf_14d8);
    }
    if (buf_14dc) {
        operator delete(buf_14dc);
    }
    if (buf_6c) {
        operator delete(buf_6c);
    }
    if (buf_70) {
        operator delete(buf_70);
    }
    if (buf_74) {
        operator delete(buf_74);
    }
    if (buf_78) {
        operator delete(buf_78);
    }
    if (buf_7c) {
        operator delete(buf_7c);
    }
    if (buf_80) {
        operator delete(buf_80);
    }
    if (buf_84) {
        operator delete(buf_84);
    }
    if (buf_88) {
        operator delete(buf_88);
    }
    if (buf_8c) {
        operator delete(buf_8c);
    }
    if (vertexBuffer) {
        while (vertexBuffer->slot2()) {
        }
    }
    data_00251DC0 = data_00251DC0 - size;
}
