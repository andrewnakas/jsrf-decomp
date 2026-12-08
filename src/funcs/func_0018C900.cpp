struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
};

struct Object_00014A80 {
    virtual ~Object_00014A80()
    {
        Node *node = (Node *)data_0022FCE0->func_000128C0(0x50);
        if (node) {
            node->func_00011BE0(node);
            node->func_00011C20(node->child);
        }
    }
};

extern Object_00014A80 data_001EB938;

// The destructor of data_001EB938, registered by func_0018ACC0: unlinks object 0x50.
void func_0018C900()
{
    data_001EB938.~Object_00014A80();
}
