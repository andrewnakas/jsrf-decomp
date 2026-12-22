struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment_0006F8C0 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
};

float __fastcall func_0014B860(Vector3 *closest, const Vector3 *point, const Segment_0006F8C0 *segment);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C640(int angle);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014CB60(const Vector3 *a, const Vector3 *b);

struct Entry_0006DB80 {
    Vector3 position;
    int kind;
    int key;
    int active;
    int ownerId;
    int priority;
    int group;
    int lockIds[4];
    unsigned int lockCount;
    int targetIds[4];
    unsigned int targetCount;
    char unknown_4c[8];
    Entry_0006DB80 *next;
};

struct Sensor_0006DBE0 {
    Vector3 position;
    Vector3 forward;
    Vector3 rayOrigin;
    Vector3 rayDir;
    int fov;
    float minDist;
    float maxDist[3];
    float maxHeightUp;
    float maxHeightDown;
    int locked;
    int id;
    int ownerId;
    int targetKey;
    unsigned int kindMask;
    int groupMode;
    int groupId;
    Sensor_0006DBE0 *next;
};

struct Object_0006DB80 {
    int unknown_000;
    Entry_0006DB80 *buckets[0x100];
    char unknown_404[0x400];
    Entry_0006DB80 *entries;
    void *unknown_808;
    Sensor_0006DBE0 *sensors;

    void func_0006DBE0();
};

extern __declspec(align(16)) unsigned char data_00231D40[];
// Evaluates every registered sensor (+0x80c) against all active target entries (+0x804), filtering by owner, kind
// mask, group mode, distance/height/FOV cone, and picking the closest entry to the sensor's ray (preferring the
// current target by 10 units) and recording the sensor id in the chosen entry's lock or target list.
void Object_0006DB80::func_0006DBE0()
{
    Segment_0006F8C0 ray;
    // FAKEMATCH: an unused pointer to the aligned scratch block other functions of the game work in. A mention of a global
    // aligned to 8 or more makes the compiler keep ebp free for a frame. Retail shows that here: it never uses ebp, spills
    // `this` to [esp+0x18] at 0x6DBEF and reloads it at 0x6DBFC and 0x6DE59; without the line `this` stays in ebp.
    unsigned char *scratch = data_00231D40;
    for (Sensor_0006DBE0 *sensor = sensors; sensor; sensor = sensor->next) {
        float bestProjDist = 1000.0f;
        float bestLineDist = 1000.0f;
        float cosHalfAngle = func_0014C640(sensor->fov >> 1);
        ray.start.x = sensor->rayOrigin.x;
        ray.start.y = sensor->rayOrigin.y;
        ray.start.z = sensor->rayOrigin.z;
        ray.unknown_0c = 0.0f;
        ray.direction.x = sensor->rayDir.x;
        ray.direction.y = sensor->rayDir.y;
        ray.direction.z = sensor->rayDir.z;
        ray.unknown_1c = 0.0f;
        int bestKey = -1;

        for (Entry_0006DB80 *entry = entries; entry; entry = entry->next) {
            if (!entry->active) {
                continue;
            }
            if (sensor->ownerId == entry->ownerId) {
                continue;
            }
            if (!(sensor->kindMask & (1 << entry->kind))) {
                continue;
            }
            if (entry->group != -1 &&
                !(sensor->groupMode == 0 && sensor->groupId != entry->group) &&
                !(sensor->groupMode == 1 && sensor->groupId == entry->group)) {
                continue;
            }
            if (entry->priority) {
                bestKey = entry->key;
            }
            float dist = func_0014CB60(&entry->position, &sensor->position);
            if (dist >= sensor->minDist && dist <= sensor->maxDist[entry->kind]) {
                float dy = entry->position.y - sensor->position.y;
                if (dy > -sensor->maxHeightDown && dy < sensor->maxHeightUp) {
                    Vector3 diff;
                    func_0014C4C0(&diff, &entry->position, &sensor->position);
                    diff.y = 0.0f;
                    func_0014C410(&diff, &diff);
                    if (func_0014C800(&diff, &sensor->forward) >= cosHalfAngle) {
                        if (sensor->locked) {
                            if (sensor->targetKey == entry->key) {
                                bestKey = entry->key;
                                if (entry->lockCount < 4) {
                                    entry->lockIds[entry->lockCount] = sensor->id;
                                    entry->lockCount++;
                                }
                            }
                        } else {
                            Vector3 closest;
                            float lineDist = func_0014B860(&closest, &entry->position, &ray);
                            if (entry->key == sensor->targetKey) {
                                lineDist -= 10.0f;
                                if (lineDist < 0.0f) {
                                    lineDist = 0.0f;
                                }
                            }
                            float projDist = func_0014C530(&sensor->position, &closest);
                            if (lineDist < bestLineDist) {
                                if (func_0014C7F0(lineDist - bestLineDist) < 1.0f) {
                                    if (projDist < bestProjDist) {
                                        bestKey = entry->key;
                                        bestLineDist = lineDist;
                                        bestProjDist = projDist;
                                    }
                                } else {
                                    bestKey = entry->key;
                                    bestLineDist = lineDist;
                                    bestProjDist = projDist;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bestKey != -1 && !sensor->locked) {
            Entry_0006DB80 *entry;
            int index = bestKey & 0xff;
            for (entry = buckets[index]; entry; entry = entry->next) {
                if (entry->key == bestKey) {
                    break;
                }
            }
            if (entry && entry->targetCount < 4) {
                entry->targetIds[entry->targetCount] = sensor->id;
                entry->targetCount++;
            }
        }
        sensor->targetKey = bestKey;
    }
}
