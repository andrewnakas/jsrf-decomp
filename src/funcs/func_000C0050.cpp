struct Vector3 {
    float x;
    float y;
    float z;
};

float __fastcall func_0014C580(const Vector3 *a, const Vector3 *b);

// A way out of a box: the box it leads to and the point to pass (0x10 bytes).
struct Door_000C02D0 {
    int box;
    Vector3 point;
};

// A box of the table at data_00257CE0 (0x2c bytes): its centre at 0x18, its ways out (count at 0x24, the ways at
// 0x28).
struct Box_000CBE60 {
    char unknown_00[0x18];
    Vector3 center;
    unsigned int doorCount;
    Door_000C02D0 *doors;
};

struct Boxes_000CBE60 {
    int count;
    Box_000CBE60 *boxes;
};

// What the search knows of a box: the box it was reached from (-1 not yet, -2 the start) and the distance
// travelled to reach it.
struct Visit_000C02D0 {
    int from;
    float cost;
};

// The table of boxes at data_00257CE0, with its breadth-first search: two queues of boxes (ended by -1), the
// visits, the queue being read, the one being filled and the box searched for.
struct Object_000BFF60 {
    Boxes_000CBE60 *data;
    int *queues[2];
    Visit_000C02D0 *visits;
    int current;
    int following;
    int goal;

    int func_000C0050();
};

// The search: each pass takes the boxes of the current queue and puts the boxes they lead to, when reached for
// the first time or more cheaply than before, into the following queue. Once the goal is reached, the boxes
// costing more than it are dropped (the queue is filtered back into the current one); otherwise the queues swap.
// 1 when the following queue starts with the goal, 0 when it is empty.
int Object_000BFF60::func_000C0050()
{
    for (;;) {
        unsigned int count = 0;
        float best = -1.0f;
        for (int i = 0; queues[current][i] >= 0;) {
            int box = queues[current][i];
            if (box != goal) {
                Box_000CBE60 *from = &data->boxes[box];
                for (unsigned int j = 0; j < from->doorCount; j++) {
                    Visit_000C02D0 *visit = &visits[queues[current][i]];
                    float cost = visit->cost;
                    int next = from->doors[j].box;
                    if (next != visit->from) {
                        float total = func_0014C580(&from->center, &data->boxes[next].center) + cost;
                        if (next == goal) {
                            Visit_000C02D0 *reached = &visits[goal];
                            if (reached->from == -1) {
                                reached->from = queues[current][i];
                                visits[goal].cost = total;
                                best = total;
                                queues[following][count] = goal;
                                count++;
                            } else if (total < reached->cost) {
                                reached->from = queues[current][i];
                                visits[goal].cost = total;
                                best = total;
                            }
                        } else if (visits[next].from == -1 || total < visits[next].cost) {
                            visits[next].from = queues[current][i];
                            visits[next].cost = total;
                            queues[following][count] = next;
                            count++;
                        }
                    }
                }
            } else {
                queues[following][count] = goal;
                best = visits[goal].cost;
                count++;
            }
            i++;
            if (count >= 62) {
                break;
            }
        }
        queues[following][count] = -1;
        if (best >= 0.0f) {
            int kept = 0;
            for (int i = 0; queues[following][i] >= 0; i++) {
                int box = queues[following][i];
                if (box == goal) {
                    queues[current][kept] = box;
                    kept++;
                } else if (visits[box].cost < best) {
                    queues[current][kept] = box;
                    kept++;
                }
            }
            queues[current][kept] = -1;
        } else {
            int swap = following;
            current = swap;
            following = 1 - swap;
        }
        int first = queues[following][0];
        if (first == goal) {
            return 1;
        }
        if (first < 0) {
            return 0;
        }
    }
}
