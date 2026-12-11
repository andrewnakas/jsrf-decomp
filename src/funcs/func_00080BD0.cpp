/* sym: ?func_00011C90_1@Object_000A1C50@@UAEXXZ = 0x00080BD0 */
/* sym: ??0Object_0006CEE0@@QAE@PAUNode@@HIHHHH@Z = 0x0006D9A0 */
/* const: 0x20000 */
// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

void func_00106BD0(unsigned int id, unsigned int flags, int value);
void func_00106C10(unsigned int id, unsigned int index, int value, int on);
void func_00107200(unsigned int id, int mode);
int func_00107230(unsigned int id);
int func_001186D0(int handle);
int func_00118710(int handle);
int func_00118BD0(int handle, Vector3 *position);
void func_00077F70(int which, int on);
void func_00086E30(Vector3 *position, Vector3 *direction, int target, int kind);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C640(int angle);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

// The scene node base class (0x44 bytes).
struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

    Node *func_00011BD0();
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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

// The class whose table is at 0x1C4418: two words at +0x44.
struct Object_000121E0 : Node {
    int unknown_44[2];
};

// The node made at 0x6D9A0 (0x188 bytes).
struct Object_0006CEE0 : Node {
    Object_0006CEE0(Node *owner, int id, unsigned int flags, int kind, int first, int second, int third);

    char unknown_044[0x144];
};

// The game object at data_0022FCE0: settings and objects by id.
struct Game {
    void func_000127C0(int index, int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// What func_00011BD0 returns for the player (its parent node): flags at +0x8c4.
struct Parent_00080BD0 {
    char unknown_000[0x8c4];
    unsigned int flags_8c4;
};

// The object func_000128C0 hands back for the player's index at +0xc98: its id for the func_00106xxx calls.
struct Partner_00080BD0 {
    char unknown_000[0x23c];
    unsigned int id_23c;
};

// A course entry (0x170 bytes) with its matrix at +0x8.
struct Course_00080BD0 {
    char unknown_000[8];
    float matrix[16];
    char unknown_048[0x128];
};

// The level object 9 points at (+0x1040): its course table at +0xa4.
struct Level_00080BD0 {
    char unknown_00[0xa4];
    Course_00080BD0 *courses;
};

// Object 9: the level (+0x1040) and the ids of the courses' nodes (+0x1044).
struct Stage_00080BD0 {
    char unknown_0000[0x1040];
    Level_00080BD0 *level;
    int *ids;
};

// An entry of the list at data_0020C750: its course (+0x17c) and kind (+0x184).
struct Entry_0006C610 {
    char unknown_000[0x17c];
    int course;
    char unknown_180[4];
    int kind;
};

// The list at data_0020C750.
struct Object_000149B0 {
    Entry_0006C610 *func_0006C610(int key);
};

// An entry of the table at data_002314B0: a value at +0xbc.
struct Entry_0003E720 {
    char unknown_00[0xbc];
    int value_bc;
};

// The table at data_002314B0.
struct Object_0003E750 {
    Entry_0003E720 *func_0003E720(int key);
};

// A course node.
struct Object_0006CE00 {
    void func_0006CC20(Vector3 *target, int on);
};

// An object switched on or off by func_00014840.
struct Object_00014280 {
    void func_00014840(int enabled);
};

// The object at data_001EB938.
struct Object_00014A80 {
    void func_00014CE0(int id, int index, void *position, Vector3 *up, void *target, int kind);
    void func_00014E20(int value);
};

// A model the points at +0xff8 are placed with.
struct Object_00047470 {
    void func_000480C0(unsigned int index);
};

extern Object_000149B0 data_0020C750;
extern Object_0003E750 data_002314B0;
extern Object_00014A80 data_001EB938;
extern unsigned int data_0020D918[];

// The player's settings block (+0x2a0): a time at +0x4.
struct Settings_00080BD0 {
    int unknown_00;
    int time_04;
};

// The table at +0xc90: an id at +0x28.
struct Table_00080BD0 {
    char unknown_00[0x28];
    int id_28;
};

// Eight words copied with a marker.
struct Block_00080BD0 {
    int values[8];
};

// The markers at +0x394 and +0x3c4: set flag (+0xc), index (+0x10), point (+0x14) and more.
struct Marker_00080BD0 {
    char unknown_00[0xc];
    int active;
    int index;
    Vector3 point;
    Block_00080BD0 block;
    int value_40;
};

// The segment at +0x101c: a set flag (+0x30), a direction (+0x34) and a value at +0x44.
struct Segment_00080BD0 {
    char unknown_00[0x30];
    int active;
    Vector3 direction;
    char unknown_40[4];
    int value_44;
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 : Object_000121E0 {
    virtual void func_00011C90_1();

    char unknown_04c[0xf0];
    Vector3 points_13c[5];
    char unknown_178[0x128];
    Settings_00080BD0 *settings_2a0;
    char unknown_2a4[0x1c];
    int key_2c0;
    int unknown_2c4;
    char unknown_2c8[0x14];
    int unknown_2dc;
    int key_2e0;
    int unknown_2e4;
    char unknown_2e8[0x10];
    int key_2f8;
    char unknown_2fc[4];
    int unknown_300;
    char unknown_304[4];
    int unknown_308;
    char unknown_30c[0x88];
    Marker_00080BD0 *marker_394;
    int unknown_398;
    char unknown_39c[0x10];
    int unknown_3ac;
    int unknown_3b0;
    unsigned int count_3b4;
    Vector3 direction_3b8;
    Marker_00080BD0 *marker_3c4;
    char unknown_3c8[0x5c];
    int unknown_424;
    int id_428;
    int unknown_42c;
    int id_430;
    int id_434;
    char unknown_438[0x20];
    int unknown_458;
    char unknown_45c[0x1c];
    int time_478;
    char unknown_47c[0x5b0];
    int unknown_a2c;
    char unknown_a30[8];
    int value_a38;
    int value_a3c;
    char unknown_a40[4];
    unsigned int color_a44;
    char unknown_a48[0x4c];
    int value_a94;
    char unknown_a98[0x16c];
    int unknown_c04;
    int value_c08;
    int value_c0c;
    int unknown_c10;
    int value_c14;
    int value_c18;
    int value_c1c;
    int value_c20;
    int unknown_c24;
    Vector3 direction_c28;
    int unknown_c34;
    int value_c38;
    unsigned int timer_c3c;
    float value_c40;
    char unknown_c44[4];
    int count_c48;
    char unknown_c4c[0x40];
    int sound_c8c;
    Table_00080BD0 *table_c90;
    int count_c94;
    int index_c98;
    int unknown_c9c;
    char unknown_ca0[4];
    Vector3 position_ca4;
    Vector3 previous_cb0;
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0xa8];
    Vector3 point_d70;
    char unknown_d7c[0xa4];
    int value_e20;
    int value_e24;
    char unknown_e28[0x28];
    unsigned int state_e50;
    unsigned int flags_e54;
    char unknown_e58[8];
    unsigned int timer_e60;
    char unknown_e64[8];
    int value_e6c;
    char unknown_e70[4];
    int unknown_e74;
    char unknown_e78[0x50];
    int unknown_ec8;
    int value_ecc;
    Vector3 point_ed0;
    Block_00080BD0 block_edc;
    int value_efc;
    char unknown_f00[4];
    int unknown_f04;
    char unknown_f08[0x18];
    Object_00047470 *models_f20[26];
    int model_f88;
    char unknown_f8c[0x28];
    int state_fb4;
    char unknown_fb8[0x1c];
    int unknown_fd4;
    char unknown_fd8[0x14];
    int unknown_fec[3];
    Vector3 points_ff8[3];
    Segment_00080BD0 *segment_101c;
    char unknown_1020[0x34];
    unsigned int timer_1054;
    int count_1058;
    char unknown_105c[0xc];
    int unknown_1068;
    int unknown_106c;
    char unknown_1070[0x14];
    float distance_1084;
    int unknown_1088;
    int unknown_108c;
    int unknown_1090;
    int unknown_1094;
    int unknown_1098;
    int unknown_109c;
    char unknown_10a0[0x90];
    int unknown_1130;
    char unknown_1134[0x10];
    int unknown_1144;
    char unknown_1148[0x20];
    int index_1168;
    int unknown_116c;
    int value_1170;
    int value_1174;

    int func_0007F500()
    {
        if (state_e50 >= 0x14 && state_e50 <= 0x1a) {
            return 0;
        }
        return 1;
    }
    unsigned int func_0007F880()
    {
        Parent_00080BD0 *parent = (Parent_00080BD0 *)func_00011BD0();
        if (value_1170 <= 0 && value_1174 <= 0) {
            return parent->flags_8c4;
        }
        return 0;
    }
    unsigned int func_0007FCC0()
    {
        unsigned int count = 0;
        if (unknown_fec[0]) {
            count = 1;
        }
        if (unknown_fec[1]) {
            count++;
        }
        if (unknown_fec[2]) {
            count++;
        }
        return count;
    }
    void func_0008B200();
    void func_0009CFF0();
    void func_0009E910();
    void func_00092FF0(int id, int first, int second, int third);
    void func_000A2040();
    int func_000A21E0();
};

// The player's second-phase handlers, by state (+0xe50).
extern void (Object_000A1C50::*data_0020D8A8[])();

// Slot 2, the player's second per-frame update: clears +0x1144 and +0x1130, runs the state's handler from
// 0x20D8A8, func_0008B200, func_0009E910 and func_0009CFF0; keeps the handle at +0xc8c following the player's
// position while +0xe54 has 0x1800 (stops it otherwise); toggles the partner's flags 0x2000, 0x1000 and 0x20000 and
// its marker (func_00106C10) as +0x2e4/+0x300, +0x2c4, the facing count at +0x3b4 and the marker at +0x394 change;
// places the three points at +0xff8 with the current model; copies the marker at +0x3c4; creates or follows the
// course node 0x1dde; counts the timers and flags at +0xe20..+0x1174 and +0xc04..+0xc3c (finishing the pending
// action at +0xc10); pulses the colour at +0xa44, fades +0xc40 between 0.25 and 1, switches the objects at
// +0x428/+0x430/+0x434 and counts +0xc94.
void Object_000A1C50::func_00011C90_1()
{
    unknown_1144 = 0;
    unknown_1130 = 0;
    void (Object_000A1C50::*handler)() = data_0020D8A8[state_e50];
    if (handler) {
        (this->*handler)();
    }
    func_0008B200();
    func_0009E910();
    func_0009CFF0();
    if (flags_e54 & 0x1800) {
        if (sound_c8c < 0) {
            sound_c8c = func_000A21E0();
        } else if (func_00118710(sound_c8c)) {
            func_00118BD0(sound_c8c, &position_ca4);
        } else {
            sound_c8c = func_000A21E0();
        }
    } else if (sound_c8c >= 0) {
        func_001186D0(sound_c8c);
        sound_c8c = -1;
    }
    if (unknown_2e4) {
        if (func_0007F500()) {
            if (!unknown_300) {
                unknown_2e4 = 0;
                Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
                if (partner) {
                    func_00106BD0(partner->id_23c, 0x2000, 0);
                }
            }
        } else {
            unknown_2e4 = 0;
            Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
            if (partner) {
                func_00106BD0(partner->id_23c, 0x2000, 0);
            }
        }
    } else if (func_0007F500() && unknown_300) {
        unknown_2e4 = 1;
        Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
        if (partner) {
            func_00106BD0(partner->id_23c, 0x2000, 1);
        }
    }
    unsigned int i;
    for (i = 0; i < 3; i++) {
        if (unknown_fec[i]) {
            Vector3 origin = {0.0f, 0.0f, 0.0f};
            func_001BA9C0();
            models_f20[model_f88]->func_000480C0(data_0020D918[i]);
            func_001BAB20(&points_ff8[i], &origin);
            func_001BAA50();
        }
    }
    if (marker_394->active) {
        if (!unknown_398) {
            unknown_398 = 1;
            Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
            if (partner) {
                func_00106C10(partner->id_23c, marker_394->index, (int)&marker_394->point, 1);
            }
        }
    } else if (unknown_398) {
        unknown_398 = 0;
        Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
        if (partner) {
            func_00106C10(partner->id_23c, 0, 0, 0);
        }
    }
    Segment_00080BD0 *segment = segment_101c;
    if (segment->active) {
        if (!unknown_3ac) {
            unknown_3ac = 1;
        }
        direction_3b8 = segment->direction;
        func_0014C410(&direction_3b8, &direction_3b8);
    }
    if (unknown_3ac) {
        Vector3 up = {0.0f, 0.0f, 1.0f};
        Vector3 facing;
        func_001BAA00();
        func_001BB2E0(angle_cbc);
        func_001BB380(angle_cc4);
        func_001BB330(angle_cc0 + 0x8000);
        func_001BAC00(&facing, &up);
        func_001BAA50();
        if (func_0014C800(&facing, &direction_3b8) < -0.707f) {
            count_3b4++;
        } else {
            count_3b4 = 0;
        }
    } else {
        count_3b4 = 0;
    }
    Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
    if (count_3b4 > 120) {
        if (!unknown_3b0) {
            unknown_3b0 = 1;
            if (partner) {
                func_00106BD0(partner->id_23c, 0x20000, 1);
            }
        }
    } else if (unknown_3b0) {
        unknown_3b0 = 0;
        if (partner) {
            func_00106BD0(partner->id_23c, 0x20000, 0);
        }
    }
    if (!unknown_f04) {
        Marker_00080BD0 *marker = marker_3c4;
        if (marker->active && func_0007F500()) {
            if (!unknown_ec8) {
                value_ecc = marker->index;
                point_ed0 = marker->point;
                block_edc = marker->block;
                value_efc = marker->value_40;
                unknown_ec8 = 1;
            }
        } else if (unknown_ec8) {
            unknown_ec8 = 0;
        }
    }
    if (unknown_2c4 && !unknown_c9c) {
        if (!unknown_458) {
            unknown_458 = 1;
            func_00077F70(1, 1);
            Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
            if (partner) {
                func_00106BD0(partner->id_23c, 0x1000, 1);
            }
            Entry_0003E720 *entry = data_002314B0.func_0003E720(key_2c0);
            if (entry) {
                data_0022FCE0->func_000127C0(0x198, entry->value_bc);
            }
        }
    } else if (unknown_458) {
        unknown_458 = 0;
        func_00077F70(1, 0);
        Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
        if (partner) {
            func_00106BD0(partner->id_23c, 0x1000, 0);
        }
        data_0022FCE0->func_000127C0(0x198, -1);
    }
    if (unknown_2dc) {
        if (key_2e0 != key_2f8) {
            unknown_2dc = 0;
            Node *node = (Node *)data_0022FCE0->func_000128C0(0x1dde);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        if (!data_0022FCE0->func_000128C0(0x1dde)) {
            Stage_00080BD0 *stage = (Stage_00080BD0 *)data_0022FCE0->func_000128C0(9);
            if (stage) {
                Entry_0006C610 *entry = data_0020C750.func_0006C610(key_2e0);
                if (entry) {
                    Object_0006CE00 *course = (Object_0006CE00 *)data_0022FCE0->func_000128C0(stage->ids[entry->course]);
                    if (course) {
                        course->func_0006CC20(&position_ca4, 0);
                    }
                }
            }
        }
    } else if (unknown_308) {
        Entry_0006C610 *entry = data_0020C750.func_0006C610(key_2f8);
        if (entry) {
            unknown_2dc = 1;
            key_2e0 = key_2f8;
            Stage_00080BD0 *stage = (Stage_00080BD0 *)data_0022FCE0->func_000128C0(9);
            if (stage) {
                new Object_0006CEE0(this, 0x1dde, 0x10, entry->kind, -1,
                                    (int)&stage->level->courses[entry->course].matrix, 0);
                Object_0006CE00 *course = (Object_0006CE00 *)data_0022FCE0->func_000128C0(stage->ids[entry->course]);
                if (course) {
                    course->func_0006CC20(&position_ca4, 1);
                }
            }
            data_0022FCE0->func_000127C0(0x193, -1);
            data_0022FCE0->func_000127C0(0x194, -1);
            data_0022FCE0->func_000127C0(0x195, -1);
            data_0022FCE0->func_000127C0(0x196, -1);
        }
    }
    if (value_e20 > 0) {
        if (--value_e20 == 0 && func_0007FCC0()) {
            time_478 = settings_2a0->time_04;
        }
    } else if (func_0007FCC0() && time_478 > 0) {
        if (--time_478 == 0) {
            func_00092FF0(table_c90->id_28, 1, 1, 1);
        }
    }
    if (state_fb4 == 10) {
        count_c48++;
        data_001EB938.func_00014E20(segment_101c->value_44);
    } else {
        count_c48 = 0;
    }
    if (timer_1054 > 0) {
        if (--timer_1054 == 0) {
            count_1058++;
        }
    }
    if (timer_e60 > 0) {
        unknown_1068 = 1;
    }
    if (timer_e60 == 0 && unknown_1068) {
        unknown_106c = 1;
    }
    if (timer_e60 == 0 && unknown_1088) {
        unknown_108c = 1;
    }
    if (unknown_fd4) {
        distance_1084 += func_0014C530(&position_ca4, &previous_cb0);
    }
    if (unknown_1098 && !unknown_1144) {
        unknown_109c = 1;
    }
    if (unknown_e74) {
        unknown_1090 = 1;
    }
    if (unknown_1090 && !unknown_e74) {
        unknown_1094 = 1;
    }
    if (value_a94 > 0) {
        value_a94--;
    }
    if (value_1170 > 0) {
        value_1170--;
    }
    if (value_1174 > 0) {
        value_1174--;
    }
    if (unknown_c04) {
        Partner_00080BD0 *partner = (Partner_00080BD0 *)data_0022FCE0->func_000128C0(index_c98);
        if (partner) {
            if (func_0007F880() & 0x20000) {
                func_00107200(partner->id_23c, 1);
                unknown_c04 = 0;
            }
            if (func_00107230(partner->id_23c) || !unknown_c04) {
                unknown_c04 = 0;
            }
        }
    }
    if (value_c08 > 0) {
        if (--value_c08 <= 0) {
            index_1168 = 0;
            unknown_116c = 0;
        }
    }
    if (value_c0c > 0) {
        value_c0c--;
    }
    if (unknown_c10) {
        if (timer_c3c > 0) {
            timer_c3c--;
        }
        if (unknown_c34) {
            if (timer_c3c == 0 || value_e6c != value_c38) {
                unknown_c10 = 0;
                if (!unknown_c24) {
                    func_00086E30(&point_d70, &direction_c28, value_c1c, value_c14);
                } else {
                    data_001EB938.func_00014CE0(unknown_c9c, value_c20, &point_d70, &direction_c28, points_13c,
                                                value_c18);
                }
                func_000A2040();
            }
        } else if (!unknown_a2c || timer_c3c == 0) {
            unknown_c10 = 0;
            if (!unknown_c24) {
                func_00086E30(&point_d70, &direction_c28, value_c1c, value_c14);
            } else {
                data_001EB938.func_00014CE0(unknown_c9c, value_c20, &point_d70, &direction_c28, points_13c,
                                            value_c18);
            }
            func_000A2040();
        }
    }
    if (state_fb4 == 10) {
        if (!value_a38) {
            value_a38 = 0x10f;
            value_a3c = 0;
        }
    } else if (value_a38 > 0) {
        value_a38 = 0;
    }
    if (value_e24 > 0) {
        int level = (int)(func_0014C640(((value_e24 % 30) << 16) / 30) * 127.0f + 128.0f);
        color_a44 = ((level | 0xffffff00) << 8) | level;
        value_e24--;
    } else {
        color_a44 = 0xffffffff;
    }
    if (unknown_116c) {
        value_c40 -= 1.0f / 30.0f;
        if (value_c40 < 0.25f) {
            value_c40 = 0.25f;
        }
    } else {
        value_c40 += 1.0f / 30.0f;
        if (value_c40 > 1.0f) {
            value_c40 = 1.0f;
        }
    }
    if (state_fb4 == 10) {
        if (!unknown_424) {
            unknown_424 = 1;
            Object_00014280 *object = (Object_00014280 *)data_0022FCE0->func_000128C0(id_428);
            if (object) {
                object->func_00014840(1);
            }
        }
    } else if (unknown_424) {
        unknown_424 = 0;
        Object_00014280 *object = (Object_00014280 *)data_0022FCE0->func_000128C0(id_428);
        if (object) {
            object->func_00014840(0);
        }
    }
    if (flags_e54 & 0x2000) {
        if (!unknown_42c) {
            Object_00014280 *object = (Object_00014280 *)data_0022FCE0->func_000128C0(id_430);
            if (object) {
                object->func_00014840(1);
            }
            object = (Object_00014280 *)data_0022FCE0->func_000128C0(id_434);
            if (object) {
                object->func_00014840(1);
            }
            unknown_42c = 1;
        }
    } else if (unknown_42c) {
        Object_00014280 *object = (Object_00014280 *)data_0022FCE0->func_000128C0(id_430);
        if (object) {
            object->func_00014840(0);
        }
        object = (Object_00014280 *)data_0022FCE0->func_000128C0(id_434);
        if (object) {
            object->func_00014840(0);
        }
        unknown_42c = 0;
    }
    count_c94++;
}
