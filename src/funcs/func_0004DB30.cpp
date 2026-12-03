// Mission file fixup: every offset stored in the loaded file (relative to its start) is turned into a pointer by
// adding the file's address. Zero offsets mean "none" and are left (or set) zero.

struct Part_0004DB30 {
    unsigned int unknown_00;
    unsigned int unknown_04;
    unsigned int unknown_08;
    unsigned int unknown_0c;
    unsigned int unknown_10;
    unsigned int unknown_14;
    unsigned int unknown_18;
    unsigned int unknown_1c;
};

struct Model_0004DB30 {
    char unknown_00[0x9c];
    unsigned int unknown_9c;
    char unknown_a0[0xc];
    unsigned int unknown_ac;
    unsigned int unknown_b0;
    unsigned int unknown_b4;
};

struct Item_0004DB30 {
    int kind;
    unsigned int unknown_04;
    unsigned int model;
};

struct Pair_0004DB30 {
    unsigned int data;
    unsigned int count;
};

struct Shape_0004DB30 {
    int kind;
    unsigned int unknown_04;
    unsigned int unknown_08;
    unsigned int count;
    unsigned int data;
};

struct Point_0004DB30 {
    char unknown_00[0x14];
    unsigned int unknown_14;
};

struct Edge_0004DB30 {
    char unknown_00[0x1c];
    unsigned int unknown_1c;
};

struct Node_0004DB30 {
    char unknown_00[0x28];
    unsigned int unknown_28;
};

struct Path_0004DB30 {
    unsigned int count;
    unsigned int nodes;
    unsigned int unknown_08;
};

struct Mark_0004DB30 {
    unsigned char kind;
    char unknown_01[3];
    unsigned int data;
    char unknown_08[0xc];
};

struct Spot_0004DB30 {
    char unknown_000[0x168];
    unsigned int unknown_168;
    unsigned int unknown_16c;
};

struct Pin_0004DB30 {
    char unknown_00[0x10];
    unsigned int unknown_10;
    unsigned int unknown_14;
    unsigned int unknown_18;
    unsigned int unknown_1c;
};

struct Face_0004DB30 {
    char unknown_00[0xb4];
    unsigned int unknown_b4;
    unsigned int unknown_b8;
    unsigned int unknown_bc;
    unsigned int unknown_c0;
    char unknown_c4[0xc];
};

struct Mesh_0004DB30 {
    char unknown_00[0x10];
    unsigned int faces;
    unsigned int faceCount;
    unsigned int unknown_18;
    unsigned int unknown_1c;
};

struct Body_0004DB30 {
    unsigned int unknown_00;
    unsigned int meshes;
    unsigned int meshCount;
};

struct Link_0004DB30 {
    int kind;
    unsigned int data;
};

struct Group_0004DB30 {
    unsigned int links;
    unsigned int linkCount;
    unsigned int pairs;
    unsigned int pairCount;
};

struct Light_0004DB30 {
    char unknown_00[0x2c];
    unsigned int unknown_2c;
    unsigned int unknown_30;
    char unknown_34[4];
};

struct Slot_0004DB30 {
    unsigned int unknown_00;
    unsigned int unknown_04;
    char unknown_08[0x28];
};

struct Event_0004DB30 {
    unsigned int unknown_00;
    unsigned int unknown_04;
    unsigned int unknown_08;
    unsigned int unknown_0c;
    int kind;
    unsigned int unknown_14;
    unsigned int unknown_18;
    unsigned int unknown_1c;
    unsigned int unknown_20;
    unsigned int unknown_24;
    unsigned int unknown_28;
    unsigned int unknown_2c;
    char unknown_30[0x24];
};

struct Trigger_0004DB30 {
    int kind;
    unsigned int unknown_04;
    unsigned int unknown_08;
    unsigned int unknown_0c;
    unsigned int unknown_10;
    unsigned int unknown_14;
    unsigned int unknown_18;
    unsigned int unknown_1c;
    char unknown_20[0x24];
};

struct Mission_0004DB30 {
    char unknown_000[0x34];
    unsigned int parts;
    unsigned int partCount;
    unsigned int unknown_03c;
    unsigned int unknown_040;
    unsigned int itemGroups;
    unsigned int itemGroupCount;
    unsigned int shapes;
    unsigned int shapeCount;
    unsigned int paths;
    unsigned int pathCount;
    unsigned int list_05c;
    unsigned int count_060;
    unsigned int unknown_064;
    unsigned int unknown_068;
    unsigned int unknown_06c;
    unsigned int unknown_070;
    unsigned int unknown_074;
    unsigned int unknown_078;
    unsigned int list_07c;
    unsigned int count_080;
    unsigned int list_084;
    unsigned int count_088;
    unsigned int list_08c;
    unsigned int count_090;
    unsigned int list_094;
    unsigned int count_098;
    unsigned int markGroups;
    unsigned int markGroupCount;
    unsigned int spots;
    unsigned int spotCount;
    unsigned int unknown_0ac;
    unsigned int unknown_0b0;
    unsigned int pinGroups;
    unsigned int pinGroupCount;
    unsigned int unknown_0bc;
    unsigned int unknown_0c0;
    unsigned int unknown_0c4;
    unsigned int unknown_0c8;
    unsigned int list_0cc;
    unsigned int count_0d0;
    unsigned int unknown_0d4;
    unsigned int unknown_0d8;
    unsigned int groups;
    unsigned int groupCount;
    unsigned int lights;
    unsigned int lightCount;
    unsigned int unknown_0ec;
    unsigned int unknown_0f0;
    unsigned int slots;
    unsigned int slotCount;
    unsigned int unknown_0fc;
    unsigned int unknown_100;
    unsigned int list_104;
    unsigned int count_108;
    unsigned int unknown_10c;
    unsigned int unknown_110;
    unsigned int unknown_114;
    unsigned int unknown_118;
    unsigned int list_11c;
    unsigned int count_120;
    char unknown_124[0x50];
    unsigned int events_174;
    unsigned int count_178;
    unsigned int events_17c;
    unsigned int count_180;
    unsigned int events_184;
    unsigned int count_188;
    unsigned int events_18c;
    unsigned int count_190;
    unsigned int triggers;
    unsigned int triggerCount;
};

void func_0004DB30(void *data)
{
    Mission_0004DB30 *mission = (Mission_0004DB30 *)data;
    unsigned int base = (unsigned int)data;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int m;

    if (mission->parts > 0) {
        mission->parts += base;
        for (i = 0; i < mission->partCount; i++) {
            Part_0004DB30 *part = &((Part_0004DB30 *)mission->parts)[i];
            if (part->unknown_08 > 0)
                part->unknown_08 += base;
            if (part->unknown_10 > 0)
                part->unknown_10 += base;
        }
    }
    if (mission->unknown_03c > 0)
        mission->unknown_03c += base;
    if (mission->itemGroups > 0) {
        mission->itemGroups += base;
        for (i = 0; i < mission->itemGroupCount; i++) {
            Pair_0004DB30 *group = &((Pair_0004DB30 *)mission->itemGroups)[i];
            if (group->data > 0) {
                group->data += base;
                for (j = 0; j < group->count; j++) {
                    Item_0004DB30 *item = &((Item_0004DB30 *)group->data)[j];
                    if (item->model > 0) {
                        item->model += base;
                        if (item->kind == 0) {
                            Model_0004DB30 *model = (Model_0004DB30 *)item->model;
                            if (model->unknown_9c > 0)
                                model->unknown_9c += base;
                            if (model->unknown_ac > 0)
                                model->unknown_ac += base;
                            if (model->unknown_b0 > 0)
                                model->unknown_b0 += base;
                            if (model->unknown_b4 > 0)
                                model->unknown_b4 += base;
                        }
                    }
                }
            }
        }
    }
    if (mission->shapes > 0) {
        mission->shapes += base;
        for (i = 0; i < mission->shapeCount; i++) {
            Shape_0004DB30 *shape = &((Shape_0004DB30 *)mission->shapes)[i];
            if (shape->unknown_08 > 0)
                shape->unknown_08 += base;
            if (shape->data > 0)
                shape->data += base;
            switch (shape->kind) {
            case 10:
                for (j = 0; j < shape->count; j++) {
                    Point_0004DB30 *point = &((Point_0004DB30 *)shape->data)[j];
                    if (point->unknown_14 > 0)
                        point->unknown_14 += base;
                }
                break;
            case 16:
                for (j = 0; j < shape->count; j++) {
                    Edge_0004DB30 *edge = &((Edge_0004DB30 *)shape->data)[j];
                    if (edge->unknown_1c > 0)
                        edge->unknown_1c += base;
                }
                break;
            }
        }
    }
    if (mission->paths > 0) {
        mission->paths += base;
        for (i = 0; i < mission->pathCount; i++) {
            Path_0004DB30 *path = &((Path_0004DB30 *)mission->paths)[i];
            if (path->nodes > 0) {
                Node_0004DB30 *nodes = (Node_0004DB30 *)(path->nodes += base);
                for (j = 0; j < path->count; j++) {
                    if (nodes[j].unknown_28 > 0)
                        nodes[j].unknown_28 += base;
                }
            }
            if (path->unknown_08 > 0)
                path->unknown_08 += base;
        }
    }
    if (mission->list_05c > 0) {
        mission->list_05c += base;
        for (i = 0; i < mission->count_060; i++) {
            Pair_0004DB30 *entry = &((Pair_0004DB30 *)mission->list_05c)[i];
            if (entry->data > 0)
                entry->data += base;
        }
    }
    if (mission->unknown_064 > 0)
        mission->unknown_064 += base;
    if (mission->unknown_06c > 0)
        mission->unknown_06c += base;
    if (mission->unknown_074 > 0)
        mission->unknown_074 += base;
    if (mission->list_07c > 0) {
        mission->list_07c += base;
        for (i = 0; i < mission->count_080; i++) {
            Pair_0004DB30 *entry = &((Pair_0004DB30 *)mission->list_07c)[i];
            if (entry->data > 0)
                entry->data += base;
        }
    }
    if (mission->list_084 > 0) {
        mission->list_084 += base;
        for (i = 0; i < mission->count_088; i++) {
            Pair_0004DB30 *entry = &((Pair_0004DB30 *)mission->list_084)[i];
            if (entry->data > 0)
                entry->data += base;
        }
    }
    if (mission->list_08c > 0) {
        mission->list_08c += base;
        for (i = 0; i < mission->count_090; i++) {
            Pair_0004DB30 *entry = &((Pair_0004DB30 *)mission->list_08c)[i];
            if (entry->data > 0)
                entry->data += base;
        }
    }
    if (mission->list_094 > 0) {
        mission->list_094 += base;
        for (i = 0; i < mission->count_098; i++) {
            Pair_0004DB30 *entry = &((Pair_0004DB30 *)mission->list_094)[i];
            if (entry->data > 0)
                entry->data += base;
        }
    }
    if (mission->markGroups > 0) {
        mission->markGroups += base;
        for (i = 0; i < mission->markGroupCount; i++) {
            Pair_0004DB30 *group = &((Pair_0004DB30 *)mission->markGroups)[i];
            if (group->data > 0) {
                group->data += base;
                for (j = 0; j < group->count; j++) {
                    Mark_0004DB30 *mark = &((Mark_0004DB30 *)group->data)[j];
                    if (mark->data > 0 && mark->kind != 0xff)
                        mark->data += base;
                }
            }
        }
    }
    if (mission->spots > 0) {
        mission->spots += base;
        for (i = 0; i < mission->spotCount; i++) {
            Spot_0004DB30 *spot = &((Spot_0004DB30 *)mission->spots)[i];
            if (spot->unknown_168 > 0)
                spot->unknown_168 += base;
        }
    }
    if (mission->unknown_0ac > 0)
        mission->unknown_0ac += base;
    if (mission->pinGroupCount > 0) {
        mission->pinGroups += base;
        for (i = 0; i < mission->pinGroupCount; i++) {
            Pair_0004DB30 *group = &((Pair_0004DB30 *)mission->pinGroups)[i];
            if (group->count > 0) {
                group->data += base;
                for (j = 0; j < group->count; j++) {
                    Pin_0004DB30 *pin = &((Pin_0004DB30 *)group->data)[j];
                    if (pin->unknown_14 > 0)
                        pin->unknown_10 += base;
                    else
                        pin->unknown_10 = 0;
                    if (pin->unknown_1c > 0)
                        pin->unknown_18 += base;
                    else
                        pin->unknown_18 = 0;
                }
            } else {
                group->data = 0;
            }
        }
    } else {
        mission->pinGroups = 0;
    }
    if (mission->unknown_0bc > 0)
        mission->unknown_0bc += base;
    if (mission->unknown_0c4 > 0)
        mission->unknown_0c4 += base;
    if (mission->list_0cc > 0) {
        mission->list_0cc += base;
        for (i = 0; i < mission->count_0d0; i++) {
            Pair_0004DB30 *entry = &((Pair_0004DB30 *)mission->list_0cc)[i];
            if (entry->data > 0)
                entry->data += base;
        }
    }
    if (mission->unknown_0d4 > 0)
        mission->unknown_0d4 += base;
    if (mission->groupCount > 0) {
        mission->groups += base;
        for (i = 0; i < mission->groupCount; i++) {
            if (((Group_0004DB30 *)mission->groups)[i].linkCount != 0) {
                ((Group_0004DB30 *)mission->groups)[i].links += base;
                for (j = 0; j < ((Group_0004DB30 *)mission->groups)[i].linkCount; j++) {
                    switch (((Link_0004DB30 *)((Group_0004DB30 *)mission->groups)[i].links)[j].kind) {
                    case 0: {
                        ((Link_0004DB30 *)((Group_0004DB30 *)mission->groups)[i].links)[j].data += base;
                        Mesh_0004DB30 *mesh =
                            (Mesh_0004DB30 *)((Link_0004DB30 *)((Group_0004DB30 *)mission->groups)[i].links)[j].data;
                        if (mesh->faceCount > 0) {
                            mesh->faces += base;
                            for (m = 0; m < mesh->faceCount; m++) {
                                Face_0004DB30 *face = &((Face_0004DB30 *)mesh->faces)[m];
                                if (face->unknown_b8 > 0)
                                    face->unknown_b4 += base;
                                else
                                    face->unknown_b4 = 0;
                                if (face->unknown_c0 > 0)
                                    face->unknown_bc += base;
                                else
                                    face->unknown_bc = 0;
                            }
                        } else {
                            mesh->faces = 0;
                        }
                        if (mesh->unknown_1c > 0)
                            mesh->unknown_18 += base;
                        else
                            mesh->unknown_18 = 0;
                        break;
                    }
                    case 1: {
                        ((Link_0004DB30 *)((Group_0004DB30 *)mission->groups)[i].links)[j].data += base;
                        Body_0004DB30 *body =
                            (Body_0004DB30 *)((Link_0004DB30 *)((Group_0004DB30 *)mission->groups)[i].links)[j].data;
                        if (body->meshCount > 0) {
                            body->meshes += base;
                            for (k = 0; k < body->meshCount; k++) {
                                Mesh_0004DB30 *mesh = &((Mesh_0004DB30 *)body->meshes)[k];
                                if (mesh->faceCount > 0) {
                                    mesh->faces += base;
                                    for (m = 0; m < mesh->faceCount; m++) {
                                        Face_0004DB30 *face = &((Face_0004DB30 *)mesh->faces)[m];
                                        if (face->unknown_b8 > 0)
                                            face->unknown_b4 += base;
                                        else
                                            face->unknown_b4 = 0;
                                        if (face->unknown_c0 > 0)
                                            face->unknown_bc += base;
                                        else
                                            face->unknown_bc = 0;
                                    }
                                } else {
                                    mesh->faces = 0;
                                }
                                if (mesh->unknown_1c > 0)
                                    mesh->unknown_18 += base;
                                else
                                    mesh->unknown_18 = 0;
                            }
                        } else {
                            body->meshes = 0;
                        }
                        break;
                    }
                    }
                }
            } else {
                ((Group_0004DB30 *)mission->groups)[i].links = 0;
            }
            if (((Group_0004DB30 *)mission->groups)[i].pairCount > 0) {
                ((Group_0004DB30 *)mission->groups)[i].pairs += base;
                for (j = 0; j < ((Group_0004DB30 *)mission->groups)[i].pairCount; j++)
                    ((Link_0004DB30 *)((Group_0004DB30 *)mission->groups)[i].pairs)[j].data += base;
            } else {
                ((Group_0004DB30 *)mission->groups)[i].pairs = 0;
            }
        }
    } else {
        mission->groups = 0;
    }
    if (mission->lights > 0) {
        mission->lights += base;
        for (i = 0; i < mission->lightCount; i++) {
            ((unsigned int *)mission->lights)[i] += base;
            Light_0004DB30 *light = ((Light_0004DB30 **)mission->lights)[i];
            light->unknown_2c = (unsigned int)&light->unknown_34;
        }
    }
    if (mission->unknown_0ec > 0)
        mission->unknown_0ec += base;
    if (mission->slots > 0) {
        mission->slots += base;
        for (i = 0; i < mission->slotCount; i++)
            ((Slot_0004DB30 *)mission->slots)[i].unknown_04 += base;
    }
    if (mission->unknown_0fc > 0)
        mission->unknown_0fc += base;
    if (mission->list_104 > 0) {
        mission->list_104 += base;
        for (i = 0; i < mission->count_108; i++)
            ((Pair_0004DB30 *)mission->list_104)[i].data += base;
    }
    if (mission->unknown_10c > 0)
        mission->unknown_10c += base;
    if (mission->unknown_114 > 0)
        mission->unknown_114 += base;
    if (mission->count_120 > 0) {
        mission->list_11c += base;
        for (i = 0; i < mission->count_120; i++)
            ((Pair_0004DB30 *)mission->list_11c)[i].data += base;
    }
    if (mission->events_174 > 0) {
        mission->events_174 += base;
        for (i = 0; i < mission->count_178; i++) {
            Event_0004DB30 *event = &((Event_0004DB30 *)mission->events_174)[i];
            if (event->unknown_00 > 0)
                event->unknown_00 += base;
            if (event->unknown_08 > 0)
                event->unknown_08 += base;
            switch (event->kind) {
            case 190:
            case 191:
            case 192:
            case 232:
            case 233:
            case 234:
            case 239:
                if (event->unknown_14 > 0)
                    event->unknown_14 += base;
                if (event->unknown_18 > 0)
                    event->unknown_18 += base;
                if (event->unknown_1c > 0)
                    event->unknown_1c += base;
                if (event->unknown_20 > 0)
                    event->unknown_20 += base;
                if (event->unknown_24 > 0)
                    event->unknown_24 += base;
                if (event->unknown_28 > 0)
                    event->unknown_28 += base;
                if (event->unknown_2c > 0)
                    event->unknown_2c += base;
                break;
            }
        }
    }
    if (mission->events_17c > 0) {
        mission->events_17c += base;
        for (i = 0; i < mission->count_180; i++) {
            Event_0004DB30 *event = &((Event_0004DB30 *)mission->events_17c)[i];
            if (event->unknown_00 > 0)
                event->unknown_00 += base;
            if (event->unknown_08 > 0)
                event->unknown_08 += base;
            switch (event->kind) {
            case 190:
            case 191:
            case 192:
            case 232:
            case 233:
            case 234:
            case 239:
                if (event->unknown_14 > 0)
                    event->unknown_14 += base;
                if (event->unknown_18 > 0)
                    event->unknown_18 += base;
                if (event->unknown_1c > 0)
                    event->unknown_1c += base;
                if (event->unknown_20 > 0)
                    event->unknown_20 += base;
                if (event->unknown_24 > 0)
                    event->unknown_24 += base;
                if (event->unknown_28 > 0)
                    event->unknown_28 += base;
                if (event->unknown_2c > 0)
                    event->unknown_2c += base;
                break;
            }
        }
    }
    if (mission->events_184 > 0) {
        mission->events_184 += base;
        for (i = 0; i < mission->count_188; i++) {
            Event_0004DB30 *event = &((Event_0004DB30 *)mission->events_184)[i];
            if (event->unknown_00 > 0)
                event->unknown_00 += base;
            if (event->unknown_08 > 0)
                event->unknown_08 += base;
            switch (event->kind) {
            case 190:
            case 191:
            case 192:
            case 232:
            case 233:
            case 234:
            case 239:
                if (event->unknown_14 > 0)
                    event->unknown_14 += base;
                if (event->unknown_18 > 0)
                    event->unknown_18 += base;
                if (event->unknown_1c > 0)
                    event->unknown_1c += base;
                if (event->unknown_20 > 0)
                    event->unknown_20 += base;
                if (event->unknown_24 > 0)
                    event->unknown_24 += base;
                if (event->unknown_28 > 0)
                    event->unknown_28 += base;
                if (event->unknown_2c > 0)
                    event->unknown_2c += base;
                break;
            }
        }
    }
    if (mission->events_18c > 0) {
        mission->events_18c += base;
        for (i = 0; i < mission->count_190; i++) {
            Event_0004DB30 *event = &((Event_0004DB30 *)mission->events_18c)[i];
            if (event->unknown_00 > 0)
                event->unknown_00 += base;
            if (event->unknown_08 > 0)
                event->unknown_08 += base;
            switch (event->kind) {
            case 190:
            case 191:
            case 192:
            case 232:
            case 233:
            case 234:
            case 239:
                if (event->unknown_14 > 0)
                    event->unknown_14 += base;
                if (event->unknown_18 > 0)
                    event->unknown_18 += base;
                if (event->unknown_1c > 0)
                    event->unknown_1c += base;
                if (event->unknown_20 > 0)
                    event->unknown_20 += base;
                if (event->unknown_24 > 0)
                    event->unknown_24 += base;
                if (event->unknown_28 > 0)
                    event->unknown_28 += base;
                if (event->unknown_2c > 0)
                    event->unknown_2c += base;
                break;
            }
        }
    }
    if (mission->triggers > 0) {
        mission->triggers += base;
        for (i = 0; i < mission->triggerCount; i++) {
            Trigger_0004DB30 *trigger = &((Trigger_0004DB30 *)mission->triggers)[i];
            switch (trigger->kind) {
            case 190:
            case 191:
            case 192:
            case 232:
            case 233:
            case 234:
            case 239:
                if (trigger->unknown_04 > 0)
                    trigger->unknown_04 += base;
                if (trigger->unknown_08 > 0)
                    trigger->unknown_08 += base;
                if (trigger->unknown_0c > 0)
                    trigger->unknown_0c += base;
                if (trigger->unknown_10 > 0)
                    trigger->unknown_10 += base;
                if (trigger->unknown_14 > 0)
                    trigger->unknown_14 += base;
                if (trigger->unknown_18 > 0)
                    trigger->unknown_18 += base;
                if (trigger->unknown_1c > 0)
                    trigger->unknown_1c += base;
                break;
            }
        }
    }
}
