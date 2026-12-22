// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

// A motion: its frame count at +0x2.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

int func_0004A7F0(int first, int second);
int func_0004A820(int from, int to, int step);
int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);
int func_0005E7B0(void *target, int first, int second, int third, int fourth);
void func_0005EAF0(void *target, Motion_0005F060 *first, float firstTime, Motion_0005F060 *second, float secondTime,
                   Motion_0005F060 *blend, float blendTime);
int func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend,
                  float blendTime, float weight);
int func_001186D0(int handle);
int func_00118710(int handle);
int func_00118BD0(int handle, Vector3 *position);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C6B0(const Vector3 *vector);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

struct __declspec(align(16)) Vector4_0009DC60 {
    float x;
    float y;
    float z;
    float w;
};

// The blend curve at +0x80: slot 8 evaluates it at t.
struct Curve_0009DC60 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void __stdcall slot8(Vector4_0009DC60 *out, float t);
};

// A 16-byte record kept by Object_00015D50: a position and a size.
struct Record_00015D10 {
    Vector3 position;
    float size;
};

// An effect (constructor 0x15420, size 0x118).
struct Object_00015D50 {
    void func_00015520();
    void func_00015D10(const Record_00015D10 *record);
};

// A model: its pose target at +0x8.
struct Object_00047470 {
    char unknown_00[8];
    void *target;

    void func_00047970(void *motion, int frame);
    void func_000480C0(unsigned int index);
};

// The game object at data_0022FCE0.
struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

// The object at 0x251F5C: a table of floats.
struct Object_000694A0 {
    float func_000694A0(unsigned int index);
};

extern Object_000694A0 data_00251F5C;

// The ground at data_0020C6C0.
struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

// An entry of the table at data_002314B0.
struct Entry_0003E720 {
    char unknown_00[0xa4];
    unsigned int flags_a4;
    char unknown_a8[0x20];
    float value_c8;
    float value_cc;
};

// The table at data_002314B0.
struct Object_0003E750 {
    Entry_0003E720 *func_0003E720(int key);
};

extern Object_0003E750 data_002314B0;

// One entry (0x30 bytes) of the pairs at data_002104A0: what a motion does.
struct Entry_002104A0 {
    unsigned int kind;
    float speed0;
    float speed1;
    int first;
    int second;
    unsigned int blendMode_14;
    float blendStep_18;
    unsigned int blendMode;
    float blendStep;
    unsigned int mode_24;
    int unknown_28;
    unsigned int flags_2c;
};

// Frame flags of motions 3/4 and 13 (0x20E740, 0x20E75C), 9 (0x20E778, 0x20E794) and 10 (0x20E7B0).
extern unsigned char data_0020E740[];
extern unsigned char data_0020E75C[];
extern unsigned char data_0020E778[];
extern unsigned char data_0020E794[];
extern unsigned char data_0020E7B0[];
extern int data_0020E8DC[];
extern int data_0020E8EC[];
extern int data_0020E8FC[];

// A joint: its angle at +0x2.
struct Joint_0009E910 {
    short unknown_00;
    short angle;
};

struct Node_0009E910 {
    char unknown_00[8];
    Joint_0009E910 *joint;
};

// The pose at +0x9a4: its root joint through +0x4 and +0x8.
struct Pose_0009E910 {
    int unknown_00;
    Node_0009E910 *node;
};

// One of the 0x15 bones at +0x4c.
struct Bone_0009E910 {
    Vector3 position;
    unsigned int index;
};

// A 4-byte face entry: three face values (1, 5 and 9 mean none) and flags for +0xe54.
struct Face_0009E910 {
    unsigned char first;
    unsigned char second;
    unsigned char third;
    unsigned char flags;
};

// Faces by frame for the motion with a key.
struct Track_0009E910 {
    int key;
    Face_0009E910 *faces;
    unsigned int count;
    int unknown_0c;
};

// The tracks at +0x68 and their count at +0x1f0.
struct Tracks_0009E910 {
    Track_0009E910 tracks[31];
    unsigned int count;
};

// A point of an effect group.
struct Item_0009E910 {
    Vector3 position;
    float size;
    unsigned int bone;
    int active;
    char unknown_18[8];
};

// One of the ten effect groups (0x250 bytes) at +0x54.
struct Group_0009E910 {
    char unknown_000[0x34];
    unsigned int bone;
    int enabled;
    char unknown_03c[0x14];
    Item_0009E910 items[8];
    char unknown_150[0x100];
};

// The player's settings table at +0xc90.
struct Table_0009E910 {
    char unknown_00[8];
    float value_08;
    char unknown_0c[0x14];
    int limit_20;
    char unknown_24[0x84];
    float value_a8;
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 {
    char unknown_000[0x4c];
    Bone_0009E910 *bones_4c;
    Face_0009E910 *faces_50;
    Group_0009E910 *groups_54;
    char unknown_058[0x10];
    Tracks_0009E910 *tracks_68;
    char unknown_06c[0x14];
    Curve_0009DC60 *curve_80;
    char unknown_084[0x94];
    int value_118;
    int motion_11c;
    char unknown_120[0xc];
    float value_12c;
    char unknown_130[0x334];
    int value_464;
    char unknown_468[0x538];
    int pose_9a0;
    Pose_0009E910 *pose_9a4;
    int pose_9a8;
    char unknown_9ac[0x4];
    int pose_9b0;
    int pose_9b4;
    char unknown_9b8[0x8];
    float blend_9c0;
    int value_9c4;
    char unknown_9c8[0x8];
    float weight_9d0;
    float value_9d4;
    int value_9d8;
    float weight_9dc;
    float speed_9e0;
    int face_9e4;
    char unknown_9e8[0x18];
    float weight_a00;
    float time_a04;
    int index_a08;
    int value_a0c;
    int index_a10;
    int count_a14;
    float time_a18;
    float weight_a1c;
    float weight_a20;
    float time_a24;
    int index_a28;
    int count_a2c;
    float time_a30;
    float weight_a34;
    int index_a38;
    float time_a3c;
    int key_a40;
    char unknown_a44[0x2c];
    float lean_a70;
    char unknown_a74[0xe6];
    unsigned short sound_b5a;
    char unknown_b5c[0x11c];
    int sound_c78;
    int handle_c7c;
    char unknown_c80[0x4];
    int handle_c84;
    char unknown_c88[0x8];
    Table_0009E910 *table_c90;
    char unknown_c94[0x10];
    Vector3 position_ca4;
    Vector3 previous_cb0;
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    int angle_cc8;
    int angle_ccc;
    int angle_cd0;
    float speed_cd4;
    char unknown_cd8[0x8];
    Vector3 points_ce0[22];
    Vector3 delta_de8;
    float length_df4;
    float value_df8;
    char unknown_dfc[0x14];
    float value_e10;
    float value_e14;
    float value_e18;
    float value_e1c;
    char unknown_e20[0x18];
    int value_e38;
    int value_e3c;
    char unknown_e40[0x10];
    int state_e50;
    unsigned int flags_e54;
    char unknown_e58[0x8];
    unsigned int timer_e60;
    char unknown_e64[0x8];
    int motion_e6c;
    int alternate_e70;
    char unknown_e74[0x8];
    int pose_e7c;
    float time_e80;
    char unknown_e84[0x9c];
    Object_00047470 *models_f20[15];
    Object_00015D50 *effects_f5c[10];
    float height_f84;
    int model_f88;
    int value_f8c;
    int value_f90;
    int value_f94;
    int count_f98;
    char unknown_f9c[0xa0];
    int value_103c;
    int key_1040;
    char unknown_1044[0xbc];
    float value_1100;
    float value_1104;
    char unknown_1108[0x18];
    int value_1120;
    unsigned int value_1124;
    char unknown_1128[0x48];
    int value_1170;
    int value_1174;

    void func_0009D030();
    void func_0009D0C0();
    void func_0009D260();
    void func_0009D5E0();
    void func_0009D7E0();
    void func_0009D870();
    void func_0009D990();
    void func_0009DB30();
    void func_0009DBD0();
    void func_0009DC60();
    void func_0009DF80();
    void func_0009E5A0();
    unsigned int func_0007FCC0();
    Entry_002104A0 *func_000A0120(int index);
    Motion_0005F060 *func_000A0150(int index, int plain);
    int func_000A01A0(int index);
    int func_000A0240(int index);
    int func_000A1C50();
    void func_000A1CA0();
    void func_000A1FE0();
    int func_000A2150(int which);
    void func_000A2200(int kind);
    void func_0009E910();
};

// The player's motion update: switches to the motion asked for at +0x11c (carrying the root joint's turn into the
// angles), runs the motion's kind (func_0009D030 ... func_0009E5A0), blends the transition, picks the face, runs the
// five overlay layers, turns the body angles towards their targets, keeps the two looping sounds, poses the bones and
// effects, eases +0xdf8 by the motion's mode and finds the ground under the player.
void Object_000A1C50::func_0009E910()
{
    float previous = time_e80;
    flags_e54 = 0;
    if (motion_11c != motion_e6c) {
        int keep;
        func_0005E7B0(models_f20[0]->target, (int)pose_9a4, 0, pose_e7c, 0);
        if ((func_000A0120(motion_e6c)->flags_2c & 1) && motion_11c == 0x11) {
            keep = 1;
        } else {
            keep = 0;
        }
        if ((func_000A0120(motion_e6c)->flags_2c & 2) && !keep && func_000A0120(motion_11c)->kind != 8) {
            if (alternate_e70) {
                Joint_0009E910 *joint = pose_9a4->node->joint;
                if (joint) {
                    int angle = joint->angle + angle_cc0 + 0x8000;
                    angle_cc0 = angle;
                    angle_ccc = angle;
                    joint->angle = (short)0x8000;
                }
            } else {
                Joint_0009E910 *joint = pose_9a4->node->joint;
                if (joint) {
                    int angle = joint->angle + angle_cc0;
                    angle_cc0 = angle;
                    angle_ccc = angle;
                    joint->angle = 0;
                }
            }
        }
        if (func_000A0120(motion_11c)->flags_2c & 0x40) {
            Joint_0009E910 *joint = pose_9a4->node->joint;
            if (joint) {
                int angle = joint->angle + angle_cc0;
                angle_cc0 = angle;
                angle_ccc = angle;
                joint->angle = 0;
            }
            speed_cd4 *= -1.0f;
            value_12c *= -1.0f;
        }
        blend_9c0 = func_000A0120(motion_11c)->blendStep_18;
        if ((motion_e6c == 6 && motion_11c == 7) || (motion_e6c == 7 && motion_11c == 6)) {
            blend_9c0 = 1.0f;
        } else {
            if (!keep) {
                time_e80 = 0.0f;
            }
            if (motion_11c == 7) {
                weight_9d0 = 1.0f;
            }
            if (motion_11c == 6) {
                weight_9d0 = 0.0f;
            }
        }
        value_9c4 = 0;
        if (motion_11c == 4) {
            int turn = value_1120 < 0 ? -value_1120 : value_1120;
            if (turn < 0x18e3) {
                value_9d4 = turn * 0.00015696124f;
            } else {
                value_9d4 = 1.0f;
            }
        }
        if (motion_11c != 0x13) {
            if (func_000A0120(motion_e6c)->flags_2c & 8) {
                alternate_e70 = 1;
            } else if (func_000A0120(motion_e6c)->flags_2c & 0x20) {
                alternate_e70 = 0;
            }
            if (func_000A0120(motion_11c)->flags_2c & 4) {
                alternate_e70 = 1;
            } else if (func_000A0120(motion_11c)->flags_2c & 0x10) {
                alternate_e70 = 0;
            }
        }
    }
    value_9d8 = 0;
    motion_e6c = motion_11c;
    face_9e4 = -1;
    switch (func_000A0120(motion_11c)->kind) {
    case 0:
        func_0009D030();
        break;
    case 1:
        func_0009D0C0();
        break;
    case 3:
    case 4: {
        if ((value_1124 > 0 || timer_e60 > 0) && !value_1170 && !value_1174) {
            weight_9dc += 0.083333336f;
            if (weight_9dc > 1.0f) {
                weight_9dc = 1.0f;
            }
        } else {
            weight_9dc -= 0.083333336f;
            if (weight_9dc < 0.0f) {
                weight_9dc = 0.0f;
            }
        }
        func_0009D260();
        func_0009D5E0();
        func_0005EC20(models_f20[0]->target, pose_9a0, 0, pose_9b0, 0, (Motion_0005F060 *)pose_9b4, 0.0f, weight_9d0);
        if (weight_9dc > 0.0f && !alternate_e70) {
            flags_e54 |= 0x4000;
        }
        float speed;
        if (speed_cd4 < 0.9259259f) {
            weight_9d0 -= 0.083333336f;
            if (weight_9d0 < 0.0f) {
                weight_9d0 = 0.0f;
            }
            speed = (speed_9e0) * func_000A0120(motion_e6c)->speed0;
        } else {
            weight_9d0 += 0.083333336f;
            if (weight_9d0 > 1.0f) {
                weight_9d0 = 1.0f;
            }
            if ((lean_a70 < 0.0f ? -lean_a70 : lean_a70) < 0.1f) {
                speed = (speed_9e0) * func_000A0120(motion_e6c)->speed0;
            } else {
                float lean = lean_a70 < 0.0f ? -lean_a70 : lean_a70;
                speed = (lean + 1.0f) * func_000A0120(motion_e6c)->speed0;
            }
        }
        if (timer_e60 > 0) {
            speed = 0.8f;
        } else if (value_1124 > 0) {
            speed = 0.65f;
        } else if (func_0007FCC0() || speed > 1.0f) {
            speed = 1.0f;
        }
        unsigned char step = data_0020E740[(int)time_e80];
        unsigned char kick = data_0020E75C[(int)time_e80];
        func_0005E030(func_000A0150(0, 0), &time_e80, speed, 0);
        unsigned char stepNow = data_0020E740[(int)time_e80];
        unsigned char kickNow = data_0020E75C[(int)time_e80];
        if ((!step && stepNow == 1) || (!kick && kickNow == 1)) {
            func_000A2200(0);
        }
        break;
    }
    case 2:
        func_0009D7E0();
        break;
    case 5:
        func_0009D870();
        break;
    case 9: {
        unsigned char step = data_0020E778[(int)time_e80];
        unsigned char kick = data_0020E794[(int)time_e80];
        func_0009D990();
        unsigned char stepNow = data_0020E778[(int)time_e80];
        unsigned char kickNow = data_0020E794[(int)time_e80];
        if ((!step && stepNow == 1) || (!kick && kickNow == 1)) {
            func_000A2200(1);
        }
        break;
    }
    case 10: {
        unsigned char step = data_0020E7B0[(int)time_e80];
        func_0009DB30();
        if (!step && data_0020E7B0[(int)time_e80] == 1) {
            func_000A2200(1);
        }
        break;
    }
    case 11:
        func_0009DBD0();
        break;
    case 6:
        func_0009DC60();
        break;
    case 7:
        func_0009DF80();
        break;
    case 12:
        func_0009E5A0();
        break;
    case 13: {
        unsigned char step = data_0020E740[(int)time_e80];
        unsigned char kick = data_0020E75C[(int)time_e80];
        func_0009DC60();
        unsigned char stepNow = data_0020E740[(int)time_e80];
        unsigned char kickNow = data_0020E75C[(int)time_e80];
        if ((!step && stepNow == 1) || (!kick && kickNow == 1)) {
            func_000A2200(0);
        }
        break;
    }
    }
    if (motion_e6c == 0xc3) {
        if (value_1104 < 1.0f) {
            func_0005EC20(models_f20[0]->target, pose_e7c, 0, (int)pose_9a4, 0, (Motion_0005F060 *)pose_9a0, 0.0f,
                          value_1104);
            value_1104 += 1.0f / (value_1100 * 60.0f);
        } else {
            func_0005E7B0(models_f20[0]->target, pose_e7c, 0, pose_9a0, 0);
        }
    } else if (blend_9c0 < 1.0f) {
        float weight;
        switch (func_000A0120(motion_e6c)->blendMode_14) {
        case 0:
        case 1:
            weight = blend_9c0;
            break;
        case 2: {
            Vector4_0009DC60 out;
            curve_80->slot8(&out, blend_9c0);
            weight = out.y;
            break;
        }
        }
        func_0005EC20(models_f20[0]->target, pose_e7c, 0, (int)pose_9a4, 0, (Motion_0005F060 *)pose_9a0, 0.0f, weight);
        blend_9c0 += func_000A0120(motion_e6c)->blendStep_18;
    } else {
        func_0005E7B0(models_f20[0]->target, pose_e7c, 0, pose_9a0, 0);
    }
    if (face_9e4 >= 0) {
        Face_0009E910 *face = &faces_50[face_9e4];
        value_f8c = face->first;
        value_f90 = face->second;
        value_f94 = face->third;
        flags_e54 |= face->flags;
    } else {
        value_f8c = 1;
        value_f90 = 5;
        value_f94 = 9;
    }
    int key = func_000A01A0(face_9e4);
    for (unsigned int i = 0; i < tracks_68->count; i++) {
        Track_0009E910 *track = &tracks_68->tracks[i];
        if (track->key == key) {
            unsigned int frame = (int)time_e80;
            if (frame < track->count) {
                value_f8c = track->faces[frame].first;
                value_f90 = track->faces[frame].second;
                value_f94 = track->faces[frame].third;
                flags_e54 |= track->faces[frame].flags;
            }
        }
    }
    if (state_e50 == 0x19) {
        int value = data_0022FCE0->func_000127E0(0x193);
        if (value != -1) {
            value_f8c = data_0020E8DC[value];
        }
        value = data_0022FCE0->func_000127E0(0x194);
        if (value != -1) {
            value_f90 = data_0020E8EC[value];
        }
        value = data_0022FCE0->func_000127E0(0x195);
        if (value != -1) {
            value_f94 = data_0020E8FC[value];
        }
    }
    if (!value_a0c) {
        int first = 1;
        int second = 5;
        int third = 9;
        unsigned int flags = 0;
        if (count_a2c > 0) {
            weight_a34 += 1.0f;
            if (weight_a34 > 1.0f) {
                weight_a34 = 1.0f;
            }
            count_a2c--;
        } else if (weight_a34 > 0.0f) {
            weight_a34 -= 1.0f;
            if (weight_a34 < 0.0f) {
                weight_a34 = 0.0f;
            }
        }
        if (weight_a34 > 0.0f) {
            Face_0009E910 *face = &faces_50[index_a28];
            if (face->first != 1) {
                first = face->first;
            }
            if (face->second != 5) {
                second = face->second;
            }
            if (face->third != 9) {
                third = face->third;
            }
            flags |= face->flags;
            if (!func_000A0240(index_a28)) {
                func_0005E030(func_000A0150(index_a28, 0), &time_a30, 0.5f, 0);
            } else {
                func_0005E030(func_000A0150(index_a28, 0), &time_a30, 0.5f, 1);
            }
            func_0005E7B0(models_f20[0]->target, pose_9a8, 0, pose_e7c, 0);
            func_0005EAF0(models_f20[0]->target, (Motion_0005F060 *)pose_9a8, 0.0f, (Motion_0005F060 *)pose_9a8, 0.0f,
                          func_000A0150(index_a28, 0), time_a30);
            func_0005EC20(models_f20[0]->target, pose_e7c, 0, pose_e7c, 0, (Motion_0005F060 *)pose_9a8, 0.0f,
                          weight_a34);
        }
        if (value_e38 || weight_a00 > 0.0f) {
            if (value_e38) {
                Face_0009E910 *face = &faces_50[index_a08];
                if (face->first != 1) {
                    first = face->first;
                }
                if (face->second != 5) {
                    second = face->second;
                }
                if (face->third != 9) {
                    third = face->third;
                }
                flags |= face->flags;
                if (value_e3c) {
                    flags_e54 |= 0x40;
                } else {
                    flags_e54 |= 0x20;
                }
                weight_a00 += 0.083333336f;
                if (weight_a00 > 1.0f) {
                    weight_a00 = 1.0f;
                }
                if (func_0005E030(func_000A0150(index_a08, 0), &time_a04, 0.5f, 1)) {
                    value_e3c = 0;
                    value_e38 = 0;
                    value_464 = 0;
                }
            } else {
                weight_a00 -= 0.083333336f;
                if (weight_a00 < 0.0f) {
                    weight_a00 = 0.0f;
                }
            }
            func_0005E7B0(models_f20[0]->target, pose_9a8, 0, pose_e7c, 0);
            func_0005EAF0(models_f20[0]->target, (Motion_0005F060 *)pose_9a8, 0.0f, (Motion_0005F060 *)pose_9a8, 0.0f,
                          func_000A0150(index_a08, 0), time_a04);
            func_0005EC20(models_f20[0]->target, pose_e7c, 0, pose_e7c, 0, (Motion_0005F060 *)pose_9a8, 0.0f,
                          weight_a00);
        }
        if (count_a14 > 0) {
            weight_a1c += 0.083333336f;
            if (weight_a1c > 1.0f) {
                weight_a1c = 1.0f;
            }
            count_a14--;
        } else if (weight_a1c > 0.0f) {
            weight_a1c -= 0.083333336f;
            if (weight_a1c < 0.0f) {
                weight_a1c = 0.0f;
            }
        }
        if (weight_a1c > 0.0f) {
            Face_0009E910 *face = &faces_50[index_a10];
            if (face->first != 1) {
                first = face->first;
            }
            if (face->second != 5) {
                second = face->second;
            }
            if (face->third != 9) {
                third = face->third;
            }
            flags |= face->flags;
            if (!func_000A0240(index_a10)) {
                func_0005E030(func_000A0150(index_a10, 0), &time_a18, 0.5f, 0);
            } else {
                func_0005E030(func_000A0150(index_a10, 0), &time_a18, 0.5f, 1);
            }
            func_0005E7B0(models_f20[0]->target, pose_9a8, 0, pose_e7c, 0);
            func_0005EAF0(models_f20[0]->target, (Motion_0005F060 *)pose_9a8, 0.0f, (Motion_0005F060 *)pose_9a8, 0.0f,
                          func_000A0150(index_a10, 0), time_a18);
            func_0005EC20(models_f20[0]->target, pose_e7c, 0, pose_e7c, 0, (Motion_0005F060 *)pose_9a8, 0.0f,
                          weight_a1c);
        }
        if (func_0007FCC0()) {
            weight_a20 += 0.083333336f;
            if (weight_a20 > 1.0f) {
                weight_a20 = 1.0f;
            }
        } else {
            weight_a20 -= 0.083333336f;
            if (weight_a20 < 0.0f) {
                weight_a20 = 0.0f;
            }
        }
        if (weight_a20 > 0.0f) {
            if (faces_50[0xef].first != 1) {
                first = faces_50[0xef].first;
            }
            if (faces_50[0xef].second != 5) {
                second = faces_50[0xef].second;
            }
            if (faces_50[0xef].third != 9) {
                third = faces_50[0xef].third;
            }
            flags |= faces_50[0xef].flags;
            func_0005E030(func_000A0150(0xef, 0), &time_a24, 0.5f, 0);
            func_0005E7B0(models_f20[0]->target, pose_9a8, 0, pose_e7c, 0);
            func_0005EAF0(models_f20[0]->target, (Motion_0005F060 *)pose_9a8, 0.0f, (Motion_0005F060 *)pose_9a8, 0.0f,
                          func_000A0150(0xef, 0), time_a24);
            func_0005EC20(models_f20[0]->target, pose_e7c, 0, pose_e7c, 0, (Motion_0005F060 *)pose_9a8, 0.0f,
                          weight_a20);
        }
        if (index_a38 > 0) {
            switch (motion_e6c) {
            case 0xb9:
            case 0xba:
            case 0xc4:
            case 0xc5:
            case 0xc6:
                break;
            default: {
                Face_0009E910 *face = &faces_50[index_a38];
                if (face->first != 1) {
                    first = face->first;
                }
                if (face->second != 5) {
                    second = face->second;
                }
                if (face->third != 9) {
                    third = face->third;
                }
                flags |= face->flags;
                if (!func_000A0240(index_a38)) {
                    func_0005E030(func_000A0150(index_a38, 0), &time_a3c, 0.5f, 0);
                } else if (func_0005E030(func_000A0150(index_a38, 0), &time_a3c, 0.5f, 1)) {
                    index_a38 = 0x10f;
                    time_a3c = 0.0f;
                }
                func_0005EAF0(models_f20[0]->target, (Motion_0005F060 *)pose_e7c, 0.0f, (Motion_0005F060 *)pose_e7c, 0.0f,
                              func_000A0150(index_a38, 0), time_a3c);
                break;
            }
            }
        }
        if (first != 1) {
            value_f8c = first;
        }
        if (second != 5) {
            value_f90 = second;
        }
        if (third != 9) {
            value_f94 = third;
        }
        flags_e54 |= flags;
    }
    angle_cc8 = func_0004A820(angle_cc8, angle_cbc,
                              (func_0004A7F0(angle_cc8, angle_cbc) < 0 ? -func_0004A7F0(angle_cc8, angle_cbc)
                                                                       : func_0004A7F0(angle_cc8, angle_cbc)) / 5);
    angle_ccc = func_0004A820(angle_ccc, angle_cc0, 0x71c);
    angle_cd0 = func_0004A820(angle_cd0, angle_cc4,
                              (func_0004A7F0(angle_cd0, angle_cc4) < 0 ? -func_0004A7F0(angle_cd0, angle_cc4)
                                                                       : func_0004A7F0(angle_cd0, angle_cc4)) / 5);
    if (flags_e54 & 3) {
        int sound = sound_b5a;
        if (handle_c7c < 0) {
            handle_c7c = func_000A2150(sound);
            sound_c78 = sound;
        } else if (sound_c78 != sound) {
            func_001186D0(handle_c7c);
            handle_c7c = func_000A2150(sound);
            sound_c78 = sound;
        } else if (func_00118710(handle_c7c)) {
            func_00118BD0(handle_c7c, &position_ca4);
        } else {
            handle_c7c = func_000A2150(sound_c78);
        }
    } else if (handle_c7c >= 0) {
        func_001186D0(handle_c7c);
        handle_c7c = -1;
    }
    func_000A1CA0();
    if ((flags_e54 & 0x80) && count_f98 < table_c90->limit_20) {
        if (handle_c84 < 0) {
            handle_c84 = func_000A1C50();
        } else if (func_00118710(handle_c84)) {
            func_00118BD0(handle_c84, &position_ca4);
        } else {
            handle_c84 = func_000A1C50();
        }
    } else if (handle_c84 >= 0) {
        func_001186D0(handle_c84);
        handle_c84 = -1;
    }
    if (flags_e54 & 0x100) {
        float mark = (table_c90->value_08) * 30.0f;
        if (previous < mark && time_e80 >= mark) {
            func_000A1FE0();
        }
    }
    if (value_118 && value_9d8) {
        value_118 = 0;
    }
    func_001BAA00();
    func_001BAAA0(&position_ca4.x);
    func_001BB2E0(angle_cc8);
    func_001BB380(angle_cd0);
    func_001BB330(angle_ccc + 0x8000);
    models_f20[0]->func_00047970((void *)pose_e7c, 0);
    func_001BAA50();
    for (unsigned int i = 0; i < 0x15; i++) {
        func_001BAA00();
        models_f20[0]->func_000480C0(bones_4c[i].index);
        func_001BAB20(&points_ce0[i], &bones_4c[i].position);
        if (i == 0xb) {
            Vector3 up;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            func_001BAC00(&points_ce0[21], &up);
        }
        func_001BAA50();
    }
    float target = 0.0f;
    float fall = 1.0f;
    float rise = 1.0f;
    func_0014C4C0(&delta_de8, &position_ca4, &previous_cb0);
    length_df4 = func_0014C6B0(&delta_de8);
    if (length_df4 > 0.0f) {
        func_0014C410(&delta_de8, &delta_de8);
    } else {
        delta_de8.x = 0.0f;
        delta_de8.y = 0.0f;
        delta_de8.z = 0.0f;
    }
    switch (func_000A0120(motion_e6c)->mode_24) {
    case 0:
        target = 0.0f;
        fall = data_00251F5C.func_000694A0(0x28);
        break;
    case 1:
        if (speed_cd4 < table_c90->value_a8) {
            target = 0.0f;
        } else {
            target = (data_00251F5C.func_000694A0(0x2a) * length_df4) * length_df4;
        }
        fall = data_00251F5C.func_000694A0(0x2c);
        rise = data_00251F5C.func_000694A0(0x2b);
        break;
    case 2:
        if (speed_cd4 < table_c90->value_a8) {
            target = 0.0f;
        } else {
            target = data_00251F5C.func_000694A0(0x2e) * length_df4 * length_df4;
        }
        fall = data_00251F5C.func_000694A0(0x30);
        rise = data_00251F5C.func_000694A0(0x2f);
        break;
    case 3:
        target = data_00251F5C.func_000694A0(0x32) * length_df4 * length_df4;
        fall = data_00251F5C.func_000694A0(0x34);
        rise = data_00251F5C.func_000694A0(0x33);
        break;
    case 4:
        target = data_00251F5C.func_000694A0(0x36) * length_df4 * length_df4;
        fall = data_00251F5C.func_000694A0(0x38);
        rise = data_00251F5C.func_000694A0(0x37);
        break;
    }
    if (value_df8 > target) {
        value_df8 -= fall;
        if (value_df8 < target) {
            value_df8 = target;
        }
    }
    if (value_df8 < target) {
        value_df8 += rise;
        if (value_df8 > target) {
            value_df8 = target;
        }
    }
    func_001BA9C0();
    for (unsigned int group = 0; group < 10; group++) {
        if (effects_f5c[group] && groups_54[group].enabled) {
            for (int item = 0; item < 8; item++) {
                if (groups_54[group].items[item].active) {
                    models_f20[model_f88]->func_000480C0(groups_54[group].items[item].bone);
                    Record_00015D10 record;
                    func_001BAB20(&record.position, &groups_54[group].items[item].position);
                    record.size = groups_54[group].items[item].size;
                    effects_f5c[group]->func_00015D10(&record);
                }
            }
            models_f20[model_f88]->func_000480C0(groups_54[group].bone);
            effects_f5c[group]->func_00015520();
        }
    }
    func_001BAA50();
    value_e18 = 1.75f;
    value_e1c = 1.75f;
    value_e10 = 0.0f;
    value_e14 = 0.0f;
    if (value_103c) {
        Entry_0003E720 *entry = data_002314B0.func_0003E720(key_1040);
        if (entry) {
            value_e10 = 1.0f - entry->value_c8 / entry->value_cc;
            value_e18 = (entry->flags_a4 & 7) * 0.25f;
        }
    }
    key_a40 = data_0020C6C0.func_0006AAA0(&position_ca4, key_a40);
    height_f84 = data_0020C6C0.func_0006AC40(&position_ca4, key_a40);
}
