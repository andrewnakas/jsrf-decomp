/* fuzzy: 99.2 */
/* sym: ?func_00011C90@Object_000BE1B0@@UAEXXZ = 0x000BE280 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    char unknown_04[0x3c];
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A player (objects 0x2c to 0x4b): its position at 0xca4.
struct Player_000BE280 {
    char unknown_000[0xca4];
    Vector3 position;
};

// Object 0xc: the id of the object it follows at 0x8d8.
struct Object_000BE280 {
    char unknown_000[0x8d8];
    int target;
};

// A node with its position at 0x44.
struct Target_000BE280 {
    char unknown_00[0x44];
    Vector3 position;
};

struct Item_00016200;
struct Item_000162A0;
struct Mesh_000181F0;

struct Object_00016200 {
    void func_00016240(Item_00016200 *item);
    void func_00016320(Item_000162A0 *item);
    void func_000181F0(Mesh_000181F0 *mesh);
};

extern Object_00016200 data_0022FCE8;

// The swing angle and offset shared by these objects.
// Retail's bytes come out exactly when data_00257C88 is a file-static of this unit; units define no data, so it is
// extern here and the order of a load and a store differs:
// retail stores +0xac before loading the word, ours after.
extern int data_00257C88;
extern float data_00257C84;

float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C620(int angle);

// One of the six entries at 0x18c (0x24 bytes), each with its item first.
struct Entry_000BE280 {
    char item[0x18];
    char unknown_18[0xc];
};

// One of the six buffers at 0x264 (0x18 bytes).
struct Buffer_000BE280 {
    char mesh[0x18];
};

struct Object_000BE1B0 : Node {
    virtual void func_00011C90();

    char unknown_040[0x50];
    float phase;
    char unknown_094[8];
    Vector3 *anchor;
    char unknown_0a0[8];
    Vector3 position;
    char unknown_0b4[0x20];
    float step;
    float swing;
    float lift;
    char unknown_0e0[0xc];
    unsigned int count;
    Vector3 points[4];
    float distances[4];
    char unknown_130[0x48];
    int hasItem;
    char unknown_17c[4];
    char shadow[0xc];
    Entry_000BE280 entries[6];
    Buffer_000BE280 buffers[6];
    int used;
    int busy;
    unsigned int found;
    Vector3 point;
    int texture;
    int active;
    Vector3 target;
};

// Slot 1 (the frame): takes the positions of players 0x2c-0x4b (up to four, counting those that exist at 0x2fc) and
// their distances from the position at 0xa8; the height follows the anchor at 0x9c plus the shared swing (data_00257C84
// = func_0014C620 of data_00257C88, advanced by 0xb6, times 0xd8); the phase at 0x90 runs on by 0xd4 and wraps at 1.
// Adds the shadow item at 0x180 when there is one; while active (0x310) with at most two players, follows object 0xc's
// target position (0x314) and player 0x2c (0x300, raised by 0xdc plus 0.2) and adds the used entries' meshes and items.
void Object_000BE1B0::func_00011C90()
{
    count = 0;
    found = 0;
    for (int id = 0x2c; id <= 0x4b; id++) {
        Player_000BE280 *player = (Player_000BE280 *)data_0022FCE0->func_000128C0(id);
        if (player) {
            points[count] = player->position;
            found++;
        }
        distances[count] = func_0014C530(&position, &points[count]);
        if (++count >= 4) {
            break;
        }
    }
    position.y = anchor->y;
    data_00257C88 += 0xb6;
    data_00257C84 = func_0014C620(data_00257C88) * swing;
    position.y += data_00257C84;
    phase += step;
    if (phase > 1.0f) {
        phase -= 1.0f;
    }
    if (hasItem) {
        data_0022FCE8.func_00016240((Item_00016200 *)shadow);
    }
    if (active && found <= 2) {
        Object_000BE280 *follow = (Object_000BE280 *)data_0022FCE0->func_000128C0(0xc);
        if (follow) {
            Target_000BE280 *node = (Target_000BE280 *)data_0022FCE0->func_000128C0(follow->target);
            if (node) {
                target.x = node->position.x;
                target.y = node->position.y;
                target.z = node->position.z;
            }
        }
        Player_000BE280 *player = (Player_000BE280 *)data_0022FCE0->func_000128C0(0x2c);
        if (player) {
            point.x = player->position.x;
            point.y = lift + position.y + 0.2f;
            point.z = player->position.z;
        }
        for (int i = 0; i < used; i++) {
            data_0022FCE8.func_000181F0((Mesh_000181F0 *)buffers[i].mesh);
            data_0022FCE8.func_00016320((Item_000162A0 *)entries[i].item);
        }
    }
}
