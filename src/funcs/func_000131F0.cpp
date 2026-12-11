/* const: 0x100000 */
/* const: 0x10000 */
/* const: 0x20000 */
struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24(unsigned int value);
    virtual void __stdcall slot25(int value);
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30(int value);
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42(int value);
    virtual void __stdcall slot43();
    virtual int __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78(int value);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;
extern int data_00251D88;
extern int data_00251D84;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    unsigned int flags;
    int id;
    char unknown_0c[0x1c];
    Node *child;
    char unknown_2c[8];
    Node *drawNext;
    char unknown_38[8];
    Node *sortNext;
    char unknown_44[0x50];
    int unknown_94;

    void func_00011220();
    void func_00011260();
    void func_00011450();
    void func_00011490();
    void func_00011680();
    void func_000116C0();
    void func_000118B0();
    void func_000118F0();
    void func_00011AE0();
    void func_00011B20();
};

struct Matrix_001BA950 {
    float m[4][4];
};

void func_001BA8A0();
void __fastcall func_001BA950(Matrix_001BA950 *matrix);

struct NodeList {
    Node *head;
    Node **tail;
};

struct Game;
extern Game *data_0022FCE0;

// The game (constructor 0x12210, table 0x1C4458).
struct Game {
    char unknown_0000[0x34];
    unsigned int clear;
    char unknown_0038[8];
    int pass_40;
    int pass_44;
    int pass_48;
    int pass_4c;
    char unknown_0050[0x20];
    int restore;
    char unknown_0074[0x7f28];
    NodeList lists[2];
    Node *sorted;
    Node **sortedTail;
    char unknown_7fb4[0x838];
    Node *current;
    int currentId;
    int currentValue;
    Matrix_001BA950 matrix;

    __forceinline void useState73()
    {
        if (data_001FA1D0 != 1) {
            data_001FA1D0 = 1;
            data_00251D6C->slot73(1);
        }
    }

    __forceinline void useState78(int value)
    {
        if (data_00251D84 != value) {
            data_00251D84 = value;
            data_00251D6C->slot78(value);
        }
    }

    __forceinline void sortAll()
    {
        func_00012A20(0);
        func_00012A20(8);
        func_00012A20(16);
        func_00012A20(24);
    }

    __forceinline void drawNode(Node *node, int argument)
    {
        if (pass_40) {
            node->func_00011C80_2(argument);
        } else if (pass_44) {
            node->func_00011C80_1(argument);
        } else if (pass_48) {
            node->func_00011C80_3(argument);
        } else if (pass_4c) {
            node->func_00011C80_4(argument);
        } else {
            node->func_00011C80(argument);
        }
        if (restore) {
            func_001BA950(&matrix);
        }
    }

    __forceinline void walkFirst(Node *node)
    {
        if (node) {
            if (pass_40) {
                node->func_000116C0();
            } else if (pass_44) {
                node->func_00011490();
            } else if (pass_48) {
                node->func_000118F0();
            } else if (pass_4c) {
                node->func_00011B20();
            } else {
                node->func_00011260();
            }
        }
    }

    __forceinline void walkSecond(Node *node)
    {
        if (node) {
            if (pass_40) {
                node->func_00011680();
            } else if (pass_44) {
                node->func_00011450();
            } else if (pass_48) {
                node->func_000118B0();
            } else if (pass_4c) {
                node->func_00011AE0();
            } else {
                node->func_00011220();
            }
        }
    }

    __forceinline void appendSorted(Node *node)
    {
        node->sortNext = 0;
        *sortedTail = node;
        sortedTail = &node->sortNext;
    }

    void func_00012580(Node *node, int argument);
    void func_000125E0(unsigned int include, int argument, int sortedArgument, unsigned int required,
                       unsigned int maskBits, int masked, int both);
    void func_00012680(Node *node);
    void func_00012A20(int shift);
    void func_00012C80(unsigned int required, int split);
    void func_000131F0();
};

// Draws the frame's node lists. First the nodes of the first list with flag 0x400000 (pass 0x13 and, when it asked
// to, the 0x800000 passes and pass 0x14), then the other nodes without 0x410000 (pass 0x13, the passes unless flag 2,
// the child tree), when slot 44 succeeds pass 0x14 of the same nodes and their trees, then the nodes with flag 0x10000
// are chained at +0x40 into the game's sorted list, sorted by func_00012A20 and drawn the same way, and last the
// second list (func_000125E0 with 0x20000).
void Game::func_000131F0()
{
    int drawn = 0;
    for (current = lists[0].head; current; current = current->drawNext) {
        if (current->flags & 0x400000) {
            currentId = current->id;
            currentValue = current->unknown_94;
            func_001BA8A0();
            useState73();
            restore = 0;
            drawNode(current, 0x13);
            if (restore) {
                drawn = 1;
                if (data_00251D6C->slot44() >= 0) {
                    func_00012C80(0x800000, 0);
                    useState73();
                    walkFirst(current->child);
                    useState73();
                    restore = 0;
                    func_00012580(current, 0x14);
                    if (restore) {
                        func_00012680(current->child);
                    }
                    data_00251D6C->slot45();
                }
            }
        }
    }
    if (drawn) {
        if (data_00251D88 != -1) {
            data_00251D88 = -1;
            data_00251D6C->slot42(-1);
        }
        data_00251D6C->slot24(clear);
        data_00251D6C->slot30(0);
        data_00251D6C->slot25(-1);
    }

    for (current = lists[0].head; current; current = current->drawNext) {
        currentId = current->id;
        currentValue = current->unknown_94;
        func_001BA8A0();
        if (!(current->flags & 0x410000)) {
            useState73();
            restore = 0;
            drawNode(current, 0x13);
            if (restore) {
                if (data_00251D6C->slot44() >= 0) {
                    if (!(current->flags & 2)) {
                        if (current->flags & 0x100000) {
                            func_00012C80(0, 1);
                        } else {
                            func_00012C80(0, 0);
                        }
                    }
                    useState73();
                    walkFirst(current->child);
                    data_00251D6C->slot45();
                }
            }
        }
    }

    if (data_00251D88 != -1) {
        data_00251D88 = -1;
        data_00251D6C->slot42(-1);
    }
    if (data_00251D6C->slot44() < 0) {
        return;
    }

    current = lists[0].head;
    while (current) {
        currentId = current->id;
        currentValue = current->unknown_94;
        if (!(current->flags & 0x410000)) {
            restore = 0;
            drawNode(current, 0x14);
            if (restore) {
                walkSecond(current->child);
            }
        }
        current = current->drawNext;
    }

    current = lists[0].head;
    sorted = 0;
    sortedTail = &data_0022FCE0->sorted;
    unsigned int count = 0;
    if (current) {
        do {
            if (current->flags & 0x10000) {
                data_0022FCE0->appendSorted(current);
                count++;
            }
            current = current->drawNext;
        } while (current);
    }
    data_0022FCE0->sortAll();
    if (count > 0) {
        data_00251D6C->slot25(3);
        int saved = data_00251D84;
        useState78(0);
        for (current = data_0022FCE0->sorted; current; current = current->sortNext) {
            currentId = current->id;
            currentValue = current->unknown_94;
            func_001BA8A0();
            useState73();
            restore = 0;
            drawNode(current, 0x13);
            if (restore) {
                if (!(current->flags & 2)) {
                    func_00012C80(0, 0);
                }
                useState73();
                restore = 0;
                func_00012580(current, 0x14);
                if (restore) {
                    func_00012680(current->child);
                }
            }
        }
        useState78(saved);
    }
    if (lists[1].head) {
        useState73();
        func_000125E0(0x20000, 0, 0, 0, 1, 0, 0);
    }
    data_00251D6C->slot45();
}
