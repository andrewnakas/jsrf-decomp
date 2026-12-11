/* fuzzy: 93.0 */
/* sym: ??0Game@@QAE@PAX0@Z = 0x00012210 */
/* sym: ??1Game@@UAE@XZ = 0x00012390 */
/* sym: ??0Context_00251D7C@@QAE@XZ = 0x0005F180 */
extern "C" void *memset(void *destination, int value, unsigned int size);

typedef void (*Callback)();

void __stdcall func_0015F9E0(Callback callback);
void func_0014C2A0(int seed);
void func_00065940();

// The object at 0x251D7C (0x59c bytes, table 0x1CAF70) that owns the device and its interfaces.
struct Context_00251D7C {
    Context_00251D7C();
    virtual ~Context_00251D7C();

    long func_0005F350(void *a, void *b);

    char unknown_004[0x598];
};

extern Context_00251D7C *data_00251D7C;

struct Object_00066980 {
    void func_00066980(int newValue);
};

extern Object_00066980 data_00251F28;

struct Object_0006E130 {
    int func_0006E360(int size);
};

extern Object_0006E130 data_00252790;

struct Node;

struct NodeList {
    Node *head;
    Node **tail;

    __forceinline void clear()
    {
        head = 0;
        tail = &head;
    }
};

// The game (constructor 0x12210, table 0x1C4458).
struct Game {
    Game(void *a, void *b);
    virtual ~Game();

    int unknown_0004;
    void *b;
    void *a;
    long context;
    int unknown_0014;
    int unknown_0018;
    int unknown_001c;
    int unknown_0020;
    int unknown_0024;
    char unknown_0028[0x10];
    int unknown_0038;
    int unknown_003c;
    int pass_40;
    int pass_44;
    int pass_48;
    int pass_4c;
    int unknown_0050;
    int unknown_0054;
    int unknown_0058;
    int unknown_005c;
    int unknown_0060;
    int unknown_0064;
    int unknown_0068;
    int unknown_006c;
    int restore;
    char unknown_0074[0x20];
    int unknown_0094;
    int unknown_0098[0x1df4];
    int unknown_7868[0x1cd];
    NodeList lists[2];
    char unknown_7fac[0x81c];
    int unknown_87c8;
    int unknown_87cc;
    int unknown_87d0;
    int unknown_87d4;
    int unknown_87d8;
    Node *root;
    int unknown_87e0;
    int unknown_87e4;
    int unknown_87e8;
    char unknown_87ec[0x4c];
    int unknown_8838;
    int unknown_883c;
};

// Makes the object at 0x251D7C and starts it with `a` and `b` (func_0005F350, result at +0x10), resets the pads
// (func_00065940), empties the two node lists, clears the pass flags and the tables at +0x98, sets +0x1c to 1,
// installs the default vertical blank callback (func_0015F9E0(0)), seeds both random generators with 0x416c and
// takes two ids of 0x200 and 0x80 from func_0006E360 of 0x252790.
Game::Game(void *a, void *b)
{
    this->b = b;
    this->a = a;
    data_00251D7C = new Context_00251D7C;
    context = data_00251D7C->func_0005F350(this->a, this->b);
    func_00065940();
    lists[0].clear();
    lists[1].clear();
    unknown_003c = 0;
    unknown_0038 = 0;
    pass_40 = 0;
    pass_44 = 0;
    pass_48 = 0;
    pass_4c = 0;
    unknown_0050 = 0;
    unknown_0054 = 0;
    unknown_0058 = 0;
    unknown_005c = 0;
    unknown_0060 = 0;
    unknown_0064 = 0;
    unknown_0068 = 0;
    unknown_006c = 0;
    int i;
    for (i = 0; i < 0x1df4; i++)
        unknown_0098[i] = 0;
    for (i = 0; i < 0x1cd; i++)
        unknown_7868[i] = 0;
    unknown_0020 = 0;
    unknown_0024 = 0;
    unknown_0018 = 0;
    unknown_001c = 1;
    unknown_87e0 = 0;
    unknown_87e4 = 0;
    unknown_0094 = 0;
    unknown_87c8 = 0;
    unknown_87cc = 0;
    func_0015F9E0(0);
    unknown_87d0 = 0;
    unknown_87e8 = 0;
    unknown_87d8 = 0;
    func_0014C2A0(0x416c);
    data_00251F28.func_00066980(0x416c);
    unknown_0014 = 0;
    unknown_8838 = data_00252790.func_0006E360(0x200);
    unknown_883c = data_00252790.func_0006E360(0x80);
}
