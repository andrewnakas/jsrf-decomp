/* sym: ?func_00011C90_1@Object_000969E0@@UAEXXZ = 0x00097870 */
/* sym: ??0Object_00096DC0@@QAE@PAUNode@@HIPAUObject_000969E0@@H@Z = 0x00096DC0 */

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Plane_0007F030 {
    char unknown_00[0x10];
    Vector3 normal;
};

float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    void func_000606C0(int key, Vector3 *value);
    void func_00060730(int key, Vector3 *value);
    void func_000607B0(int key);
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

struct BonePair_00097870 {
    int first;
    int second;
};

extern BonePair_00097870 data_0020E41C[2];

struct Player_00097870 {
    char unknown_000[0xce0];
    Vector3 bones[20];
    char unknown_dd0[0x80];
    int mode_e50;
    char unknown_e54[0x50];
    Plane_0007F030 plane;
};

struct Segment_000969E0 {
    Vector3 start;
    Vector3 end;
};

struct Pair_000969E0 {
    int first;
    int second;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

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

    Node *func_00011BD0();
};

struct Object_000969E0;

struct Object_00096DC0 : Node {
    Object_00096DC0(Node *owner, int id, unsigned int flags, Object_000969E0 *source, int index);
    char unknown_040[0xf14];
};

struct Object_000969E0 : Node {
    virtual void func_00011C90_1();

    int unknown_040;
    Segment_000969E0 current[2];
    void *buffers[2];
    Segment_000969E0 segments[2][120];
    Pair_000969E0 pairs[2][120];
    unsigned int counts[2];
    int unknown_1e84;
    int unknown_1e88;
    int keys[2][2];
};

// Slot 2: updates the two skate-trail ribbons while the parent player is in mode 4, projecting foot bone pairs onto
// the ground plane, driving two spark effects per ribbon on object 0xe8, and spawning detached trail copies
// (Object_00096DC0) when mode 4 ends or a ribbon reaches 120 segments.
void Object_000969E0::func_00011C90_1()
{
    Player_00097870 *player = (Player_00097870 *)func_00011BD0();
    Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    unsigned int i = 0;
    do {
        current[i].start.x = player->bones[data_0020E41C[i].first].x;
        current[i].start.y = player->bones[data_0020E41C[i].first].y;
        current[i].start.z = player->bones[data_0020E41C[i].first].z;
        current[i].end.x = player->bones[data_0020E41C[i].second].x;
        current[i].end.y = player->bones[data_0020E41C[i].second].y;
        current[i].end.z = player->bones[data_0020E41C[i].second].z;
        i++;
    } while (i < 2);

    for (unsigned int side = 0; side < 2; side++) {
        if (player->mode_e50 == 4 && counts[side] < 120) {
            Plane_0007F030 *plane = &player->plane;
            for (unsigned int k = counts[side]; k > 0; k--) {
                segments[side][k].start = segments[side][k - 1].start;
                segments[side][k].end = segments[side][k - 1].end;
                pairs[side][k].first = pairs[side][k - 1].first;
                pairs[side][k].second = pairs[side][k - 1].second;
            }
            Vector3 proj;
            func_0014BD00(&proj, &current[side].start, plane);
            segments[side][0].start.x = plane->normal.x * 0.5f + proj.x;
            segments[side][0].start.y = plane->normal.y * 0.5f + proj.y;
            segments[side][0].start.z = plane->normal.z * 0.5f + proj.z;
            func_0014BD00(&proj, &current[side].end, plane);
            segments[side][0].end.x = plane->normal.x * 0.5f + proj.x;
            segments[side][0].end.y = plane->normal.y * 0.5f + proj.y;
            segments[side][0].end.z = plane->normal.z * 0.5f + proj.z;
            if (effects && counts[side] > 1) {
                if (keys[side][0] < 0) {
                    keys[side][0] = effects->func_000651E0(9, &segments[side][0].start, 0);
                } else {
                    Vector3 delta;
                    delta.x = segments[side][1].start.x - segments[side][0].start.x;
                    delta.y = segments[side][1].start.y - segments[side][0].start.y;
                    delta.z = segments[side][1].start.z - segments[side][0].start.z;
                    effects->func_000606C0(keys[side][0], &segments[side][0].start);
                    effects->func_00060730(keys[side][0], &delta);
                }
                if (keys[side][1] < 0) {
                    keys[side][1] = effects->func_000651E0(9, &segments[side][0].end, 0);
                } else {
                    Vector3 delta;
                    delta.x = segments[side][1].end.x - segments[side][0].end.x;
                    delta.y = segments[side][1].end.y - segments[side][0].end.y;
                    delta.z = segments[side][1].end.z - segments[side][0].end.z;
                    effects->func_000606C0(keys[side][1], &segments[side][0].end);
                    effects->func_00060730(keys[side][1], &delta);
                }
            }
            if (counts[side] > 0) {
                pairs[side][0].second = 0x80;
                pairs[side][0].first = 0x80;
            } else {
                pairs[side][0].second = 0;
                pairs[side][0].first = 0;
            }
            counts[side]++;
        } else {
            if (effects) {
                if (keys[side][0] >= 0) {
                    effects->func_000607B0(keys[side][0]);
                }
                if (keys[side][1] >= 0) {
                    effects->func_000607B0(keys[side][1]);
                }
                keys[side][0] = -1;
                keys[side][1] = -1;
            }
            if (counts[side] > 1) {
                new Object_00096DC0(this, -1, 0, this, side);
            }
            counts[side] = 0;
        }
    }
}
