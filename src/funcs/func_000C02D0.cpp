struct Vector3 {
    float x;
    float y;
    float z;
};

struct Door_000C02D0 {
    int box;
    Vector3 point;
};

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

struct Visit_000C02D0 {
    int from;
    float cost;
};

struct Entry_000C5EA0 {
    int key;
    Vector3 *center;
    int unknown_08;
    Entry_000C5EA0 *next;
};

struct Object_000BFF60 {
    Boxes_000CBE60 *data;
    int *queues[2];
    Visit_000C02D0 *visits;
    int current;
    int following;
    int goal;

    int func_000C0050();
    void func_000C02D0(Entry_000C5EA0 *head, int from, int to);
};

// Finds the way from box `from` to box `to` (func_000C0050 does the search over `visits`) and writes it into the ring
// of entries at `head`: each box's centre is replaced by the point of the door that leads to the next box, the last
// box keeps its centre, and an entry with key -1 ends the list. Without a way the list is `from` alone.
void Object_000BFF60::func_000C02D0(Entry_000C5EA0 *head, int from, int to)
{
    for (int i = 0; i < data->count; i++) {
        visits[i].from = -1;
        visits[i].cost = 0.0f;
    }

    visits[from].from = -2;
    current = 0;
    following = 1;
    goal = to;
    queues[current][0] = from;
    queues[current][1] = -1;
    queues[following][0] = -1;

    if (func_000C0050()) {
        int *path = (int *)&visits[data->count];
        int count = 0;
        for (int box = to; box != from; box = visits[box].from, count++) {
            path[count] = box;
        }
        path[count] = from;

        Entry_000C5EA0 *entry = head;
        if (count > 0) {
            for (int j = count; j > 0; j--) {
                // Retail writes both: the box's fields (0xC0383-0xC0397), then the door's over them (0xC03A2-0xC03D6).
                entry->key = path[j];
                Box_000CBE60 *box = &data->boxes[path[j]];
                entry->center = &box->center;
                entry->unknown_08 = 0;

                entry->key = path[j - 1];
                Door_000C02D0 *door = data->boxes[path[j - 1]].doors;
                while (path[j] != door->box) {
                    door++;
                }
                entry->center = &door->point;
                entry->unknown_08 = 1;
                if (entry->next == head) {
                    entry->key = -1;
                    entry->center = 0;
                    entry->unknown_08 = 4;
                    entry = entry->next;
                    break;
                }
                entry = entry->next;
            }
            if (entry != head) {
                if (entry->next != head) {
                    entry->key = to;
                    entry->center = &data->boxes[to].center;
                    entry->unknown_08 = 0;
                    entry = entry->next;
                    entry->key = -1;
                    entry->center = 0;
                    entry->unknown_08 = 4;
                } else {
                    entry = entry->next;
                    entry->key = -1;
                    entry->center = 0;
                    entry->unknown_08 = 4;
                }
            }
        }
    } else {
        head->key = from;
        head->center = &data->boxes[from].center;
        head->unknown_08 = 0;
        Entry_000C5EA0 *next = head->next;
        next->key = -1;
        next->center = 0;
        next->unknown_08 = 4;
    }
}
