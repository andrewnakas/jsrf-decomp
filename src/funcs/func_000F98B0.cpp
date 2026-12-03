/* sym: ??0Object_000F98B0@@QAE@PAUNode@@HIPAH1HPBDH@Z = 0x000F98B0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Object_000F98B0@@UAE@XZ = 0x000F9A80 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_000F98B0@@UAEXXZ = 0x000FA460 */
/* sym: ?func_00011C80@Object_000F98B0@@UAEXH@Z = 0x000F9AE0 */
/* sym: ?func_00011C90_2@Object_000F98B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_1@Object_000F98B0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_4@Object_000F98B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_000F98B0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_6@Object_000F98B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_3@Object_000F98B0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_000F98B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_000F98B0@@UAEXH@Z = 0x000B3DE0 */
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


extern "C" unsigned int strlen(const char *string);
extern "C" char *strcpy(char *destination, const char *source);

void *__cdecl operator new(unsigned int size);

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern const char *data_0021D5B8[];
extern Vector3 data_00220A58;

void *func_00025700(unsigned int index, int first, int second, int third);

// One of the ten pairs at 0x88: a value (0, or -1 for the fifth to eighth) and a second word (0xf).
struct Choice_000F98B0 {
    int value;
    int color;
};

// A direct child of Node (table 0x1D08A0, destructor func_000F9A80); func_000F8930 builds one for a line of kind 1.
struct Object_000F98B0 : Node {
    Object_000F98B0(Node *owner, int id, unsigned int flags, int *first, int *second, int value, const char *text,
                    int kind);
    virtual ~Object_000F98B0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int unknown_040;
    int value;
    void *sprites[3];
    char unknown_054[8];
    int value_5c;
    int *first;
    int *second;
    Vector3 position;
    char unknown_074[8];
    int value_7c;
    int value_80;
    char *buffer;
    Choice_000F98B0 choices[10];
};

// Keeps the two answer pointers (set to 0 and 1) and the value at 0x44; copies the text, or with none the entry of
// data_0021D5B8 for the language (func_00043700 of data_001FC724), into a new buffer at 0x84; takes the position from
// 0x220A58, clears 0x5c, 0x7c and 0x80 and fills the pairs at 0x88. Kind 0 takes sprites 0x48 to 0x4a of set 1
// (bank 0xa), any other kind sprites 8, 9 and 7 of set 2 (bank 0x12, 1).
Object_000F98B0::Object_000F98B0(Node *owner, int id, unsigned int flags, int *first, int *second, int value,
                                 const char *text, int kind)
    : Node(owner, id, flags)
{
    this->first = first;
    this->second = second;
    this->value = value;
    sprites[0] = 0;
    sprites[1] = 0;
    sprites[2] = 0;
    buffer = 0;
    if (text) {
        buffer = (char *)operator new(strlen(text) + 1);
        strcpy(buffer, text);
    } else {
        buffer = (char *)operator new(strlen(data_0021D5B8[data_001FC724.func_00043700()]) + 1);
        strcpy(buffer, data_0021D5B8[data_001FC724.func_00043700()]);
    }
    value_5c = 0;
    position.x = data_00220A58.x;
    position.y = data_00220A58.y;
    position.z = data_00220A58.z;
    value_7c = 0;
    value_80 = 0;
    *this->first = 0;
    *this->second = 1;
    for (int i = 0; i < 10; i++) {
        choices[i].value = 0;
        choices[i].color = 0xf;
    }
    choices[4].value = -1;
    choices[5].value = -1;
    choices[6].value = -1;
    choices[7].value = -1;
    if (kind == 0) {
        sprites[0] = func_00025700(0xa, 0, 1, 0x48);
        sprites[1] = func_00025700(0xa, 0, 1, 0x49);
        sprites[2] = func_00025700(0xa, 0, 1, 0x4a);
    } else {
        sprites[0] = func_00025700(0x12, 1, 2, 8);
        sprites[1] = func_00025700(0x12, 1, 2, 9);
        sprites[2] = func_00025700(0x12, 1, 2, 7);
    }
}
