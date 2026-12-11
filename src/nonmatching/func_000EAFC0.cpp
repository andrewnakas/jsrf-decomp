/* fuzzy: 99.2 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_000C1270 {
    char unknown_00[0x7c];
    Vector3 position;
};

extern Object_000C1270 *data_00257CE4;

// A vertex of the mesh: position, normal at 0x10.
struct Vertex_000EAFC0 {
    Vector3 position;
    char unknown_0c[4];
    Vector3 normal;
    char unknown_1c[8];
};

struct Mesh_00017F60 {
    Vertex_000EAFC0 *vertices;
    char unknown_04[4];
    Vector3 center;
};

struct Item_000162A0 {
    int flags;
    int value_04;
    Mesh_00017F60 *mesh;
};

struct Object_00016200 {
    void func_000162A0(Item_000162A0 *item);
};

extern Object_00016200 data_0022FCE8;

// The three corners of the quad before it is turned.
extern Vector3 data_002192E4;
extern Vector3 data_002192F0;
extern Vector3 data_002192FC;

void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
void __fastcall func_0014C5C0(Vector3 *out, const Vector3 *in, float scale);
int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);
void func_001BB670(float angle);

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

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

// The class whose table is at 0x1CEE90 (0x84 bytes; built by func_000EB160).
struct Object_000EAD20 : Node {
    void func_000EAFC0();

    char unknown_40[4];
    Vector3 position;
    float time;
    float alpha;
    char unknown_58[8];
    Item_000162A0 item;
};

// Turns the mesh of the item at 0x60 to face the object at data_00257CE4 (func_0014C7D0 of the offset) and tilts it
// by the time at 0x50 plus 8: the three corners at 0x2192E4 go through the matrix to the position, the first is the
// mesh centre, each later one is pulled to the position by its distance scaled by the same angle (func_0014C5C0);
// every normal is the offset to the object, normalised. Then hands the item to data_0022FCE8.
void Object_000EAD20::func_000EAFC0()
{
    Vertex_000EAFC0 *vertices = item.mesh->vertices;
    Vector3 offset;
    func_0014C4C0(&offset, &data_00257CE4->position, &position);
    int angle = func_0014C7D0(offset.x, offset.z);
    func_001BAA00();
    func_001BAAA0(&position.x);
    func_001BB330(angle);
    func_001BB670(time + 8.0f);
    Vector3 corners[3];
    func_001BAB20(&corners[0], &data_002192E4);
    func_001BAB20(&corners[1], &data_002192F0);
    func_001BAB20(&corners[2], &data_002192FC);
    func_001BAA50();
    item.mesh->center = corners[0];
    func_0014C410(&vertices[0].normal, &offset);
    vertices[0].position = corners[0];
    func_0014C4C0(&offset, &corners[1], &position);
    func_0014C5C0(&offset, &offset, time + 8.0f);
    func_0014C300(&corners[1], &position, &offset);
    func_0014C410(&vertices[1].normal, &offset);
    vertices[1].position = corners[1];
    func_0014C4C0(&offset, &corners[2], &position);
    func_0014C5C0(&offset, &offset, time + 8.0f);
    func_0014C300(&corners[2], &position, &offset);
    func_0014C410(&vertices[2].normal, &offset);
    vertices[2].position = corners[2];
    data_0022FCE8.func_000162A0(&item);
}
