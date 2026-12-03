/* sym: ??0Object_00109B60@@QAE@PAUNode@@HIH@Z = 0x00109900 */
/* sym: ??1Object_00109B60@@UAE@XZ = 0x00109B60 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_00109B60@@UAEXXZ = 0x0010A0E0 */
/* sym: ?func_00011C80@Object_00109B60@@UAEXH@Z = 0x00109B70 */
/* sym: ?func_00011C90_2@Object_00109B60@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_00109B60@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_6@Object_00109B60@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_8@Object_00109B60@@UAEXXZ = 0x000AECC0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00107FE0 {
    int func_001084E0(int index);
    int func_00107AB0();
};

void *func_00025700(unsigned int index, int first, int second, int third);

struct Part_00109900 {
    char unknown_00[0x10];
    unsigned int material;
    char unknown_14[0xc];
};

struct Mesh_00109900 {
    char unknown_00[0xc];
    Part_00109900 *parts;
    unsigned int partCount;
    char unknown_14[0x58];
};

struct Model_00109900 {
    char unknown_00[8];
    Mesh_00109900 *meshes;
    char unknown_0c[0x10];
    unsigned int meshCount;
    char unknown_20[4];
    unsigned int flags;
};

struct Device_00251D6C {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void __stdcall slot110(unsigned int stage, int kind, unsigned int value);
};

extern Device_00251D6C *data_00251D6C;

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

// A direct child of Node (table 0x1D2060, constructor func_00109900, destructor func_00109B60).
struct Object_00109B60 : Node {
    Object_00109B60(Node *owner, int id, unsigned int flags, int ownerId);
    virtual ~Object_00109B60();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_6();
    virtual void func_00011C90_8();

    int unknown_040;
    Model_00109900 *models[12];
    int value;
    int current;
    int target;
    int special;
    int view;
    int unknown_088;
    unsigned int state;
    unsigned int timer;
    float alpha;
    float frameAlpha;
    float grow;
    int pulseCount;
    float scale;
    Vector3 position;
    int ownerId;
};

// Initialises the rank badge node: loads its 12 models from bank 0xa, clears flag 8 and sets material color 0xffffff
// on every part, and seeds the badge value and view from the owner.
Object_00109B60::Object_00109B60(Node *owner, int id, unsigned int flags, int ownerId)
    : Node(owner, id, flags)
{
    this->ownerId = ownerId;
    for (int i = 0; i < 12; i++) {
        models[i] = 0;
    }
    state = 0;
    value = 0;
    special = -1;
    timer = 0;
    alpha = 255.0f;
    frameAlpha = 255.0f;
    position.x = -32.0f;
    position.y = 24.0f;
    position.z = 1220.0f;
    Object_00107FE0 *object = (Object_00107FE0 *)data_0022FCE0->func_000128C0(this->ownerId);
    target = current = value = object->func_001084E0(12);
    view = object->func_00107AB0();
    scale = 1.0f;
    models[0] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x41);
    models[1] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x3e);
    models[2] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x3f);
    models[3] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x40);
    models[4] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x42);
    models[5] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x43);
    models[6] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x44);
    models[7] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x3d);
    models[10] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x3b);
    models[11] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x47);
    models[8] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x45);
    models[9] = (Model_00109900 *)func_00025700(0xa, 0, 1, 0x46);
    for (int i = 0; i < 12; i++) {
        if (models[i]) {
            models[i]->flags &= ~8;
            for (unsigned int j = 0; j < models[i]->meshCount; j++) {
                for (unsigned int k = 0; k < models[i]->meshes[j].partCount; k++) {
                    data_00251D6C->slot110(models[i]->meshes[j].parts[k].material, 4, 0xffffff);
                }
            }
        }
    }
}
