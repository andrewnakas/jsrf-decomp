/* sym: ?func_00011C90@Object_00062390@@UAEXXZ = 0x00062F50 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
    virtual ~Node();
    virtual void func_00011C90();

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

// The object at id 0xe8 (+0x44 is the argument of check 0xe).
struct Object_00062F50 {
    char unknown_00[0x44];
    int unknown_44;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

int func_000256C0(unsigned int index, int argument);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void operator delete(void *pointer);

struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00251F28;

// The kinds of effect (0x28 bytes each): flag 4 makes an effect go once it has spawned all its particles and none is
// left.
struct Record_001FA200 {
    int unknown_00;
    unsigned char flags;
    char unknown_05[0x23];
};

extern Record_001FA200 data_001FA200[];

// The animation the particles show (+0x2 is its frame count).
struct Animation_00062F50 {
    short unknown_0;
    short frames;
};

// Brings an angle of 360 degrees or more back into [0, 360) by whole turns.
inline float wrapAngle(const float &a)
{
    return a - (float)(int)(a * (1.0f / 360.0f)) * 360.0f;
}

// One of the effect's particles.
struct Particle_00062F50 {
    Vector3 pos;
    Vector3 dir;
    float speed;
    float spin;
    Vector3 vel;
    int life;
    int age;
    float size;
    float rot[3];
    float unknown_44[3];
    float rotVel[3];
    float rotAcc[3];
    char unknown_68[8];
    int trailCount;
    float trailScale;
    Vector3 *ring;
    unsigned short ringHead;
    unsigned short ringCount;
    char unknown_80[4];
    float frame;
};

// A bound of the effect: the axis it lies on and where.
struct Key_00060300 {
    int axis;
    float value;
};

// The class whose table is at 0x1CB040.
struct Object_00062390 : Node {
    char unknown_044[8];
    int alive;
    int delay;
    int frames;
    char unknown_058[0x2c];
    float *values_84;
    char unknown_088[0x8c];
    int bounceX;
    int bounceY;
    int bounceZ;
    char unknown_120[4];
    int unknown_124;
    int boundCount;
    Key_00060300 bounds[6];
    int state;
    char unknown_160[4];
    int unknown_164;
    char unknown_168[0x114];
    float offsets[3];
    char unknown_288[0xc];
    Vector3 drift_294;
    char unknown_2a0[0x18];
    float value_2b8;
    char unknown_2bc[0xd0];
    int rate;
    char unknown_390[0x1c];
    float gravity;
    float bounceBase;
    char unknown_3b4[0x14];
    int count;
    int collide;
    char unknown_3d0[0x10];
    int mode_3e0;
    float friction;
    char unknown_3e8[0x14];
    float rate_3fc[4];
    char unknown_40c[0x30];
    float rate_43c[3];
    float bounceSpread;
    char unknown_44c[8];
    float value_454;
    char unknown_458[0x320];
    int relative;
    int wrap;
    char unknown_780[0x58];
    int unknown_7d8;
    Animation_00062F50 *animation_7dc;
    char unknown_7e0[0xcec];
    int limit;
    int spawned;
    Particle_00062F50 **particles;
    Vector3 *prevPos;
    float *prevSize;
    float value_14e0[4];
    float rate_14f0[4];
    float emitAngles[3];
    float rate_150c[3];
    int unknown_1518;
    char unknown_151c[4];
    int unknown_1520;
    int kind;
    char unknown_1528[0x24];
    int unknown_154c;
    Animation_00062F50 *animation;

    int func_00060300(int axis, float minVal, float maxVal, float *outVal, float padMin, float padMax);
    void func_00060E80();
    void func_000612D0();
    float func_000619D0(int index, int axis);
    int func_00062520();
    virtual void func_00011C90();
};

// Scans bounds[0..count-1] for an entry on `axis` whose value falls in [minVal - padMin, maxVal - padMax] (returns -1)
// or [maxVal + padMax, minVal + padMin] (returns 1), offsetting by offsets[axis] when relative == 1; returns 0 if none.
int Object_00062390::func_00060300(int axis, float minVal, float maxVal, float *outVal, float padMin, float padMax)
{
    if (relative == 1) {
        minVal += offsets[axis];
        maxVal += offsets[axis];
        for (int i = 0; i < boundCount; i++) {
            if (axis == bounds[i].axis) {
                *outVal = bounds[i].value;
                if (minVal - padMin <= *outVal && maxVal - padMax >= *outVal) {
                    *outVal -= offsets[axis];
                    return -1;
                }
                if (maxVal + padMax <= *outVal && minVal + padMin >= *outVal) {
                    *outVal -= offsets[axis];
                    return 1;
                }
            }
        }
    } else {
        for (int i = 0; i < boundCount; i++) {
            if (axis == bounds[i].axis) {
                *outVal = bounds[i].value;
                if (minVal - padMin <= *outVal && maxVal - padMax >= *outVal) {
                    return -1;
                }
                if (maxVal + padMax <= *outVal && minVal + padMin >= *outVal) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// The effect's frame: while the effect checks (0xe) pass, it waits out +0x50, runs func_000612D0 in state 0, and
// otherwise turns its emitter angles, then moves each particle (animation frame, spin, velocity, gravity, trail ring,
// size, drift), bounces it off the bounds of the axes set at +0x114..+0x11c (func_00060300) and frees it when it has
// lived its life; it then spawns at the rate at +0x38c per second (func_00062520) and, like func_000612D0, takes
// itself out once everything is spent.
void Object_00062390::func_00011C90()
{
    Object_00062F50 *object = (Object_00062F50 *)data_0022FCE0->func_000128C0(0xe8);
    if (!func_000256C0(0xe, object->unknown_44) || !func_000256C0(0xe, 6)) {
        return;
    }
    if (unknown_164 == 0) {
        unknown_164 = 1;
    }
    unknown_154c = unknown_7d8;
    animation = animation_7dc;
    if (state == -1) {
        return;
    }
    if (delay > 0) {
        delay--;
        return;
    }
    if (state == 0) {
        func_000612D0();
        return;
    }
    if (!unknown_1518) {
        return;
    }
    if (unknown_124) {
        func_00060E80();
    }
    int k;
    k = 0;
    do {
        emitAngles[k] = emitAngles[k] + rate_150c[k];
        rate_150c[k] += rate_43c[k];
        k++;
    } while (k < 3);
    k = 0;
    do {
        value_14e0[k] = rate_14f0[k] + value_14e0[k];
        rate_14f0[k] += rate_3fc[k];
        k++;
    } while (k < 4);
    Vector3 n;
    float fall = gravity * (1.0f / 60.0f);
    for (int i = 0; i < count; i++) {
        Particle_00062F50 *p = particles[i];
        if (!p) {
            continue;
        }
        if (animation) {
            p->frame += 0.5f;
            if (wrap) {
                if (p->frame >= (float)animation->frames) {
                    p->frame = 0.0f;
                }
            } else {
                float last = (float)animation->frames - 1.0f;
                if (p->frame >= last) {
                    p->frame = last;
                }
            }
        }
        k = 0;
        do {
            float *rot = &p->rot[k];
            *rot += p->rotVel[k];
            if (*rot >= 360.0f) {
                *rot = wrapAngle(*rot);
            }
            p->rotVel[k] += p->rotAcc[k];
            k++;
        } while (k < 3);
        if (p->vel.x != 0.0f || p->vel.y != 0.0f || p->vel.z != 0.0f) {
            n = p->vel;
            func_0014C410(&n, &n);
            p->vel.x += n.x * p->spin;
            p->vel.y += n.y * p->spin;
            p->vel.z += n.z * p->spin;
            if (n.x * p->vel.x < 0.0f || n.y * p->vel.y < 0.0f || n.z * p->vel.z < 0.0f) {
                p->vel.x = p->vel.y = p->vel.z = p->spin = 0.0f;
            }
        }
        p->vel.y -= fall;
        prevPos[i] = p->pos;
        prevSize[i] = p->size;
        if (p->trailCount > 0) {
            p->ring[p->ringHead] = p->pos;
            p->ringCount++;
            if (p->ringCount > p->trailCount) {
                p->ringCount = (unsigned short)p->trailCount;
            }
            p->ringHead++;
            if (p->ringHead >= p->trailCount) {
                p->ringHead = 0;
            }
        }
        float size;
        if (!mode_3e0) {
            size = value_2b8 * 0.5f;
        } else {
            size = func_000619D0(i, 0) * 0.5f;
        }
        size *= value_454;
        p->size = size;
        p->pos.y += values_84[i] * drift_294.y + p->vel.y;
        p->pos.x = p->pos.x + (values_84[i] * drift_294.x + p->vel.x);
        p->pos.z = p->pos.z + (values_84[i] * drift_294.z + p->vel.z);
        if (collide) {
            float pad = size + 0.001f;
            float hitY;
            float hitX;
            float hitZ;
            if (bounceY) {
                int side = func_00060300(1, p->pos.y, prevPos[i].y, &hitY, size, prevSize[i]);
                float gap = prevPos[i].y - prevSize[i] - hitY;
                if (friction != 1.0f && gap < 0.01f && gap > -0.01f) {
                    Vector3 &vel = p->vel;
                    const float &keep = friction;
                    vel.x = keep * vel.x;
                    vel.z = keep * vel.z;
                }
                if (side == -1) {
                    p->vel.y = -((data_00251F28.func_00066950() * bounceSpread + bounceBase - bounceSpread * 0.5f) *
                                 p->vel.y);
                    if (p->vel.y < 1.0f && p->vel.y > -1.0f) {
                        p->vel.y = 0.0f;
                    }
                    p->pos.y = hitY + pad;
                } else if (side == 1) {
                    p->vel.y = -((data_00251F28.func_00066950() * bounceSpread + bounceBase - bounceSpread * 0.5f) *
                                 p->vel.y);
                    if (p->vel.y < 1.0f && p->vel.y > -1.0f) {
                        p->vel.y = 0.0f;
                    }
                    p->pos.y = hitY - pad;
                }
            }
            if (bounceX) {
                int side = func_00060300(0, p->pos.x, prevPos[i].x, &hitX, size, prevSize[i]);
                if (side == -1) {
                    p->vel.x *= -1.0f;
                    p->pos.x = hitX + pad;
                } else if (side == 1) {
                    p->vel.x *= -1.0f;
                    p->pos.x = hitX - pad;
                }
            }
            if (bounceZ) {
                int side = func_00060300(2, p->pos.z, prevPos[i].z, &hitZ, size, prevSize[i]);
                if (side == -1) {
                    p->vel.z *= -1.0f;
                    p->pos.z = hitZ + pad;
                } else if (side == 1) {
                    p->vel.z *= -1.0f;
                    p->pos.z = hitZ - pad;
                }
            }
        }
        p->age++;
        if (p->life >= 0 && p->age >= p->life) {
            if (p->ring) {
                operator delete(p->ring);
            }
            operator delete(p);
            particles[i] = 0;
            alive--;
            if ((data_001FA200[kind].flags & 4) && alive <= 0 && limit >= 0 && spawned >= limit) {
                func_00011BE0(this);
                func_00011C20(child);
                return;
            }
        }
    }
    int perSecond = rate;
    if (perSecond > 0 && !unknown_1520 && (limit < 0 || spawned < limit)) {
        float perFrame = (float)perSecond * (1.0f / 60.0f);
        if (perFrame >= 1.0f) {
            for (int n = (int)perFrame; n > 0; n--) {
                func_00062520();
            }
        } else if (spawned % (60 / perSecond) == 0) {
            func_00062520();
        }
    }
    if ((data_001FA200[kind].flags & 4) && alive <= 0 && limit >= 0 && spawned >= limit) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    if (limit < 0) {
        spawned++;
    } else if (spawned < limit) {
        spawned++;
    }
    frames++;
    state = 0;
}
