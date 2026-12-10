struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000A6340 {
    void func_000A6270(Vector3 *position, int kind, int value);
};

struct EntryItem_0006CB20 {
    char unknown_00[6];
    unsigned short value;
    char unknown_08[0x40];
};

struct ListNode_0006CB20 {
    EntryItem_0006CB20 *items;
    char unknown_004[0x174];
    int id;
    char unknown_17c[0x10];
    ListNode_0006CB20 *next;
};

struct Object_000149B0 {
    int unknown_00;
    ListNode_0006CB20 *entries;
    ListNode_0006CB20 *find(int key) {
        for (ListNode_0006CB20 *node = entries; node != 0; node = node->next) {
            if (node->id == key) return node;
        }
        return 0;
    }
};
extern Object_000149B0 data_0020C750;

struct Object_0006CE00 {
    char unknown_00[0x44];
    int id;
    char unknown_48[0xc];
    unsigned int count;
    int *ids;

    void func_0006CB20(Vector3 *position);
};

// Finds the list entry in data_0020C754 matching this->id and notifies each registered child object via
// func_000A6270(position, 9, items[i].value + 1).
void Object_0006CE00::func_0006CB20(Vector3 *position)
{
    ListNode_0006CB20 *node = data_0020C750.find(id);
    if (node != 0) {
        for (unsigned int i = 0; i < count; i++) {
            Object_000A6340 *obj = (Object_000A6340 *)data_0022FCE0->func_000128C0(ids[i]);
            if (obj != 0) {
                obj->func_000A6270(position, 9, node->items[i].value + 1);
            }
        }
    }
}
