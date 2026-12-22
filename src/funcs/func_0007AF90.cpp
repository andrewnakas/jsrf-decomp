/* sym: ?func_00011C90@Object_0007AF80@@UAEXXZ = 0x0007AF90 */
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
    char unknown_34[0x10];
};

// A node with no virtual functions of its own (table 0x1C43D8 repeats Node's slots 1 to 15) and mask 7: its eye
// at 0x44 and target at 0x5c.
struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);

    Vector3 eye;
    char unknown_50[0xc];
    Vector3 target;
    char unknown_68[0xc];
    int unknown_74;
    char unknown_78[4];
    int unknown_7c;
    char unknown_80[0x14];
    int unknown_94;
};

struct Object_00011CA0 {
    void func_00011CA0();
};

// A camera shot: eye, target and two more values.
struct Shot_0007AF80 {
    Vector3 eye;
    Vector3 target;
    int unknown_18;
    int unknown_1c;
};

struct View_00050860 : Shot_0007AF80 {
    char unknown_20[0x20];
};

struct Path_00050860 {
    int unknown_00;
    unsigned int count;
};

void func_0005DC90(const View_00050860 *view, Path_00050860 *path, float time, View_00050860 *out);

// A step (0x30 bytes): the frame it lasts to, its flags, the player it follows (below 4), its path and its shot.
struct Step_0007AF80 {
    unsigned int end;
    unsigned int flags;
    unsigned int player;
    Path_00050860 *path;
    Shot_0007AF80 shot;
};

// The class whose table is at 0x1CCE70: walks a list of 0x30-byte steps. Overrides slots 1 and 3.
struct Object_0007AF80 : Object_00012170 {
    virtual ~Object_0007AF80();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    Step_0007AF80 *steps;
    unsigned int count;
    unsigned int index;
    unsigned int frame;
    float time;
    int ready;
    Shot_0007AF80 shot;
};

// The stage's player list (object 0xb): the ids of the four players at 0x1244.
struct Stage_0007AF90 {
    char unknown_0000[0x1244];
    int players[4];
};

struct Player_0007AF90 {
    char unknown_000[0x8d4];
    int body;
};

struct Body_0007AF90 {
    char unknown_000[0xca4];
    Vector3 position;
    char unknown_cb0[0x10];
    int angle;
};

struct Game {
    void *func_000128C0(int id);
    void func_000129B0();
};

extern Game *data_0022FCE0;

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);

// Slot 1: plays the current step. A step that follows a player (below 4) applies the player's position (flag 1),
// func_000129B0 (2) and angle (4) to the matrix stack; a step with a path takes its shot from the path at the
// current time (func_0005DC90; flag 0x100 wraps the time, otherwise it stops at the path's last point) and moves the
// time on by 0.5, one without transforms its shot through the matrix stack. Flags 0x10..0x80 aim at the mean
// position of the chosen players (12 higher). `ready` is 0 when a player the step needs is missing. Then the frame
// counter moves on (to the next step once past the step's end) and the shot becomes the node's eye and target.
void Object_0007AF80::func_00011C90()
{
    int aimFound;
    int followFound;
    int aim;
    Shot_0007AF80 shot;
    int follow;
    View_00050860 view;
    View_00050860 out;
    ready = 0;
    ((Object_00011CA0 *)this)->func_00011CA0();
    shot = steps[index].shot;
    aim = 0;
    aimFound = 0;
    follow = 0;
    followFound = 0;
    func_001BAA00();
    if (steps[index].player < 4) {
        follow = 1;
        Stage_0007AF90 *stage = (Stage_0007AF90 *)data_0022FCE0->func_000128C0(0xb);
        if (stage) {
            Player_0007AF90 *player =
                (Player_0007AF90 *)data_0022FCE0->func_000128C0(stage->players[steps[index].player]);
            if (player) {
                Body_0007AF90 *body = (Body_0007AF90 *)data_0022FCE0->func_000128C0(player->body);
                if (body) {
                    if (steps[index].flags & 1)
                        func_001BAAA0(&body->position.x);
                    if (steps[index].flags & 2)
                        data_0022FCE0->func_000129B0();
                    if (steps[index].flags & 8) {
                        // FAKEMATCH: retail's body of this branch is a lone `nop` (0x7B0E6), which the compiler never writes.
                        __asm nop
                    }
                    if (steps[index].flags & 4)
                        func_001BB330(body->angle);
                    followFound = 1;
                }
            }
        }
    }
    if (steps[index].path) {
        // FAKEMATCH: `spot` is &steps[index]. The volatile reads load index and steps again although the test above has
        // just loaded them (0x7B13A, 0x7B143); the equal arms and the one-pass loop put the scaled index in edx before
        // steps is loaded into eax (0x7B140 lea, 0x7B149 shl, 0x7B14C add).
        unsigned int at = *(volatile unsigned int *)&index;
        unsigned int triple;
        if (at > 4)
            triple = at * 3;
        else
            triple = at * 3;
        Step_0007AF80 *all = *(Step_0007AF80 *volatile *)&steps;
        Step_0007AF80 *spot;
        for (int once = 0; once < 1; once++) {
            all = (Step_0007AF80 *)((char *)all + triple * 16);
            spot = all;
        }
        if (spot->flags & 0x100) {
            float length = (float)spot->path->count;
            if (length <= time)
                time = time - length;
        } else {
            float last = (float)(spot->path->count - 1);
            if (last <= time)
                time = last;
        }
        view.eye.x = steps[index].shot.eye.x;
        view.eye.y = steps[index].shot.eye.y;
        view.eye.z = steps[index].shot.eye.z;
        view.target.x = steps[index].shot.target.x - steps[index].shot.eye.x;
        view.target.y = steps[index].shot.target.y - steps[index].shot.eye.y;
        view.target.z = steps[index].shot.target.z - steps[index].shot.eye.z;
        view.unknown_18 = steps[index].shot.unknown_1c;
        view.unknown_1c = steps[index].shot.unknown_18;
        func_0005DC90(&view, steps[index].path, time, &out);
        shot.eye.x = out.eye.x;
        shot.eye.y = out.eye.y;
        shot.eye.z = out.eye.z;
        shot.target.x = out.target.x;
        shot.target.y = out.target.y;
        shot.target.z = out.target.z;
        shot.unknown_18 = out.unknown_1c;
        shot.unknown_1c = out.unknown_18;
        time = time + 0.5f;
    } else {
        func_001BAB20(&shot.eye, &steps[index].shot.eye);
        func_001BAB20(&shot.target, &steps[index].shot.target);
    }
    if (steps[index].flags & 0xf0) {
        aim = 1;
        Vector3 sum;
        unsigned int found = 0;
        sum.x = 0.0f;
        sum.y = 0.0f;
        sum.z = 0.0f;
        unsigned int count = 0;
        Stage_0007AF90 *stage = (Stage_0007AF90 *)data_0022FCE0->func_000128C0(0xb);
        if (stage) {
            if (steps[index].flags & 0x10) {
                Player_0007AF90 *player = (Player_0007AF90 *)data_0022FCE0->func_000128C0(stage->players[0]);
                if (player) {
                    Body_0007AF90 *body = (Body_0007AF90 *)data_0022FCE0->func_000128C0(player->body);
                    if (body) {
                        sum.x = body->position.x;
                        sum.y = body->position.y;
                        sum.z = body->position.z;
                        count = 1;
                        found = 0x10;
                    }
                }
            }
            if (steps[index].flags & 0x20) {
                Player_0007AF90 *player = (Player_0007AF90 *)data_0022FCE0->func_000128C0(stage->players[1]);
                if (player) {
                    Body_0007AF90 *body = (Body_0007AF90 *)data_0022FCE0->func_000128C0(player->body);
                    if (body) {
                        sum.x += body->position.x;
                        sum.y += body->position.y;
                        sum.z += body->position.z;
                        count++;
                        found |= 0x20;
                    }
                }
            }
            if (steps[index].flags & 0x40) {
                Player_0007AF90 *player = (Player_0007AF90 *)data_0022FCE0->func_000128C0(stage->players[2]);
                if (player) {
                    Body_0007AF90 *body = (Body_0007AF90 *)data_0022FCE0->func_000128C0(player->body);
                    if (body) {
                        sum.x += body->position.x;
                        sum.y += body->position.y;
                        sum.z += body->position.z;
                        count++;
                        found |= 0x40;
                    }
                }
            }
            if (steps[index].flags & 0x80) {
                Player_0007AF90 *player = (Player_0007AF90 *)data_0022FCE0->func_000128C0(stage->players[3]);
                if (player) {
                    Body_0007AF90 *body = (Body_0007AF90 *)data_0022FCE0->func_000128C0(player->body);
                    if (body) {
                        sum.x += body->position.x;
                        sum.y += body->position.y;
                        sum.z += body->position.z;
                        count++;
                        found |= 0x80;
                    }
                }
            }
            if (found == (steps[index].flags & 0xf0))
                aimFound = 1;
            if (count > 0) {
                float scale = 1.0f / count;
                shot.target.x = sum.x * scale;
                shot.target.y = sum.y * scale;
                shot.target.z = sum.z * scale;
                shot.target.y += 12.0f;
            }
        }
    }
    func_001BAA50();
    ready = 1;
    if (aim && !aimFound)
        ready = 0;
    if (follow && !followFound)
        ready = 0;
    this->shot = shot;
    frame++;
    while (frame > steps[index].end) {
        if (index < count - 1) {
            index++;
            time = 0.0f;
        } else {
            index = count - 1;
            break;
        }
    }
    eye.x = this->shot.eye.x;
    eye.y = this->shot.eye.y;
    eye.z = this->shot.eye.z;
    target.x = this->shot.target.x;
    target.y = this->shot.target.y;
    target.z = this->shot.target.z;
    unknown_74 = this->shot.unknown_18;
    unknown_7c = this->shot.unknown_1c;
}
