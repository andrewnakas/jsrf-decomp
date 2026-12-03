struct Vector3 {
    float x;
    float y;
    float z;
};

struct Face_00015040;

// An object followed through the zones (func_00014F90 appends them): its slot, position, what it does (+0x10) and
// the time step it does it with (+0x14).
struct Entry_00014F90 {
    int value;
    Vector3 position;
    int action;
    float step;
    Entry_00014F90 **link;
    Entry_00014F90 *next;
};

// A step of a zone's sequence: what it waits for, the time and count it takes, the faces the object must stay in
// and the faces that make it fail.
struct Rule_00015130 {
    int kind;
    float time;
    float count;
    char unknown_0c[4];
    Face_00015040 *faces;
    unsigned int faceCount;
    Face_00015040 *exits;
    unsigned int exitCount;
};

struct Sequence_00015130 {
    Rule_00015130 *rules;
};

// How far an object got in a zone's sequence (0x14 bytes).
struct State_00015130 {
    int done;
    int failed;
    int step;
    float count;
    float time;
};

struct Zone_00015130 {
    Sequence_00015130 *sequence;
    State_00015130 *states[0x21];
    Zone_00015130 *next;
};

// The zone tracker (data_001EB994).
struct Object_00015130 {
    char unknown_00[4];
    Zone_00015130 *zones;
    char unknown_08[4];
    Entry_00014F90 *entries;
    Entry_00014F90 **tail;

    int func_00015040(Vector3 *point, Face_00015040 *faces, unsigned int count);
    void func_00015130();
};

// Called by func_000123E0 every frame: steps every object's state in every zone (made on first use). Kinds 0 and 2
// wait while the object does action 1 or 2 for the rule's time, kinds 1 and 3 count frames (1/60 each) of it, kinds 4
// to 8 wait for actions 3 to 7, kind 9 finishes the sequence. Leaving the rule's faces for its exit faces fails it.
void Object_00015130::func_00015130()
{
    for (Entry_00014F90 *entry = entries; entry; entry = entry->next) {
        for (Zone_00015130 *zone = zones; zone; zone = zone->next) {
            if (!zone->states[entry->value]) {
                zone->states[entry->value] = new State_00015130;
                zone->states[entry->value]->done = 0;
                zone->states[entry->value]->failed = 0;
                zone->states[entry->value]->step = 0;
                zone->states[entry->value]->count = 0;
                zone->states[entry->value]->time = 0;
            }
            State_00015130 *state = zone->states[entry->value];
            if (!state || state->failed || state->done)
                continue;
            Rule_00015130 *rule = &zone->sequence->rules[state->step];
            switch (rule->kind) {
            case 0:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 1) {
                        state->time += entry->step;
                        if (state->time >= rule->time) {
                            state->step++;
                            state->time = 0;
                            state->count = 0;
                        }
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 1:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 1) {
                        state->count += 1.0f / 60.0f;
                        if (state->count >= rule->count) {
                            state->step++;
                            state->time = 0;
                            state->count = 0;
                        }
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 2:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 2) {
                        state->time += entry->step;
                        if (state->time >= rule->time) {
                            state->step++;
                            state->time = 0;
                            state->count = 0;
                        }
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 3:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 2) {
                        state->count += 1.0f / 60.0f;
                        if (state->count >= rule->count) {
                            state->step++;
                            state->time = 0;
                            state->count = 0;
                        }
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 4:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 3) {
                        state->step++;
                        state->time = 0;
                        state->count = 0;
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 5:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 4) {
                        state->step++;
                        state->time = 0;
                        state->count = 0;
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 6:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 5) {
                        state->step++;
                        state->time = 0;
                        state->count = 0;
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 7:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 6) {
                        state->step++;
                        state->time = 0;
                        state->count = 0;
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 8:
                if (func_00015040(&entry->position, rule->faces, rule->faceCount)) {
                    if (entry->action == 7) {
                        state->step++;
                        state->time = 0;
                        state->count = 0;
                    }
                } else if (func_00015040(&entry->position, rule->exits, rule->exitCount)) {
                    state->failed = 1;
                    state->step = 0;
                    state->time = 0;
                    state->count = 0;
                }
                break;
            case 9:
                state->done = 1;
                break;
            }
        }
    }
}
