/* sym: ??0Object_000780F0@@QAE@PAUNode@@HIHH@Z = 0x00078520 */
/* sym: ??1Object_000780F0@@UAE@XZ = 0x000780F0 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
    void *func_000128C0(int id);
    void func_00012AC0(int first, int second);
};

extern Game *data_0022FCE0;

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x24];
    unsigned int color_40;
    int unknown_44;
    unsigned int color_48;
    int unknown_4c;
    int value_50;
    char unknown_54[0x1c];
};

struct Object_00046670 {
    void func_00046700(const Light_00046920 *light);
    void func_00046740(Light_00046920 *light);
    void func_00046920(Light_00046920 *light);
    void func_00046940(int enable);
};

extern Object_00046670 data_001F93C8;

struct Object_00039BE0 {
    int func_00039DB0(int type, int index);
    int func_00039FD0();
    int func_0003A130(unsigned int id);
};

extern Object_00039BE0 data_001EFFB0;

struct Info_0004D460 {
    unsigned int total;
    unsigned int done;
    char unknown_008[0x10c];
    void *profile;
};

void func_0004EA50(Info_0004D460 *info);
void func_001166B0(int value);
int func_00118780(int value);
unsigned int func_0014C690(float value);

struct StageEntry_00078520 {
    int id;
    char unknown_04[0x10];
};

struct CursorTable_00078520 {
    int words[0x1c];
};

extern int data_0021C510[];
extern StageEntry_00078520 data_0021C270[];
extern CursorTable_00078520 data_0020D140;

struct Object9_00078520 {
    char unknown_0000[0x104c];
    unsigned int stageKey;
};

struct Player_00078520 {
    char unknown_000[0xca4];
    Vector3 position;
    char unknown_cb0[0x10];
    int yaw;
    char unknown_cc4[0x2f8];
    int characterId;
};

struct Marker_00078520 {
    char unknown_00[0x10];
};

struct Object1163_00078520 {
    char unknown_000[0x14c];
    Marker_00078520 markers[1];
    char unknown_15c[0xbf0];
    unsigned int count;
};

struct Repeat_00078520 {
    int count;
    int limit;
};

struct ActorEntry_00078520 {
    int id;
    Vector3 position;
    int yaw;
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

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

struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);
    virtual ~Object_00012170();

    char unknown_44[0x50];
    int unknown_94;
};

struct Object_00077BF0 {
    void func_00077AE0();
};

struct Object_000780F0 : Object_00012170 {
    Object_000780F0(Node *owner, int id, unsigned int flags, int mode, int value);
    virtual ~Object_000780F0();

    int unknown_098;
    int unknown_09c;
    CursorTable_00078520 *cursors;
    void *pages[7];
    int values_0c0[6];
    Repeat_00078520 repeats[10];
    int state;
    int flags_12c;
    int value_130;
    unsigned int stageKey_134;
    unsigned int stageHigh_138;
    unsigned int stageLow_13c;
    int value_140;
    int hasUnlockedStage;
    int unknown_148;
    int character_14c;
    int unknown_150;
    int unlockedStages[23];
    int value_1b0;
    int value_1b4;
    unsigned int total_1b8;
    unsigned int done_1bc;
    unsigned int percent_1c0;
    void *profile;
    ActorEntry_00078520 actors[32];
    int actorCount;
    Marker_00078520 *markers;
    unsigned int markerCount;
    int mode;
    int page;

    void func_000777A0();
    void func_000778D0();
    void func_00078210(int first, int second);
};

// Constructs the pause/garage menu node: snapshots stage/player/marker/progress state, builds menu pages for `mode`,
// spawns initial child UI via func_00078210, configures lighting, and plays menu music/sound setup.
Object_000780F0::Object_000780F0(Node *owner, int id, unsigned int flags, int mode, int value)
    : Object_00012170(owner, id, flags)
{
    func_001166B0(1);
    state = 0;
    unknown_09c = 0;
    unknown_098 = 0;
    data_0022FCE0->func_000127C0(0x1a1, 0);
    data_0022FCE0->func_000127C0(0x1ae, 0);
    data_0022FCE0->func_000127C0(0x19b, 0);
    data_0022FCE0->func_000127C0(0x19c, 0);
    data_0022FCE0->func_000127C0(0x19d, 0);
    this->mode = mode;
    value_130 = value;
    page = 0;
    cursors = 0;
    for (int p = 0; p < 7; p++) {
        pages[p] = 0;
    }
    unknown_148 = 0;
    profile = 0;
    character_14c = data_0021C510[data_0022FCE0->func_000127E0(0xd)];

    Info_0004D460 info;
    func_0004EA50(&info);
    profile = info.profile;

    for (int i = 0; i < 10; i++) {
        repeats[i].count = 0;
        repeats[i].limit = 15;
    }
    repeats[4].count = -1;
    repeats[5].count = -1;
    value_140 = value;

    Object9_00078520 *obj9 = (Object9_00078520 *)data_0022FCE0->func_000128C0(9);
    if (obj9) {
        stageKey_134 = obj9->stageKey;
        stageHigh_138 = obj9->stageKey >> 16;
        stageLow_13c = obj9->stageKey & 0xffff;
    } else {
        stageKey_134 = 0;
        stageHigh_138 = 0;
        stageLow_13c = 0;
    }

    for (int j = 0; j < 6; j++) {
        values_0c0[j] = 0;
    }
    flags_12c = 0;
    actorCount = 0;
    for (unsigned int actorId = 0x2c; actorId <= 0x4b; actorId++) {
        Player_00078520 *actor = (Player_00078520 *)data_0022FCE0->func_000128C0(actorId);
        if (actor) {
            if (actorId == 0x2c) {
                actors[actorCount].id = actor->characterId;
            } else {
                actors[actorCount].id = -1;
            }
            actors[actorCount].position = actor->position;
            actors[actorCount].yaw = actor->yaw;
            actorCount++;
        }
    }

    Object1163_00078520 *obj1163 = (Object1163_00078520 *)data_0022FCE0->func_000128C0(0x1163);
    markerCount = obj1163->count;
    if (markerCount) {
        markers = (Marker_00078520 *)operator new(markerCount * 16);
        memcpy(markers, obj1163->markers, markerCount * 16);
    } else {
        markers = 0;
    }

    value_1b0 = data_001EFFB0.func_00039FD0();
    value_1b4 = data_001EFFB0.func_0003A130(obj9->stageKey);
    done_1bc = info.done;
    total_1b8 = info.total;
    if (info.total > 0) {
        percent_1c0 = func_0014C690((float)info.done / (float)info.total * 100.0f);
    } else {
        percent_1c0 = 0;
    }

    hasUnlockedStage = 0;
    for (unsigned int s = 0; s < 23; s++) {
        if (s != 14 && (s <= 15 || s > 21) && data_001EFFB0.func_00039DB0(3, data_0021C270[s].id)) {
            unlockedStages[s] = 1;
            hasUnlockedStage = 1;
        } else {
            unlockedStages[s] = 0;
        }
    }

    cursors = (CursorTable_00078520 *)operator new(sizeof(CursorTable_00078520));
    *cursors = data_0020D140;
    func_000777A0();
    switch (this->mode) {
    case 1:
        ((Object_00077BF0 *)this)->func_00077AE0();
    case 0:
        func_000778D0();
        break;
    }
    func_00078210(page, 1);

    Light_00046920 light;
    data_001F93C8.func_00046920(&light);
    light.direction.x = 0.0f;
    light.direction.y = 0.0f;
    light.direction.z = 1.0f;
    light.value_50 = 0;
    light.color_04 = 0xffffff;
    light.color_08 = 0;
    data_001F93C8.func_00046700(&light);
    data_001F93C8.func_00046740(&light);
    data_001F93C8.func_00046940(0);

    sortKey = 20;
    data_0022FCE0->func_00012AC0(0x469696, 1);
    func_00118780(1);
}
