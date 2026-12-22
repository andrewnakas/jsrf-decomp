struct Vector3 {
    float x, y, z;
};

struct Game {
    void *func_000128C0(int id);
};
extern Game *data_0022FCE0;

struct Table_00065F10;

struct Object_00039A10 {
    int func_00065F10(Table_00065F10 *table, int *indices, unsigned int count);
};
extern Object_00039A10 data_001FB820;

struct Condition_000A6400 {
    int kind;
    int value;
};

inline int shapesClear(Table_00065F10 *table, int *indices, unsigned int count)
{
    if (table) {
        return !data_001FB820.func_00065F10(table, indices, count);
    }
    return 1;
}

struct Cell_000A6DC0;
int func_0004A6F0(Vector3 *point, Cell_000A6DC0 *cell);

struct Cell_000A6DC0 {
    char unknown_00[0x90];
    Vector3 center;
    int kind;
    char unknown_a0[0xc];
    float speed;
    int value_b0;
    int *shapeIndices;
    unsigned int shapeCount;
    char unknown_bc[0x14];
    inline int checkShapes(Table_00065F10 *table) {
        return shapesClear(table, shapeIndices, shapeCount);
    }
    inline int contains(Vector3 *pos) {
        int inside;
        // FAKEMATCH: the one-pass loop emits no code; it only makes the compiler keep `this` in edi and the cell in esi
        // for the whole function, as retail does (0xA71A8 push edi / 0xA71AB mov edi, ecx, cell in esi at 0xA7310).
        // Without it the code is the same with esi and edi swapped.
        for (int pass = 0; pass < 1; pass++) {
            inside = func_0004A6F0(pos, this);
        }
        return inside;
    }
};

struct Section_000A6DC0 {
    Condition_000A6400 condition;
    char unknown_08[8];
    Cell_000A6DC0 *cells;
    unsigned int cell_count;
    int *indices;
    unsigned int index_count;
};

struct Map_000A6DC0 {
    int kind;
    Section_000A6DC0 *sections;
    unsigned int section_count;
};

struct Route_000A71A0 {
    int kind;
    void *data;
};

struct RouteList_000A71A0 {
    Route_000A71A0 *items;
    unsigned int count;
};

struct Target_000A68D0 {
    char unknown_000[0xc94];
    unsigned int flags_c94;
    char unknown_c98[0xc];
    Vector3 position;
    char unknown_cb0[0x1a0];
    int state_e50;
};

struct Pad_000A71A0 {
    short active;
    short stickMag;
    unsigned short buttons;
    short stickAngle;
};

int func_0004A7A0(float x, float z);

struct Object_000A63C0 {
    int func_000A68D0(Section_000A6DC0 *section);
    int func_000A6950(int *indices, unsigned int count);
    int func_000A6B70(Map_000A6DC0 *map);
    int func_000A6F20(Map_000A6DC0 *map);
};

struct Object_000A6980 : Object_000A63C0 {
    char unknown_000[0x70];
    RouteList_000A71A0 *routes;
    Route_000A71A0 *activeRoute;
    Table_00065F10 *table;
    int value_07c;
    int section_index;
    int cell_index;
    int player;
    Vector3 position;
    int bestPath[512];
    unsigned int bestCount;
    char unknown_89c[0x38];
    int ownerId;
    int value_8d8;
    int value_8dc;

    int func_000A6400(Condition_000A6400 *condition);
    void func_000A71A0(Pad_000A71A0 *pad);
};

// Evaluates AI navigation routes (+0x70/+0x74) for the target at ownerId (+0x8d4), validating or selecting an active
// section/map route, computing steering angle, stick magnitude, and action buttons into `pad`, and setting value_8dc.
void Object_000A6980::func_000A71A0(Pad_000A71A0 *pad)
{
    pad->stickAngle = 0;
    pad->stickMag = 0;
    pad->buttons = 0;
    pad->active = 1;

    Target_000A68D0 *target = (Target_000A68D0 *)data_0022FCE0->func_000128C0(ownerId);
    if (!target) {
        return;
    }

    if (activeRoute) {
        switch (activeRoute->kind) {
        case 0:
            if (!func_000A6400((Condition_000A6400 *)activeRoute->data)) {
                activeRoute = 0;
            }
            break;
        case 1:
            if (!func_000A6B70((Map_000A6DC0 *)activeRoute->data)) {
                activeRoute = 0;
            }
            break;
        }
    }

    if (!activeRoute && routes) {
        for (unsigned int i = 0; i < routes->count && !activeRoute; i++) {
            switch (routes->items[i].kind) {
            case 0:
                if (func_000A6400((Condition_000A6400 *)routes->items[i].data)) {
                    Section_000A6DC0 *section = (Section_000A6DC0 *)routes->items[i].data;
                    if (func_000A68D0(section) && func_000A6950(section->indices, section->index_count)) {
                        activeRoute = &routes->items[i];
                    }
                }
                break;
            case 1:
                if (func_000A6F20((Map_000A6DC0 *)routes->items[i].data)) {
                    activeRoute = &routes->items[i];
                }
                break;
            }
        }
    }

    if (activeRoute) {
        switch (activeRoute->kind) {
        case 1: {
            Map_000A6DC0 *map = (Map_000A6DC0 *)activeRoute->data;
            Section_000A6DC0 *section = &map->sections[section_index];
            for (unsigned int i = 0; i < bestCount; i++) {
                Cell_000A6DC0 *cell = &section->cells[bestPath[i]];
                if (cell->contains(&target->position)) {
                    if (cell_index == bestPath[i] && cell->kind == 0) {
                        pad->stickAngle = func_0004A7A0(position.x - target->position.x,
                                                        position.z - target->position.z);
                        pad->stickMag = (short)(cell->speed * 65535.0f);
                        value_8dc = cell->value_b0;
                    } else {
                        switch (cell->kind) {
                        case 0:
                            pad->stickAngle = func_0004A7A0(cell->center.x - target->position.x,
                                                            cell->center.z - target->position.z);
                            pad->stickMag = (short)(cell->speed * 65535.0f);
                            value_8dc = cell->value_b0;
                            break;
                        case 1:
                            pad->stickAngle = func_0004A7A0(cell->center.x - target->position.x,
                                                            cell->center.z - target->position.z);
                            pad->stickMag = (short)(cell->speed * 65535.0f);
                            switch (target->state_e50) {
                            case 1:
                                if (target->flags_c94 & 1) {
                                    pad->buttons |= 1;
                                }
                                break;
                            default:
                                pad->buttons |= 1;
                                break;
                            }
                            value_8dc = cell->value_b0;
                            break;
                        case 2:
                            activeRoute = 0;
                            break;
                        }
                    }
                    break;
                }
            }
            for (unsigned int i = 0; i < section->cell_count; i++) {
                if (func_0004A6F0(&target->position, &section->cells[i])) {
                    Cell_000A6DC0 *cell = &section->cells[i];
                    if (cell->checkShapes(table) && cell->kind == 3) {
                        pad->buttons |= 2;
                        return;
                    }
                }
            }
            break;
        }
        case 0: {
            Section_000A6DC0 *section = (Section_000A6DC0 *)activeRoute->data;
            for (unsigned int i = 0; i < section->cell_count; i++) {
                Cell_000A6DC0 *cell = &section->cells[i];
                if (cell->contains(&target->position)) {
                    switch (cell->kind) {
                    case 0:
                        pad->stickAngle = func_0004A7A0(cell->center.x - target->position.x,
                                                        cell->center.z - target->position.z);
                        pad->stickMag = (short)(cell->speed * 65535.0f);
                        value_8dc = cell->value_b0;
                        goto check_action;
                    case 1:
                        pad->stickAngle = func_0004A7A0(cell->center.x - target->position.x,
                                                        cell->center.z - target->position.z);
                        pad->stickMag = (short)(cell->speed * 65535.0f);
                        switch (target->state_e50) {
                        case 1:
                            if (target->flags_c94 & 1) {
                                pad->buttons |= 1;
                            }
                            break;
                        default:
                            pad->buttons |= 1;
                            break;
                        }
                        value_8dc = cell->value_b0;
                        goto check_action;
                    case 2:
                        activeRoute = 0;
                        return;
                    }
                }
            }
            activeRoute = 0;
            return;
        check_action:
            for (unsigned int i = 0; i < section->cell_count; i++) {
                Cell_000A6DC0 *cell = &section->cells[i];
                if (cell->kind == 3 && cell->contains(&target->position)) {
                    if (shapesClear(table, cell->shapeIndices, cell->shapeCount)) {
                        pad->buttons |= 2;
                        return;
                    }
                }
            }
            break;
        }
        }
    }
}
