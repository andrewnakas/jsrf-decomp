/* sym: ??0Object_0004FC40@@QAE@PAUNode@@HIPAUList_00058240@@HHHH@Z = 0x00058240 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_0004FC40@@UAE@XZ = 0x0004FBC0 */
/* sym: ?func_00011C90@Object_0004FC40@@UAEXXZ = 0x00058480 */
void *__cdecl operator new(unsigned int size);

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
    char unknown_34[0x10];
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    char unknown_04[0x10];
    unsigned int flags;

    int func_00039D10(unsigned int index);
};

extern Object_00039BE0 data_001EFFB0;

// An entry of the list (0x20 bytes): its id first.
struct Entry_00058240 {
    unsigned int id;
    char unknown_04[0x1c];
};

struct List_00058240 {
    Entry_00058240 *entries;
    unsigned int count;
};

// The node class whose table is at 0x1CAB98 (destructor 0x4FBC0).
struct Object_0004FC40 : Node {
    Object_0004FC40(Node *owner, int id, unsigned int flags, List_00058240 *list, int first, int second, int third,
                    int fourth);
    virtual ~Object_0004FC40();
    virtual void func_00011C90();

    List_00058240 *list;
    int first;
    int second;
    int third;
    int fourth;
    char unknown_058[0x800];
    int step;
    unsigned int current;
    char unknown_860[0x2c];
    int *slots;
    unsigned int count;
    int *marks;
    int *phases;
    int *next;

    void func_00055820(unsigned int index);
};

// Keeps the list and the four values at +0x44..+0x54, counts the entries whose id data_001EFFB0's func_00039D10
// accepts (+0x890) and keeps their indices at +0x88c, with three tables of as many -1s (+0x89c, +0x894, +0x898);
// starts at the kept entry whose id is value 0xd of the game (else the first), shows it (func_00055820), clears value
// 0x1ad and the step at +0x858.
Object_0004FC40::Object_0004FC40(Node *owner, int id, unsigned int flags, List_00058240 *list, int first,
                                 int second, int third, int fourth)
    : Node(owner, id, flags)
{
    this->list = list;
    this->first = first;
    this->second = second;
    this->third = third;
    this->fourth = fourth;
    count = 0;
    unsigned int i;
    for (i = 0; i < this->list->count; i++) {
        if (data_001EFFB0.func_00039D10(this->list->entries[i].id)) {
            count++;
        }
    }
    slots = (int *)operator new(count * sizeof(int));
    int kept = 0;
    for (i = 0; i < this->list->count; i++) {
        if (data_001EFFB0.func_00039D10(this->list->entries[i].id)) {
            slots[kept] = i;
            kept++;
        }
    }
    next = (int *)operator new(count * sizeof(int));
    for (i = 0; i < count; i++) {
        next[i] = -1;
    }
    marks = (int *)operator new(count * sizeof(int));
    phases = (int *)operator new(count * sizeof(int));
    for (i = 0; i < count; i++) {
        marks[i] = -1;
        phases[i] = -1;
    }
    unsigned int wanted = data_0022FCE0->func_000127E0(0xd);
    for (current = 0; current < count; current++) {
        if (this->list->entries[slots[current]].id == wanted) {
            break;
        }
    }
    if (current >= count) {
        current = 0;
    }
    func_00055820(current);
    data_0022FCE0->func_000127C0(0x1ad, 0);
    step = 0;
}
