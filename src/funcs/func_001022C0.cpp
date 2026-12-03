/* sym: ??0Object_00102480@@QAE@PAUNode@@HIHHHPAUVector3@@@Z = 0x001022C0 */
/* sym: ??1Object_00102480@@UAE@XZ = 0x00102480 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??0Object_000FBFD0@@QAE@PAUNode@@HIHPAHIH@Z = 0x000FBFD0 */
/* sym: ?func_00011C90@Object_00102480@@UAEXXZ = 0x00102700 */
/* sym: ?func_00011C80@Object_00102480@@UAEXH@Z = 0x00102490 */
/* sym: ?func_00011C90_8@Object_00102480@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_00102480@@UAEXH@Z = 0x000B3DE0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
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


struct Game {
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);
int func_0003BF40(Vector3 *position);

extern Vector3 data_00220A58;

// The node 0xFBFD0 builds (table 0x1D1B68); 0xAC bytes.
struct Object_000FBFD0 : Node {
    Object_000FBFD0(Node *owner, int id, unsigned int flags, int value, int *result, unsigned int color, int mode);

    char unknown_40[0x6c];
};

// A direct child of Node (table 0x1D1DD0, destructor func_00102480).
struct Object_00102480 : Node {
    Object_00102480(Node *owner, int id, unsigned int flags, int owner2, int mode, int value, Vector3 *position);
    virtual ~Object_00102480();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int unknown_040;
    int unknown_044;
    Vector3 position;
    int owner;
    int mode;
    int value;
    Vector3 start;
    Vector3 end;
    int values[9];
    void *sprite;
    float fade;
    int state;
    int unknown_a8;
    int other;
    int finished;
};

// Keeps the owner id at 0x54, the mode at 0x58 and the value at 0x5c. The start at 0x60 is the given position in mode
// 0 and func_0003BF40's in the other modes (zero when there is none) and is copied to 0x6c; clears 0x44, 0x78 to 0x98,
// 0xa4, 0xa8 and the flag at 0xb0, takes the position from 0x220A58 and a free id (func_000128E0(0x1208, 0x1288)) at
// 0xac. Mode 0 takes sprite 0x78 and mode 1 sprite 0x79 (set 1 of bank 0xa) at 0x9c, and each builds an
// Object_000FBFD0 under itself with that id, reporting into 0xb0: with the value in mode 0, 0x27 in mode 1.
Object_00102480::Object_00102480(Node *owner, int id, unsigned int flags, int owner2, int mode, int value,
                                 Vector3 *position)
    : Node(owner, id, flags)
{
    this->owner = owner2;
    this->mode = mode;
    this->value = value;
    if (mode == 0) {
        if (position) {
            start.x = position->x;
            start.y = position->y;
            start.z = position->z;
        } else {
            start.x = 0.0f;
            start.y = 0.0f;
            start.z = 0.0f;
        }
    } else if (!func_0003BF40(&start)) {
        start.x = 0.0f;
        start.y = 0.0f;
        start.z = 0.0f;
    }
    end.x = start.x;
    end.y = start.y;
    end.z = start.z;
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
    values[4] = 0;
    values[5] = 0;
    values[6] = 0;
    values[7] = 0;
    values[8] = 0;
    unknown_044 = 0;
    this->position.x = data_00220A58.x;
    this->position.y = data_00220A58.y;
    this->position.z = data_00220A58.z;
    state = 0;
    unknown_a8 = 0;
    finished = 0;
    other = data_0022FCE0->func_000128E0(0x1208, 0x1288);
    switch (this->mode) {
    case 0:
        sprite = func_00025700(0xa, 0, 1, 0x78);
        new Object_000FBFD0(this, other, 0x100, this->value, &finished, 0, -1);
        break;
    case 1:
        sprite = func_00025700(0xa, 0, 1, 0x79);
        new Object_000FBFD0(this, other, 0x100, 0x27, &finished, 0, -1);
        break;
    }
}
