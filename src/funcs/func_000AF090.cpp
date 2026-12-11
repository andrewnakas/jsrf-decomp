/* sym: ??0Object_000AF790@@QAE@PAUNode@@HIPAUParams_000BAC60@@@Z = 0x000AF090 */
/* sym: ??1Object_000AF790@@UAE@XZ = 0x000AF790 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_000AF790@@UAEXXZ = 0x000AF860 */
/* sym: ?func_00011C90_1@Object_000AF790@@UAEXXZ = 0x000AFA90 */
/* sym: ?func_00011C80@Object_000AF790@@UAEXH@Z = 0x000AFD40 */
/* sym: ?func_00011C90_2@Object_000AF790@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_3@Object_000AF790@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_1@Object_000AF790@@UAEXH@Z = 0x000AE660 */
/* sym: ?func_00011C80_3@Object_000AF790@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000AF790@@UAEXH@Z = 0x000B3DE0 */
extern "C" void *memset(void *destination, int value, unsigned int size);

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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    Vector3 scale;
    unsigned int model;
};

struct TempParams_000AF090 {
    Params_000BAC60 params;
    int kind;
    int unused;
};

struct Entry_000AF090 {
    int unknown_00;
    int modelKey;
    int recordKey;
    unsigned int count;
    Vector3 offset;
    Vector3 childOffset;
    Vector3 childTurn;
    int extraKey;
    int sound;
    int unknown_3c;
};

struct Record_000AF090 {
    int kind;
    unsigned int value;
    Vector3 shift;
    Vector3 turn;
};

struct Shape_000AF090 {
    char unknown_00[0x60];
    float radius;
};

struct Model_000AF090 {
    int unknown_00[2];
    Shape_000AF090 *shape;
};

struct First_000AF090 {
    char unknown_00[0x6c];
    int kind;
    int unknown_70;
};

struct Second_000AF090 {
    char unknown_00[0xc];
    float radius;
    char unknown_10[0xc];
    int kind;
    int unknown_20;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000A9760 {
    void func_000A9760(int index, int first, unsigned int flag, int second);
};

struct Object_000ACD40 {
    void func_000ACCE0(int index, int first, unsigned int flag, int second);
};

struct Object_000BCED0 {
    void func_000BCE60(int index, int first, unsigned int flag, int second);
};

void *__cdecl operator new(unsigned int size);
void *func_00025700(unsigned int index, int first, int second, int third);
int func_000BA290(Node *owner, unsigned int kind, Params_000BAC60 *placements, unsigned int count);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_001BB410(Vector3 *out);
void func_001BB9C0(int *angles, int unused);

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD7B0).
struct Object_000AF790 : Node {
    Object_000AF790(Node *owner, int id, unsigned int flags, Params_000BAC60 *placement);
    virtual ~Object_000AF790();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    int unknown_40;
    int unknown_44;
    int unknown_48;
    int state;
    Params_000BAC60 placement;
    Entry_000AF090 entry;
    int cell;
    float height;
    int visible;
    int ready;
    int bank;
    int handle;
    Model_000AF090 *model;
    Vector3 position;
    int angles[3];
    char unknown_0ec[0x24];
    Vector3 velocity;
    Record_000AF090 *records;
    int *ids;
    int id0;
    unsigned int count0;
    int id2;
    unsigned int count2;
    int id7;
    unsigned int count7;
    float radius;
    int alpha;
    char unknown_144[0x4c];
    void *extra;
    char unknown_194[0x24];
    First_000AF090 *first;
    int firstCount;
    char unknown_1c0[0x34];
    Second_000AF090 *second;
    int secondCount;
};

inline void RotateZ(float degrees) { func_001BB380((int)(degrees * 182.04445f)); }
// Initializes an Object_000AF790 breakable prop from its placement and bank-6 table-5/12 entry, sets up its model
// and collision block (extra or default), transforms its child piece records (kinds 0, 2 and 7) into world space,
// and spawns the child groups via func_000BA290.
Object_000AF790::Object_000AF790(Node *owner, int id, unsigned int flags, Params_000BAC60 *placement)
    : Node(owner, id, flags)
{
    visible = 0;
    ready = 1;
    model = 0;
    first = 0;
    second = 0;
    ids = 0;
    cell = -1;
    height = 0.0f;
    if (!placement) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }

    this->placement = *placement;
    unsigned int group = placement->model >> 10;
    if (group < 5) {
        bank = group + 1;
    } else {
        bank = 0;
    }
    unsigned int index = placement->model - (group << 10);
    Entry_000AF090 *entries = (Entry_000AF090 *)func_00025700(6, bank, 5, 12);
    entry = entries[index];

    func_001BAA00();
    func_001BAAA0(&this->placement.position.x);
    func_001BAC50(this->placement.angles, 0);
    func_001BAAA0(&entry.offset.x);
    float point[4];
    func_001BB410((Vector3 *)point);
    func_001BB9C0(angles, 0);
    func_001BAA50();

    position.x = point[0];
    position.y = point[1];
    position.z = point[2];
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    state = 0;
    unknown_48 = 0;
    unknown_44 = 0;
    alpha = 0xff;
    handle = -1;

    model = (Model_000AF090 *)func_00025700(6, bank, 2, entry.modelKey);
    if (model) {
        radius = model->shape->radius;
        if (entry.extraKey != -1) {
            extra = func_00025700(6, bank, 7, entry.extraKey);
            first = (First_000AF090 *)operator new(0x74);
            first->kind = 3;
            first->unknown_70 = 0;
            firstCount = 1;
        } else {
            second = (Second_000AF090 *)operator new(0x24);
            second->kind = 3;
            second->unknown_20 = 0;
            second->radius = radius;
            secondCount = 1;
        }

        Params_000BAC60 *list0 = 0;
        Params_000BAC60 *list2 = 0;
        Params_000BAC60 *list7 = 0;
        id0 = -1;
        id2 = -1;
        id7 = -1;
        count0 = 0;
        count2 = 0;
        count7 = 0;
        ids = (int *)operator new(12);
        memset(ids, 0, 12);

        void *ownerObj = data_0022FCE0->func_000128C0(0xeb);
        records = (Record_000AF090 *)func_00025700(6, bank, 6, entry.recordKey);
        for (unsigned int i = 0; i < entry.count; i++) {
            switch (records[i].kind) {
            case 0:
                count0++;
                break;
            case 2:
                count2++;
                break;
            case 7:
                count7++;
                break;
            }
        }

        if (count0 > 0) {
            list0 = (Params_000BAC60 *)operator new(count0 * sizeof(Params_000BAC60));
        }
        if (count2 > 0) {
            list2 = (Params_000BAC60 *)operator new(count2 * sizeof(Params_000BAC60));
        }
        if (count7 > 0) {
            list7 = (Params_000BAC60 *)operator new(count7 * sizeof(Params_000BAC60));
        }

        if (ownerObj) {
            count0 = 0;
            count2 = 0;
            count7 = 0;
            for (unsigned int i = 0; i < entry.count; i++) {
                TempParams_000AF090 item;
                item.kind = records[i].kind;
                item.params.model = records[i].value;
                func_001BA9C0();
                func_001BAAA0(&position.x);
                func_001BAC50(angles, 0);
                func_001BAA60(entry.childOffset.x, entry.childOffset.y, -entry.childOffset.z);
                func_001BB2E0((int)((0.0f - entry.childTurn.x) * 182.04445f));
                func_001BB330((int)((0.0f - entry.childTurn.y) * 182.04445f));
                RotateZ(entry.childTurn.z);
                func_001BAA60(records[i].shift.x, records[i].shift.y, -records[i].shift.z);
                func_001BB2E0((int)((0.0f - records[i].turn.x) * 182.04445f));
                func_001BB330((int)((0.0f - records[i].turn.y) * 182.04445f));
                RotateZ(records[i].turn.z);
                func_001BB410((Vector3 *)point);
                item.params.position.x = point[0];
                item.params.position.y = point[1];
                item.params.position.z = point[2];
                func_001BB9C0(item.params.angles, 0);
                func_001BAA50();
                item.params.scale.x = 1.0f;
                item.params.scale.y = 1.0f;
                item.params.scale.z = 1.0f;
                switch (records[i].kind) {
                case 0:
                    list0[count0] = item.params;
                    count0++;
                    break;
                case 2:
                    list2[count2] = item.params;
                    count2++;
                    break;
                case 7:
                    list7[count7] = item.params;
                    count7++;
                    break;
                }
            }
        }

        if (list0) {
            id0 = func_000BA290(this, 0, list0, count0);
            for (unsigned int i = 0; i < count0; i++) {
                Object_000A9760 *object = (Object_000A9760 *)data_0022FCE0->func_000128C0(id0);
                if (object) {
                    object->func_000A9760(i, 0, 0x8000000, 1);
                }
            }
            operator delete(list0);
        }
        if (list2) {
            id2 = func_000BA290(this, 2, list2, count2);
            for (unsigned int i = 0; i < count2; i++) {
                Object_000ACD40 *object = (Object_000ACD40 *)data_0022FCE0->func_000128C0(id2);
                if (object) {
                    object->func_000ACCE0(i, 0, 0x10000000, 1);
                }
            }
            operator delete(list2);
        }
        if (list7) {
            id7 = func_000BA290(this, 7, list7, count7);
            for (unsigned int i = 0; i < count7; i++) {
                Object_000BCED0 *object = (Object_000BCED0 *)data_0022FCE0->func_000128C0(id7);
                if (object) {
                    object->func_000BCE60(i, 0, 0x400000, 1);
                }
            }
            operator delete(list7);
        }
    } else {
        func_00011BE0(this);
        func_00011C20(child);
    }
}
