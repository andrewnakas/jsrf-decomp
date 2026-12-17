/* sym: ??0Object_00120420@@QAE@PAUNode@@HI@Z = 0x00127590 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Object_00120420@@UAE@XZ = 0x00126AC0 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_00120420@@UAEXXZ = 0x00127810 */
/* sym: ?func_00011C80@Object_00120420@@UAEXH@Z = 0x00127080 */
/* sym: ??0Object_00120170@@QAE@PAUNode@@HI@Z = 0x00120370 */
struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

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
    virtual long __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71(int texture);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81();
    virtual void __stdcall slot82(int stage, int value);
};


extern Device_00251D6C *data_00251D6C;
extern int data_00251D44;

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

struct Vector3 {
    float x;
    float y;
    float z;
};

// Object 0x1de6 (0x138 bytes).
struct Object_00120170 {
    Object_00120170(Node *owner, int id, unsigned int flags);

    char unknown_000[0x138];
};

// Five slot indices and five values per row.
struct Row_00127590 {
    int cells[5];
    int values[5];
};

// One of the fifteen saved pictures of a record.
struct Picture_00127590 {
    int index;
    char unknown_04[0x2c];
};

// The graffiti screen node (object 0x1de2, table 0x1DA300).
struct Object_00120420 : Node {
    Object_00120420(Node *owner, int id, unsigned int flags);
    virtual ~Object_00120420();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    void func_00122300();
    void func_001223B0();
    void func_00126CA0();
    void func_0012CC40();

    int screen;
    unsigned int frames;
    char unknown_04c[0x160];
    int value_1ac;
    int value_1b0;
    char drive;
    char unknown_1b5[0xb];
    int step;
    unsigned short selection;
    char unknown_1c6[0x16];
    int slot;
    int value_1e0;
    char unknown_1e4[0x294];
    Vector3 position_478;
    char unknown_484[8];
    float value_48c;
    Vector3 position_490;
    char unknown_49c[0x470];
    unsigned short value_90c;
    unsigned char used[0x118];
    char unknown_a26[0x2476];
    unsigned char first[0x80];
    int numbers[0x80];
    unsigned char second[0x80];
    char unknown_319c[0xdc];
    Picture_00127590 pictures[5][15];
    Row_00127590 rows[4];
    int saved[4];
    int marks[4];
    char unknown_4148[0x14];
    float value_415c;
    float value_4160;
    Vector3 position_4164;
    int value_4170;
    Vector3 position_4174;
};

// Sets flag 0x200, clears the state (no screen object, step 0, choice 0), runs func_0012CC40, sets the camera and
// layout values, clears the rows, runs func_00122300, func_001223B0 and func_00126CA0, clears the used cells, sets
// game value 0x1c8, clears the 128 entries and marks the 75 pictures empty, creates object 0x1de6 (an
// Object_00120170, flags 1) and sets blending (stage 0 value 2 through the cache data_00251D44, then 0x302 / 0x303).
Object_00120420::Object_00120420(Node *owner, int id, unsigned int flags) : Node(owner, id, flags)
{
    this->flags |= 0x200;
    selection = 0;
    screen = -1;
    step = 0;
    frames = 0;
    slot = 0;
    value_1e0 = 0;
    value_1ac = 0;
    value_1b0 = 0;
    drive = 0;
    func_0012CC40();
    position_4164.x = 0.0f;
    position_4164.y = 0.0f;
    position_4164.z = 1.0f;
    position_490.x = 0.0f;
    position_490.y = 0.0f;
    position_490.z = 102.0f;
    position_478.x = 22.0f;
    position_478.y = 30.0f;
    position_478.z = 2064.0f;
    value_48c = 320.0f;
    position_4174.x = 68.0f;
    position_4174.y = 312.0f;
    position_4174.z = 1.0f;
    value_4170 = 0x3555;
    value_415c = -17.0f;
    value_4160 = -22.0f;
    int i;
    for (i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            rows[i].values[j] = 0;
            rows[i].cells[j] = 0;
        }
        saved[i] = 0;
        marks[i] = 0;
    }
    func_00122300();
    func_001223B0();
    func_00126CA0();
    value_90c = 0;
    for (i = 0; i < 0x118; i++) {
        used[i] = 0;
    }
    data_0022FCE0->func_000127C0(0x1c8, 1);
    for (i = 0; i < 0x80; i++) {
        first[i] = 0;
        numbers[i] = 0;
        second[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        for (int j = 0; j < 15; j++) {
            pictures[i][j].index = -1;
        }
    }
    new Object_00120170(this, 0x1de6, 1);
    if (data_00251D44 != 2) {
        data_00251D44 = 2;
        data_00251D6C->slot82(0, 2);
    }
    data_00251D6C->slot74(0x302, 0x303);
}
