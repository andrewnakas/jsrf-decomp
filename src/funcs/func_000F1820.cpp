/* sym: ??0Object_000F1820@@QAE@PAUObject_000C5B50@@@Z = 0x000F1820 */
/* sym: ??1Object_000F1820@@UAE@XZ = 0x000F1AE0 */
/* sym: ?func_000CD1E0@Object_000F1820@@UAEXXZ = 0x000F1C30 */
/* sym: ?func_00011C90@Object_000F1820@@UAEXXZ = 0x000F0DE0 */
/* sym: ?func_00011C80@Object_000F1820@@UAEXH@Z = 0x000F0F70 */
/* sym: ?func_00011C80_1@Object_000F1820@@UAEXH@Z = 0x000F1170 */
extern "C" void *memset(void *destination, int value, unsigned int size);

void *func_00025700(unsigned int index, int first, int second, int third);
int func_0005E790(void *source, int flags);

struct Mesh_00017F60;

struct Object_00016200 {
    Mesh_00017F60 *func_00019680(const Mesh_00017F60 *mesh);
    int func_0001D950(void *source, int id);
};

extern Object_00016200 data_0022FCE8;

struct Object_0003E750 {
    int func_0003EE90(void *effect, int first, int second, int third, float scale, int kind, int owner, int fourth);
};

extern Object_0003E750 data_002314B0;

struct Object_0006DB80 {
    int func_0006DAE0(int first, int second, int third, int fourth);
};

extern Object_0006DB80 data_00251F78;

extern Mesh_00017F60 data_0021AF90;
extern Mesh_00017F60 data_0021AFA8;
extern char data_0021AA70[];
extern char data_0021ABD0[];
extern char data_0021AD30[];
extern char data_0021AE90[];

struct Object_000C5B50 {
    char unknown_00[8];
    int id;
    char unknown_0c[0x50];
    int value_5c;
};

struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000CC600() {}
};

struct BankModels_000F1820 {
    void *model0;
    void *model1;
    void *unknown_08;
    void *unknown_0c;
    void *model4;
};

struct BankEntry_000F1820 {
    BankModels_000F1820 *models;
    char unknown_04[0x14];
    void **motions;
    int unknown_1c;
    void **collision;
};

struct Hitbox_000F1820 {
    int value_00;
    int value_04;
    Mesh_00017F60 *mesh;
    int value_0c;
    char unknown_10[0x14];
};

// The state machine whose table is at 0x1CF02C (destructor func_000F1AE0).
struct Object_000F1820 : Object_000CC600 {
    Object_000F1820(Object_000C5B50 *owner);
    virtual void func_000CD1E0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000F1820();

    char unknown_004[0x2c];
    int value_030;
    int arr_034[4];
    int arr_044[3];
    int value_050;
    int arr_054[4];
    int arr_064[4];
    int value_074;
    void *model0;
    void *model1;
    void *model4;
    void **motions;
    int arr_088[4];
    int arr_098[2];
    int arr_0a0[2];
    int pose0;
    int pose1;
    float value_0b0;
    int arr_0b4[4];
    int arr_0c4[2];
    char unknown_0cc[8];
    Hitbox_000F1820 hitboxesA[2];
    Hitbox_000F1820 hitboxesB[2];
    int colHandle;
    int unknown_168;
    int effects[4];
    int arr_17c[4];
    int arr_18c[4];
    int soundKey;
    int value_1a0;
    int value_1a4;
    int value_1a8;
};

// Constructs Object_000F1820: loads bank (5, 0xd) models/motions/collision, allocates two poses (func_0005E790),
// registers two pairs of hitboxes (data_0021AF90, data_0021AFA8) and collision in data_0022FCE8, spawns four effects
// in data_002314B0, acquires a key in data_00251F78, and initialises state arrays.
Object_000F1820::Object_000F1820(Object_000C5B50 *owner)
{
    BankEntry_000F1820 *bank = (BankEntry_000F1820 *)func_00025700(5, 0xd, 0, 0);
    memset(arr_044, 0, sizeof(arr_044));
    value_050 = -1;
    memset(arr_054, 0, sizeof(arr_054));
    memset(arr_064, 0, sizeof(arr_064));
    value_074 = 0;
    model0 = bank->models->model0;
    model1 = bank->models->model1;
    model4 = bank->models->model4;
    motions = bank->motions;
    memset(arr_088, 0, sizeof(arr_088));
    memset(arr_098, 0, sizeof(arr_098));
    memset(arr_0a0, 0, sizeof(arr_0a0));
    pose0 = func_0005E790(motions[0], 1);
    pose1 = func_0005E790(motions[0], 1);
    value_0b0 = 200.0f;
    memset(arr_0b4, 0, sizeof(arr_0b4));
    memset(arr_0c4, 0, sizeof(arr_0c4));
    for (int i = 0; i < 2; i++) {
        hitboxesA[i].mesh = data_0022FCE8.func_00019680(&data_0021AF90);
        hitboxesA[i].value_00 = 0x20;
        hitboxesA[i].value_04 = 0x400;
        hitboxesA[i].value_0c = 0;
        hitboxesB[i].mesh = data_0022FCE8.func_00019680(&data_0021AFA8);
        hitboxesB[i].value_00 = 0x20;
        hitboxesB[i].value_04 = 0x400;
        hitboxesB[i].value_0c = 0;
    }
    colHandle = data_0022FCE8.func_0001D950(bank->collision[0], owner->id);
    effects[0] = data_002314B0.func_0003EE90(data_0021AA70, -1, -1, 1, 2.5f, 2, owner->id, -1);
    effects[1] = data_002314B0.func_0003EE90(data_0021ABD0, -1, -1, 1, 2.5f, 2, owner->id, -1);
    effects[2] = data_002314B0.func_0003EE90(data_0021AD30, -1, -1, 1, 2.5f, 2, owner->id, -1);
    effects[3] = data_002314B0.func_0003EE90(data_0021AE90, -1, -1, 1, 2.5f, 2, owner->id, -1);
    memset(arr_17c, 0, sizeof(arr_17c));
    memset(arr_18c, 0, sizeof(arr_18c));
    memset(arr_034, 0, sizeof(arr_034));
    soundKey = data_00251F78.func_0006DAE0(1, 0, -1, -1);
    owner->value_5c = 0;
    value_030 = 0;
    value_1a8 = -1;
    value_1a4 = -1;
    value_1a0 = -1;
}
