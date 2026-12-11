/* fuzzy: 97.7 */
/* sym: ??0Object_00080070@@QAE@PAUNode@@HIHPBH@Z = 0x00080020 */
// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Node;

// The class whose table is at 0x1CD048 (0x54 bytes): a countdown that writes its pair of values into the entry
// registered under its key.
struct Object_00080070 {
    Object_00080070(Node *owner, int id, unsigned int flags, int key, const int *value);

    char unknown_00[0x54];
};

struct Cell_000A6DC0;

int func_0004A6F0(Vector3 *point, Cell_000A6DC0 *cell);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void func_00106BD0(unsigned int id, unsigned int flags, int value);
void func_00106D90(unsigned int id, int kind);
void func_001070A0(unsigned int id, int value, int first, int which);
void func_00107130(unsigned int id);

struct Entry_00015090;

struct Object_00015130 {
    void func_00015010(Entry_00015090 *entry, const Vector3 *position, int first, int second);
};

extern Object_00015130 data_001EB994;

// One cell of a region (0xb8 bytes).
struct Cell_00089C50 {
    char unknown_00[0x94];
    int data_94;
    char unknown_98[8];
    Vector3 point;
    char unknown_ac[0xc];
};

struct Region_00089C50;

// A region entry of data_002314B0 (func_0003E720): its cells, the 3-bit team (+0xa4) and colour (+0xb4) of each.
struct Entry_0003E720 {
    char unknown_00[0x94];
    Cell_00089C50 *cells;
    unsigned int count;
    int key;
    char unknown_a0[0x4];
    unsigned int teams;
    char unknown_a8[0xc];
    unsigned int colours;
    char unknown_b8[0x4];
    unsigned int unknown_bc;
    unsigned int unknown_c0;
    int single;
    float progress;
    float limit;
    int unknown_d0;
    Vector3 point_d4;
    unsigned int colour_e0;
    char unknown_e4[0x8];
    unsigned int team_ec;
    unsigned int colour_f0;
    int unknown_f4;
};

struct Object_0003E750 {
    Entry_0003E720 *func_0003E720(int key);
};

extern Object_0003E750 data_002314B0;

struct Object_000607B0 {
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

// The object func_000128C0 gives for the player's +0xc98.
struct Target_0008D280 {
    char unknown_000[0x23c];
    unsigned int id;
};

struct Table_0008D280 {
    char unknown_00[0x10];
    float delay;
};

struct Object_0007F570 {
    int func_0007F570();
};

struct Object_0007FC90 {
    int func_0007FC90(int value);
};

struct Object_0008A1A0 {
    void func_0008A1A0(void *data);
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 {
    char unknown_0000[0x2c0];
    int key_2c0;
    char unknown_02c4[0x18];
    int unknown_2dc;
    char unknown_02e0[0x24];
    int unknown_304;
    char unknown_0308[0x118];
    Entry_00015090 *mark_420;
    char unknown_0424[0x14];
    int unknown_438;
    unsigned int timer_43c;
    Vector3 point_440;
    unsigned int timer_44c;
    int key_450;
    int unknown_454;
    char unknown_0458[0x4];
    int unknown_45c;
    int value_460;
    int unknown_464;
    int key_468;
    char unknown_046c[0x598];
    int unknown_a04;
    int unknown_a08;
    char unknown_0a0c[0x48];
    int unknown_a54;
    int unknown_a58;
    int unknown_a5c;
    char unknown_0a60[0x230];
    Table_0008D280 *table_c90;
    char unknown_0c94[0x4];
    int target_c98;
    unsigned int team_c9c;
    unsigned int colour_ca0;
    Vector3 position_ca4;
    char unknown_0cb0[0x188];
    int unknown_e38;
    int unknown_e3c;
    Vector3 point_e40;
    char unknown_0e4c[0x174];
    int unknown_fc0;
    char unknown_0fc4[0x5c];
    int unknown_1020;
    Vector3 point_1024;
    int unknown_1030;
    float progress_1034;
    float limit_1038;

    void func_0008D280();
    int func_0007F880();
    void func_0007FC60(int amount);
    unsigned int func_0007FCC0();
    int func_00089C50(Region_00089C50 *region);
    int func_00089EB0(const Vector3 *point);
    void func_0009BCF0();
    void func_000A1E90();
    void func_000A1F30();
    void func_000A1FC0();
    void func_000A2310();
    void func_000A24B0();
};

// The player's graffiti-region update (called by 0x99CA0 and 0xA2590). Counts down +0x44c; while the spray input
// (func_0007F880 bit 4, +0xa54, +0xa58) is held, func_0007FC90(1) every +0xc90->+0x10 * 60 frames sets +0x438. In the
// region of data_002314B0 under +0x2c0 (func_0003E720, func_00089C50): a single-cell region fills or drains its
// progress (+0xc8 by 1/3 or 1 a frame) and recolours cell 0; otherwise the nearest cell not yet in the player's team
// (+0xc9c) takes the team and colour (+0xca0) in its 3-bit fields at +0xa4 / +0xb4, with an Object_00080070 timer,
// mark object 0xe8 and the sounds of the target object +0xc98 (func_001070A0, func_00106BD0, func_00106D90). Then
// +0x43c re-arms the spray every 0xb4 frames while held.
// Not matching: retail tests func_0007F570's result with `test eax, eax` where ours uses `cmp eax, ebx` (ebx is 0),
// and loads +0xc9c after the shift in the first cell loop (ours before it, in other registers).
void Object_000A1C50::func_0008D280()
{
    int pressed = 0;
    int held = 0;
    int sprayed = 0;
    int inside = 0;
    if (timer_44c > 0) {
        timer_44c--;
    }
    if (!unknown_304 && !unknown_2dc) {
        if ((func_0007F880() & 4) || unknown_a54 || unknown_a58) {
            held = 1;
            if (!timer_44c) {
                if (((Object_0007FC90 *)this)->func_0007FC90(1)) {
                    unknown_438 = 1;
                    pressed = 1;
                } else {
                    unknown_438 = 0;
                }
                timer_44c = (int)(table_c90->delay * 60.0f);
            }
        } else {
            unknown_438 = 0;
            key_468 = -1;
        }
    } else {
        key_468 = -1;
    }

    Entry_0003E720 *entry = data_002314B0.func_0003E720(key_2c0);
    int scripted = ((Object_0007F570 *)this)->func_0007F570();
    if (entry) {
        if (scripted && unknown_a5c) {
            unknown_a5c = 0;
        }
        int cell = func_00089C50((Region_00089C50 *)entry);
        if (cell >= 0) {
            inside = 1;
            Target_0008D280 *target = (Target_0008D280 *)data_0022FCE0->func_000128C0(target_c98);
            if (!unknown_454) {
                if (target) {
                    func_00106BD0(target->id, 0x1000000, 1);
                }
                unknown_454 = 1;
            }
            if (entry->single) {
                if (!unknown_1020) {
                    unknown_1020 = 1;
                }
                point_1024 = entry->point_d4;
            } else if (unknown_1020) {
                unknown_1020 = 0;
            }
            if (!entry->single) {
                float nearest = 1000.0f;
                int best = -1;
                for (unsigned int i = 0; i < entry->count; i++) {
                    if (((entry->teams >> (i * 3)) & 7) != team_c9c &&
                        func_0004A6F0(&position_ca4, (Cell_000A6DC0 *)&entry->cells[i])) {
                        float distance;
                        if (key_450 != entry->key) {
                            distance = func_0014C530(&entry->cells[i].point, &position_ca4);
                        } else {
                            distance = func_0014C530(&entry->cells[i].point, &point_440);
                        }
                        if (distance < nearest) {
                            nearest = distance;
                            best = i;
                        }
                    }
                }
                int value = entry->key | best;
                if (unknown_45c) {
                    if (value != value_460) {
                        if (target) {
                            func_001070A0(target->id, value_460, 0, 3);
                        }
                        if (best != -1) {
                            value_460 = value;
                            if (target) {
                                func_001070A0(target->id, value, (int)&entry->cells[best].data_94, 0);
                            }
                        } else {
                            unknown_45c = 0;
                        }
                    }
                } else if (best != -1) {
                    value_460 = value;
                    if (target) {
                        func_001070A0(target->id, value, (int)&entry->cells[best].data_94, 0);
                    }
                    unknown_45c = 1;
                }
                if (best != -1 && key_468 != entry->key) {
                    key_468 = -1;
                }
            } else if (unknown_45c) {
                unknown_45c = 0;
                if (target) {
                    func_001070A0(target->id, value_460, 0, 3);
                }
            }
            unknown_fc0 = entry->unknown_c0;
            point_1024 = entry->point_d4;
            unknown_1030 = entry->unknown_d0;
            progress_1034 = entry->progress;
            limit_1038 = entry->limit;
        } else {
            Target_0008D280 *target = (Target_0008D280 *)data_0022FCE0->func_000128C0(target_c98);
            if (unknown_454) {
                if (target) {
                    func_00106BD0(target->id, 0x1000000, 0);
                }
                unknown_454 = 0;
            }
            if (unknown_1020) {
                unknown_1020 = 0;
            }
            if (unknown_45c) {
                unknown_45c = 0;
                if (target) {
                    func_001070A0(target->id, value_460, 0, 3);
                }
            }
            key_468 = -1;
        }
        if (unknown_438 && !func_0007FCC0()) {
            if (entry->single) {
                if (colour_ca0 != entry->colour_e0) {
                    if (entry->progress > 0.0f) {
                        sprayed = 1;
                        if (pressed) {
                            unknown_e3c = 1;
                            unknown_e38 = 1;
                            unknown_a04 = 0;
                            unknown_a08 = func_00089EB0(&entry->cells->point);
                            func_0007FC60(1);
                            func_000A2310();
                            unknown_464 = 0;
                            ((Object_0008A1A0 *)this)->func_0008A1A0(&entry->cells->data_94);
                            func_000A1E90();
                        }
                        entry->progress -= 1.0f;
                        entry->colours &= ~7;
                        entry->colours |= colour_ca0 & 7;
                        point_e40.x = entry->cells->point.x;
                        point_e40.y = entry->cells->point.y;
                        point_e40.z = entry->cells->point.z;
                        entry->teams &= ~7;
                        entry->teams |= team_c9c & 7;
                        if (entry->progress <= 0.0f) {
                            entry->progress = 0.0f;
                            new Object_00080070((Node *)this, -1, 0, key_2c0, (const int *)&entry->teams);
                            func_000A1FC0();
                            func_000A24B0();
                        }
                    }
                } else if (entry->progress < entry->limit && entry->progress > 0.0f) {
                    sprayed = 1;
                    if (pressed) {
                        unknown_e3c = 1;
                        unknown_e38 = 1;
                        unknown_a04 = 0;
                        unknown_a08 = func_00089EB0(&entry->cells->point);
                        func_0007FC60(1);
                        func_000A2310();
                        unknown_464 = 0;
                        ((Object_0008A1A0 *)this)->func_0008A1A0(&entry->cells->data_94);
                    }
                    point_e40.x = entry->cells->point.x;
                    point_e40.y = entry->cells->point.y;
                    point_e40.z = entry->cells->point.z;
                    entry->progress += 0.33333334f;
                    if (entry->progress >= entry->limit) {
                        entry->progress = entry->limit;
                        entry->colours = -1;
                        entry->teams = -1;
                    }
                }
            } else if (pressed) {
                float nearest = 1000.0f;
                int best = -1;
                for (unsigned int i = 0; i < entry->count; i++) {
                    if (((entry->teams >> (i * 3)) & 7) != team_c9c &&
                        func_0004A6F0(&position_ca4, (Cell_000A6DC0 *)&entry->cells[i])) {
                        float distance;
                        if (key_450 != entry->key) {
                            distance = func_0014C530(&entry->cells[i].point, &position_ca4);
                        } else {
                            distance = func_0014C530(&entry->cells[i].point, &point_440);
                        }
                        if (distance < nearest) {
                            nearest = distance;
                            best = i;
                        }
                    }
                }
                if (best != -1) {
                    if (entry->teams == -1) {
                        key_468 = entry->key;
                    }
                    int shift = best * 3;
                    sprayed = 1;
                    entry->teams &= ~(7 << shift);
                    entry->teams |= (team_c9c & 7) << shift;
                    entry->colours &= ~(7 << shift);
                    entry->colours |= (colour_ca0 & 7) << shift;
                    new Object_00080070((Node *)this, -1, 0, key_2c0, (const int *)&entry->teams);
                    int *data = &entry->cells[best].data_94;
                    Object_000607B0 *marks = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                    if (marks) {
                        marks->func_000651E0(0xc, data, 0);
                    }
                    if (key_450 != entry->key) {
                        point_440.x = entry->cells[best].point.x;
                        point_440.y = entry->cells[best].point.y;
                        point_440.z = entry->cells[best].point.z;
                    }
                    point_e40.x = entry->cells[best].point.x;
                    point_e40.y = entry->cells[best].point.y;
                    point_e40.z = entry->cells[best].point.z;
                    func_0007FC60(1);
                    func_000A2310();
                    unknown_e3c = 1;
                    unknown_e38 = 1;
                    unknown_a04 = 0;
                    unknown_a08 = func_00089EB0(&entry->cells[best].point);
                    func_000A2310();
                    unknown_464 = entry->unknown_f4;
                    if (((Object_0007F570 *)this)->func_0007F570()) {
                        timer_44c = 0;
                    }
                    unsigned int i;
                    for (i = 0; i < entry->count; i++) {
                        if (((entry->colours >> (i * 3)) & 7) != colour_ca0) {
                            break;
                        }
                    }
                    if (i >= entry->count) {
                        entry->team_ec = team_c9c;
                        entry->colour_f0 = colour_ca0;
                    }
                    Target_0008D280 *target = (Target_0008D280 *)data_0022FCE0->func_000128C0(target_c98);
                    if (target && unknown_45c) {
                        unknown_45c = 0;
                        func_001070A0(target->id, value_460, 0, 3);
                    }
                    for (i = 0; i < entry->count; i++) {
                        if (((entry->teams >> (i * 3)) & 7) == 7) {
                            break;
                        }
                    }
                    if (i < entry->count) {
                        func_000A1E90();
                    } else {
                        if (target) {
                            if (entry->unknown_bc >= 3) {
                                func_00106D90(target->id, 0);
                            }
                            data_001EB994.func_00015010(mark_420, &position_ca4, 4, 0);
                        }
                        if (key_468 == entry->key && entry->unknown_c0 >= 2) {
                            func_000A1F30();
                            if (entry->unknown_c0 == 4) {
                                func_0009BCF0();
                            }
                        } else {
                            func_000A1E90();
                        }
                        func_000A24B0();
                    }
                }
            }
        }
    } else {
        if (scripted && !unknown_a5c) {
            unknown_a5c = 1;
        }
        Target_0008D280 *target = (Target_0008D280 *)data_0022FCE0->func_000128C0(target_c98);
        if (unknown_454) {
            if (target) {
                func_00106BD0(target->id, 0x1000000, 0);
            }
            unknown_454 = 0;
        }
        if (unknown_1020) {
            unknown_1020 = 0;
        }
        if (unknown_45c) {
            unknown_45c = 0;
            if (target) {
                func_001070A0(target->id, value_460, 0, 3);
            }
        }
        key_468 = -1;
    }
    if (inside) {
        if (sprayed) {
            key_450 = key_2c0;
        }
    } else {
        key_450 = -1;
    }

    if (held) {
        if (sprayed) {
            timer_43c = 0xb4;
        }
        if (timer_43c > 0) {
            timer_43c--;
        }
        if (!timer_43c) {
            if (((Object_0007FC90 *)this)->func_0007FC90(1)) {
                func_0007FC60(1);
                func_000A2310();
                unknown_e3c = 0;
                unknown_a04 = 0;
                unknown_464 = 0;
                timer_43c = 0xb4;
                unknown_e38 = 1;
                unknown_a08 = 0xf0;
            } else {
                Target_0008D280 *target = (Target_0008D280 *)data_0022FCE0->func_000128C0(target_c98);
                if (target) {
                    func_00107130(target->id);
                }
                timer_43c = 0xb4;
            }
        }
    } else if (!timer_44c) {
        timer_43c = 0;
    }
}
