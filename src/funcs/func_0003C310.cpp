/* sym: ?func_00011C80@Object_0003C2B0@@UAEXH@Z = 0x0003C310 */
/* const: 0x4b130 */
/* const: 0x12c28 */
/* const: 0x4b0e8 */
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
    virtual void __stdcall slot44();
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
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern int data_00251D58;
extern int data_001FA1D0;

// Sets the render state at 0x1FA1D0 when it changes.
inline void setState_0003C310(int value)
{
    if (data_001FA1D0 != value) {
        data_001FA1D0 = value;
        data_00251D6C->slot73(value);
    }
}

// One corner as the resource at +0x44 takes it.
struct Vertex_0003C310 {
    float x;
    float y;
    float z;
    unsigned int color;
    float u;
    float v;
};

// The drawing resource at +0x44 (made by func_0003C150).
struct Resource_0003C2B0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall slot3();
    virtual unsigned int __stdcall slot4();
    virtual long __stdcall slot5(Vertex_0003C310 *corners, int argument);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, int argument);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(unsigned int count);
};

struct Group_0003C150 {
    int count;
    int first;
    char unknown_08[0x20];
};

extern Group_0003C150 data_001F8B20[2];

// One queued picture (0x30 bytes): its rectangle, two texture corners, depth and z.
struct Item_0003C310 {
    int unknown_00;
    int unknown_04;
    float x;
    float y;
    float width;
    float height;
    float left;
    float top;
    float right;
    float bottom;
    float depth;
    float z;
};

// One of the four 0x12c28-byte records at +0x48: per entry of the group, the number of queued pictures, the texture
// and the pictures.
struct Record_0003C150 {
    int counts[5];
    int ids[5];
    Item_0003C310 items[5][320];
};

// The node class whose table is at 0x1CA440: overrides slot 3 (3C310) and slots 4 to 15 with the shared 0xAECC0 / 0xB3DE0.
struct Object_0003C2B0 : Node {
    virtual ~Object_0003C2B0();
    virtual void func_00011C80(int argument);

    Resource_0003C2B0 *resource;
    Record_0003C150 records[2][2];
    int unknown_4b0e8[2];
    char unknown_4b0f0[0x40];
    int page;
};

// Slot 3: on events 0, 3 and 8 draws every picture queued in the current page's records (+0x4b130) with blending,
// entry by entry with its texture, starting a new batch whenever the depth changes, empties the counts and clears the
// page's flag (+0x4b0e8); on events 2 and 7 clears the depth.
void Object_0003C2B0::func_00011C80(int argument)
{
    Vertex_0003C310 corners[4];
    int saved = data_001FA1D0;
    switch (argument) {
    case 0:
    case 3:
    case 8:
        setState_0003C310(1);
        data_00251D6C->slot74(0x302, 0x303);
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < data_001F8B20[j].count; i++) {
                if (records[page][j].counts[i] <= 0)
                    continue;
                if (data_00251D54 != records[page][j].ids[i]) {
                    data_00251D54 = records[page][j].ids[i];
                    data_00251D6C->slot81(0, records[page][j].ids[i]);
                }
                if (data_00251D58 != -1) {
                    data_00251D58 = -1;
                    data_00251D6C->slot81(1, -1);
                }
                if (!resource || resource->slot3() < 0)
                    continue;
                float depth = records[page][j].items[i][0].depth;
                resource->slot8(depth, 0);
                for (int k = 0; k < records[page][j].counts[i]; k++) {
                    if (depth != records[page][j].items[i][k].depth) {
                        unsigned int count = resource->slot4();
                        resource->slot10(count);
                        if (resource->slot3() < 0)
                            break;
                        depth = records[page][j].items[i][k].depth;
                        resource->slot8(depth, 0);
                    }
                    corners[0].x = records[page][j].items[i][k].x;
                    corners[0].y = records[page][j].items[i][k].y;
                    corners[0].z = records[page][j].items[i][k].z;
                    corners[0].color = 0xffffff;
                    corners[0].u = records[page][j].items[i][k].left;
                    corners[0].v = records[page][j].items[i][k].top;
                    corners[1].x = corners[0].x + records[page][j].items[i][k].width;
                    corners[1].y = corners[0].y;
                    corners[1].z = records[page][j].items[i][k].z;
                    corners[1].color = 0xffffff;
                    corners[1].u = records[page][j].items[i][k].right;
                    corners[1].v = records[page][j].items[i][k].top;
                    corners[2].x = corners[0].x;
                    corners[2].y = corners[0].y + records[page][j].items[i][k].height;
                    corners[2].z = records[page][j].items[i][k].z;
                    corners[2].color = 0xffffff;
                    corners[2].u = records[page][j].items[i][k].left;
                    corners[2].v = records[page][j].items[i][k].bottom;
                    corners[3].x = corners[1].x;
                    corners[3].y = corners[2].y;
                    corners[3].z = records[page][j].items[i][k].z;
                    corners[3].color = 0xffffff;
                    corners[3].u = records[page][j].items[i][k].right;
                    corners[3].v = records[page][j].items[i][k].bottom;
                    resource->slot5(corners, 0);
                }
                unsigned int count = resource->slot4();
                if (count > 0)
                    resource->slot10(count);
                records[page][j].counts[i] = 0;
            }
        }
        unknown_4b0e8[page] = 0;
        setState_0003C310(saved);
        return;
    case 2:
    case 7:
        depth = 0.0f;
        return;
    default:
        return;
    }
}
