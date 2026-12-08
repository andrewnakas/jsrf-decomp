/* sym: ??0Object_000265A0@@QAE@PAUNode@@HI@Z = 0x000257D0 */
/* sym: ??1Object_000265A0@@UAE@XZ = 0x000260D0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_000265A0@@UAEXXZ = 0x00025310 */
/* sym: ?func_00011C90_2@Object_000265A0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_000265A0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_6@Object_000265A0@@UAEXXZ = 0x000AECC0 */
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" char *strcpy(char *destination, const char *source);

int __stdcall func_00146949(const char *path, void *attributes);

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

// A singly linked list: the first entry and where the next one goes.
struct List_000257D0 {
    void *head;
    void **tail;
};

// Puts drive Z in place of the path's first letter and passes it to the library function at 0x146949 (with 0), as
// func_00025640 does.
static inline void mount(const char *path)
{
    char copy[0x104];
    strcpy(copy, path);
    copy[0] = 'Z';
    func_00146949(copy, 0);
}

// Object 7 (0x1920 bytes, table 0x1C4F68): overrides slots 1 (25310), 4, 7 and 10 (AECC0).
struct Object_000265A0 : Node {
    Object_000265A0(Node *owner, int id, unsigned int flags);
    virtual ~Object_000265A0();
    virtual void func_00011C90();
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_6();

    int pending;
    unsigned int handler;
    int argument;
    int unknown_50;
    int unknown_54;
    char unknown_58[0x4];
    int unknown_5c;
    int unknown_60;
    char unknown_64[0x11c];
    int unknown_180;
    char unknown_184[0x14];
    List_000257D0 list_198;
    char unknown_1a0[0xc];
    List_000257D0 list_1ac;
    char unknown_1b4[0x10];
    List_000257D0 list_1c4;
    char unknown_1cc[0x18];
    List_000257D0 list_1e4;
    char unknown_1ec[0x4];
    List_000257D0 list_1f0;
    char unknown_1f8[0x4];
    int unknown_1fc[24];
    char unknown_25c[0x18];
    int unknown_274;
    int unknown_278[288];
    char unknown_6f8[0x10];
    int unknown_708[12];
    char unknown_738[0xc];
    int unknown_744;
    char unknown_748[0x8];
    int unknown_750;
    int unknown_754[300];
    char unknown_c04[0x8];
    int unknown_c0c[300];
    int unknown_10bc[300];
    char unknown_156c[0x8];
    int unknown_1574;
    char unknown_1578[0xc];
    int unknown_1584;
    int unknown_1588;
    int unknown_158c;
    char unknown_1590[0x4];
    int unknown_1594;
    int unknown_1598[6];
    char unknown_15b0[0xc];
    int unknown_15bc;
    int unknown_15c0;
    char unknown_15c4[0x4];
    List_000257D0 list_15c8;
    int unknown_15d0;
    char unknown_15d4[0xc];
    int unknown_15e0;
    int unknown_15e4;
    char unknown_15e8[0x10];
    int unknown_15f8;
    int unknown_15fc;
    int unknown_1600;
    char unknown_1604[0x8];
    int unknown_160c;
    char unknown_1610[0x8];
    int unknown_1618;
    List_000257D0 list_161c;
    int unknown_1624;
    char unknown_1628[0x8];
    int unknown_1630;
    int unknown_1634;
    char unknown_1638[0x8];
    int unknown_1640;
    char unknown_1644[0x14];
    List_000257D0 list_1658;
    int unknown_1660;
    char unknown_1664[0x8];
    int unknown_166c;
    int unknown_1670;
    char unknown_1674[0x8];
    int unknown_167c;
    List_000257D0 list_1680;
    int unknown_1688;
    char unknown_168c[0x8];
    int unknown_1694;
    int unknown_1698;
    char unknown_169c[0x10];
    int unknown_16ac;
    char unknown_16b0[0x4];
    int unknown_16b4;
    char unknown_16b8[0x8];
    int unknown_16c0[25];
    List_000257D0 list_1724;
    int unknown_172c;
    char unknown_1730[0x8];
    int unknown_1738;
    int unknown_173c;
    char unknown_1740[0x8];
    int unknown_1748;
    int unknown_174c[10];
    char unknown_1774[0x28];
    int unknown_179c[7];
    char unknown_17b8[0x30];
    int unknown_17e8;
    char unknown_17ec[0x4];
    int unknown_17f0;
    int unknown_17f4[5];
    char unknown_1808[0x8];
    int unknown_1810[16];
    char unknown_1850[0x24];
    int unknown_1874[3];
    char unknown_1880[0x8];
    int unknown_1888[3];
    char unknown_1894[0x18];
    int unknown_18ac[3];
    char unknown_18b8[0x8];
    int unknown_18c0[3];
    char unknown_18cc[0x10];
    int unknown_18dc[3];
    char unknown_18e8[0xc];
    int unknown_18f4;
    char unknown_18f8[0x4];
    int unknown_18fc;
    int unknown_1900;
    char unknown_1904[0x8];
    int unknown_190c;
    int unknown_1910;
    char unknown_1914[0x8];
    int unknown_191c;

    void func_00025640(const char *path);
    void func_00036760();
};

// Clears the request and every table, list and counter, and mounts each media folder (func_00146949 with the path
// on drive Z: "Z:\Media" itself, then Mission and Stage through func_00025640 and the others inline, in the order
// the tables after them are set up). func_00036760 handles the effect and sound folders.
Object_000265A0::Object_000265A0(Node *owner, int id, unsigned int flags) : Node(owner, id, flags)
{
    pending = 0;
    unknown_50 = 0;
    unknown_54 = 0;
    unknown_5c = 0;
    unknown_60 = 0;
    unknown_180 = 0;
    func_00146949("Z:\\Media", 0);
    func_00025640("D:\\Media\\Mission\\");
    list_198.head = 0;
    list_198.tail = &list_198.head;
    list_1ac.head = 0;
    list_1ac.tail = &list_1ac.head;
    list_1c4.head = 0;
    list_1c4.tail = &list_1c4.head;
    func_00025640("D:\\Media\\Stage\\");
    list_1e4.head = 0;
    list_1e4.tail = &list_1e4.head;
    list_1f0.head = 0;
    list_1f0.tail = &list_1f0.head;
    unknown_274 = 0;
    for (int i = 0; i < 24; i++)
        unknown_1fc[i] = 0;
    mount("D:\\Media\\Player\\");
    memset(unknown_278, 0, sizeof(unknown_278));
    mount("D:\\Media\\Enemy\\");
    memset(unknown_708, 0, sizeof(unknown_708));
    unknown_744 = 0;
    mount("D:\\Media\\People\\");
    unknown_750 = 0;
    for (int i = 0; i < 300; i++) {
        unknown_c0c[i] = 0;
        unknown_754[i] = 0;
        unknown_10bc[i] = 0;
    }
    mount("D:\\Media\\Event\\");
    mount("D:\\Media\\Event\\Event\\");
    unknown_1574 = 0;
    unknown_1584 = 0;
    mount("D:\\Media\\Event\\");
    mount("D:\\Media\\Event\\TalkEvent\\");
    unknown_1588 = 0;
    unknown_158c = 0;
    unknown_1594 = 0;
    mount("D:\\Media\\Misc\\");
    unknown_15bc = 0;
    unknown_15c0 = 0;
    for (int i = 0; i < 6; i++)
        unknown_1598[i] = 0;
    list_15c8.head = 0;
    list_15c8.tail = &list_15c8.head;
    unknown_15f8 = 0;
    unknown_15d0 = 0;
    unknown_15e4 = 0;
    unknown_15e0 = 0;
    mount("D:\\Media\\StgObj\\");
    unknown_15fc = 0;
    unknown_1600 = 0;
    unknown_1618 = 0;
    unknown_160c = 0;
    mount("D:\\Media\\Disp\\");
    list_161c.head = 0;
    list_161c.tail = &list_161c.head;
    list_1658.head = 0;
    list_1658.tail = &list_1658.head;
    unknown_1640 = 0;
    unknown_1624 = 0;
    unknown_1634 = 0;
    unknown_1630 = 0;
    unknown_167c = 0;
    unknown_1660 = 0;
    unknown_1670 = 0;
    unknown_166c = 0;
    mount("D:\\Media\\Disp\\");
    mount("D:\\Media\\Disp\\charicon\\");
    list_1680.head = 0;
    list_1680.tail = &list_1680.head;
    unknown_16ac = 0;
    unknown_1688 = 0;
    unknown_1698 = 0;
    unknown_1694 = 0;
    mount("D:\\Media\\Disp\\");
    mount("D:\\Media\\Disp\\map\\");
    func_00036760();
    list_1724.head = 0;
    list_1724.tail = &list_1724.head;
    unknown_172c = 0;
    unknown_1748 = 0;
    unknown_173c = 0;
    unknown_1738 = 0;
    mount("D:\\Media\\Garage\\");
    memset(unknown_174c, 0, sizeof(unknown_174c));
    mount("A:\\Media\\Title\\");
    memset(unknown_179c, 0, sizeof(unknown_179c));
    unknown_17e8 = 0;
    unknown_17f0 = 0;
    memset(unknown_17f4, 0, sizeof(unknown_17f4));
    mount("A:\\Media\\Progress\\");
    memset(unknown_1810, 0, sizeof(unknown_1810));
    mount("A:\\Media\\Mark\\");
    memset(unknown_1874, 0, sizeof(unknown_1874));
    mount("Z:\\Media\\Mark\\DEFAULT\\");
    memset(unknown_1888, 0, sizeof(unknown_1888));
    memset(unknown_18ac, 0, sizeof(unknown_18ac));
    mount("Z:\\Media\\Mark\\DEFAULT\\");
    memset(unknown_18c0, 0, sizeof(unknown_18c0));
    memset(unknown_18dc, 0, sizeof(unknown_18dc));
    unknown_18f4 = 0;
    unknown_18fc = 0;
    unknown_1900 = 0;
    unknown_190c = 0;
    unknown_1910 = 0;
    unknown_191c = 0;
    mount("D:\\Media\\Cache\\");
}
