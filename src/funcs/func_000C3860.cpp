/* sym: ??0Object_000C39E0@@QAE@PAUNode@@HIPAUData_000C2700@@@Z = 0x000C3860 */
/* sym: ??0Object_000C23D0@@QAE@PAUData_000C2700@@@Z = 0x000C23D0 */
/* sym: ??0Object_000C20A0@@QAE@PAUData_000C2700@@@Z = 0x000C2010 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_000C39E0@@UAE@XZ = 0x000C3970 */
/* sym: ?func_00011C90@Object_000C39E0@@UAEXXZ = 0x000C39E0 */
/* sym: ?func_00011C90_1@Object_000C39E0@@UAEXXZ = 0x000C3A20 */
/* sym: ?func_00011C80@Object_000C39E0@@UAEXH@Z = 0x000C3A60 */
/* sym: ?func_00011C90_6@Object_000C39E0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_7@Object_000C39E0@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_3@Object_000C39E0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000C39E0@@UAEXH@Z = 0x000B3DE0 */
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
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A record of the list the node is built from (0x14 bytes): its type (0xff ends the list, 0x31 and above stop it)
// and its mode (0x28 and above skipped).
struct Data_000C2700 {
    unsigned char type;
    unsigned char mode;
    char unknown_02[0x12];
};

// What the node keeps in a list: the next one at 0xc8 (0xcc bytes).
struct Object_000C2420 {
    char unknown_00[0xc8];
    Object_000C2420 *next;
};

struct Object_000C23D0 : Object_000C2420 {
    Object_000C23D0(Data_000C2700 *data);
};

// Made for types 0x21 and 0x22 (0xd0 bytes).
struct Object_000C20A0 : Object_000C2420 {
    Object_000C20A0(Data_000C2700 *data);

    int unknown_cc;
};

// The node func_000C0700 makes (table 0x1CDD60, 0x4c bytes).
struct Object_000C39E0 : Node {
    Object_000C39E0(Node *owner, int id, unsigned int flags, Data_000C2700 *data);
    virtual ~Object_000C39E0();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    Object_000C2420 *first;
    char unknown_48[4];
};

// Sets flag 0x100 and asks data_0022FCE0 for object 0x2c; then makes an object for each record up to the end
// (0xff) or the first type of 0x31 or more, skipping modes of 0x28 and more: an Object_000C20A0 for types 0x21 and
// 0x22, else an Object_000C23D0, linked in order from 0x44 through their 0xc8.
Object_000C39E0::Object_000C39E0(Node *owner, int id, unsigned int flags, Data_000C2700 *data)
    : Node(owner, id, flags)
{
    Node::flags |= 0x100;
    data_0022FCE0->func_000128C0(0x2c);
    first = 0;
    Object_000C2420 *last;
    // FAKEMATCH: the loop test reads the type through a volatile view, so the guard's read is not shared with the read
    // at the top of the body. Retail reads the byte twice before the first record (0xC38C2 `cmp byte [esi], 0xff`,
    // 0xC38D0 `mov al, [esi]`); with the plain read VC7 loads it once into al and keeps it for both.
    for (; *(volatile unsigned char *)&data->type != 0xff; data++)
    {
        if (data->type >= 0x31)
        {
            break;
        }
        if (data->mode >= 0x28)
        {
            continue;
        }
        Object_000C2420 *object;
        if (data->type == 0x21 || data->type == 0x22)
        {
            object = new Object_000C20A0(data);
        }
        else
        {
            object = new Object_000C23D0(data);
        }
        if (first)
        {
            last->next = object;
        }
        else
        {
            first = object;
        }
        last = object;
    }
}
