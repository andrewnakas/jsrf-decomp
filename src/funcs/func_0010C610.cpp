/* sym: ?func_00011C90@Object_0010C2B0@@UAEXXZ = 0x0010C610 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

struct Game {
    void *func_000128C0(int id);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Object_0003E750 {
    int func_0003E830(int key, int);
};

extern Object_0003E750 data_002314B0;

int func_0003BEC0(int key);
int __fastcall func_0014CC60(int value, int low, int high);
void *func_00025700(unsigned int index, int first, int second, int third);

extern const Vector3 data_001D2160[][4];
extern const Vector3 data_001D2220[][4];
extern int data_0021C4B0[];
extern int data_0021C510[];

struct Info_0010C610 {
    char unknown_00[0x1c];
    int shared;
};

struct Stage_0010C610 {
    char unknown_0000[0x1040];
    Info_0010C610 *info;
};

struct Slot_0010C610 {
    char unknown_000[0x8d4];
    int playerId;
};

struct Player_0010C610 {
    char unknown_000[0xc9c];
    int teamKey;
    char unknown_ca0[0x31c];
    int character;
};

struct Model_0010C610 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Vertex_0010C610 {
    float x;
    float y;
    int index;
    unsigned int color;
    float u;
    float v;
};

struct Entry_0010C610 {
    Vector3 pos1;
    Vector3 pos2;
    char unknown_18[0xc];
    Vertex_0010C610 quad1[4];
    Vertex_0010C610 quad2[4];
    Model_0010C610 *spriteModel;
    Model_0010C610 *charModel;
    int charIndex;
    unsigned int color;
    int score;
    int kind;
    int team;
    int teamKey;
};

// A direct child of Node (table 0x1D22E0, constructor func_0010C2B0, destructor func_0010C5B0).
struct Object_0010C2B0 : Node {
    virtual ~Object_0010C2B0();
    virtual void func_00011C90();

    int unknown_040;
    void *resource;
    int unknown_048;
    Entry_0010C610 entries[4];
    int texture;
    int layout;
    int value_464;
    int value_468;
    int state;
    int gameType;
    int unknown_474;
    int mode;
    int count;
};

// Slot 1: 3-state multiplayer score HUD update: state 0 discovers active players (0xc..0xf), sets layout and compacts
// entries; state 1 loads HUD frame and character models with team colours and initialises digit quads; state 2 refreshes
// clamped (0..99) scores from func_0003BEC0 or data_002314B0.func_0003E830.
void Object_0010C2B0::func_00011C90()
{
    int shared = 0;
    switch (state) {
    case 0: {
        Stage_0010C610 *stage = (Stage_0010C610 *)data_0022FCE0->func_000128C0(9);
        if (stage && (shared = stage->info->shared) != 0) {
            switch (mode) {
            case 5:
                count = 2;
                break;
            case 6:
                count = 4;
                break;
            default:
                count = data_0022FCE0->func_000127E0(0xc);
                break;
            }
        } else {
            count = 4;
        }
        int found = 0;
        for (int i = 0; i < 4; i++) {
            Slot_0010C610 *slot = (Slot_0010C610 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (slot) {
                Player_0010C610 *player = (Player_0010C610 *)data_0022FCE0->func_000128C0(slot->playerId);
                if (player) {
                    entries[i].charIndex = data_0021C510[player->character];
                    entries[i].teamKey = player->teamKey;
                    found++;
                }
            }
        }
        if (found == count && found != 0 && count != 0) {
            state = 1;
            if (mode != 5) {
                if (count > 1) {
                    layout = count - 2;
                }
            } else {
                layout = 3;
            }
            if (!shared) {
                if (gameType == 5) {
                    entries[0].kind = 1;
                    entries[1].kind = 7;
                    entries[2].kind = 7;
                    entries[3].kind = 7;
                }
                entries[0].team = 1;
                entries[1].team = 2;
                entries[2].team = 2;
                entries[3].team = 2;
                layout = 3;
            }
            for (int i = 0; i < 4; i++) {
                if (entries[i].kind != 0) {
                    for (int j = 0; j < i; j++) {
                        if (entries[j].kind == 0) {
                            entries[j].kind = entries[i].kind;
                            entries[j].team = entries[i].team;
                            entries[j].charIndex = entries[i].charIndex;
                            entries[j].teamKey = entries[i].teamKey;
                            entries[i].kind = 0;
                            entries[i].team = 0;
                            entries[i].teamKey = 0;
                            entries[i].charIndex = -1;
                            break;
                        }
                    }
                }
            }
        }
        break;
    }
    case 1:
        for (int i = 0; i < 4; i++) {
            switch (entries[i].kind) {
            case 1:
                entries[i].spriteModel = (Model_0010C610 *)func_00025700(0xa, 0, 1, 0x81);
                entries[i].color = 0xfffa9c37;
                break;
            case 2:
                entries[i].spriteModel = (Model_0010C610 *)func_00025700(0xa, 0, 1, 0x82);
                entries[i].color = 0xffb4d400;
                break;
            case 3:
                entries[i].spriteModel = (Model_0010C610 *)func_00025700(0xa, 0, 1, 0x83);
                entries[i].color = 0xff007db8;
                break;
            case 4:
                entries[i].spriteModel = (Model_0010C610 *)func_00025700(0xa, 0, 1, 0x84);
                entries[i].color = 0xff00ab4a;
                break;
            case 5:
            case 7:
                entries[i].spriteModel = (Model_0010C610 *)func_00025700(0xa, 0, 1, 0x85);
                entries[i].color = 0xffff6400;
                break;
            }
            if (entries[i].team == 1) {
                entries[i].color = 0xffdcb400;
            } else if (entries[i].team == 2) {
                entries[i].color = 0xff009696;
            }
            entries[i].pos1.x = data_001D2160[layout][i].x;
            entries[i].pos1.y = data_001D2160[layout][i].y;
            entries[i].pos1.z = data_001D2160[layout][i].z;
            entries[i].pos2.x = data_001D2220[layout][i].x;
            entries[i].pos2.y = data_001D2220[layout][i].y;
            entries[i].pos2.z = data_001D2220[layout][i].z;
            entries[i].charModel = (Model_0010C610 *)func_00025700(0xd, data_0021C4B0[entries[i].charIndex], 0, 0);
            if (entries[i].spriteModel) {
                entries[i].spriteModel->flags &= ~1;
                entries[i].spriteModel->flags |= 1;
                entries[i].spriteModel->flags &= ~8;
            }
            if (entries[i].charModel) {
                entries[i].charModel->flags &= ~1;
                entries[i].charModel->flags |= 1;
                entries[i].charModel->flags &= ~8;
            }
            for (int k = 0; k < 4; k++) {
                entries[i].quad1[k].index = -1;
                entries[i].quad1[k].color = 0xffffff;
                entries[i].quad2[k].index = -1;
                entries[i].quad2[k].color = 0xffffff;
            }
        }
        state = 2;
        break;
    case 2:
        for (int i = 0; i < 4; i++) {
            if (entries[i].kind != 0) {
                if (gameType == 2 || gameType == 5) {
                    entries[i].score = func_0003BEC0(entries[i].teamKey);
                } else if (gameType == 3) {
                    entries[i].score = data_002314B0.func_0003E830(entries[i].teamKey, 0);
                }
                entries[i].score = func_0014CC60(entries[i].score, 0, 99);
            }
        }
        break;
    }
}
