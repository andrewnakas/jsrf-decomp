/* fuzzy: 66.7 */
/* sym: ??1Object_000C5500@@UAE@XZ = 0x000C5800 */
/* sym: ??1Object_000C4CF0@@UAE@XZ = 0x000C4E50 */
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

// The child of Node whose table is at 0x1CDE60 (constructor func_000C4CF0, destructor func_000C4E50): it
// overrides slots 1, 2, 3, 12 and 15 and adds three empty slots, 16 to 18.
struct Object_000C4CF0 : Node {
    virtual ~Object_000C4CF0();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);
    virtual void func_00011C90_10();
    virtual void func_00011C90_11();
    virtual void func_00011C90_12();
};

// The child of func_000C4CF0's class with the table at 0x1CDFA0 (constructor func_000C5500). The children with the
// tables at 0x1CDEB0, 0x1CDF00 and 0x1CDF50 have the same empty destructor, folded into this one, and share its
// deleting destructor func_000C5810.
struct Object_000C5500 : Object_000C4CF0 {
    virtual ~Object_000C5500();
    virtual void func_00011C90_11();
};

// Leaves everything to the base destructor (func_000C4E50): with nothing to do itself it does not store its table.
Object_000C5500::~Object_000C5500()
{
}
