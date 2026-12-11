extern "C" unsigned int strlen(const char *text);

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
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;

    Node *func_00011BD0();
};


// One line of the text (0x114 bytes): its kind at 0x100 and the lines to step at 0x104.
struct Line_000F8930 {
    char text[0x100];
    int kind;
    int step;
    int alternate;
    char unknown_10c[8];
};

// A direct child of Node (table 0x1D07B0) that shows its lines of text a character or a code at a time.
struct Object_000F96A0 : Node {
    char unknown_040[4];
    unsigned int state;
    char unknown_048[8];
    Line_000F8930 *lines;
    char unknown_054[0x104];
    unsigned int count;
    unsigned int current;
    unsigned int next;
    char unknown_164[4];
    int length;
    int position;
    int mode;
    int value_174;
    char unknown_178[8];
    int first;
    int second;

    void func_000F8360();
    int func_000F8700(int line);
    void func_000F8930();
    void func_000F86A0();
};

// Shows the rest of the current line at once: func_000F8360 until the position reaches the end of its text.
void Object_000F96A0::func_000F86A0()
{
    Line_000F8930 *line = &lines[current];
    while (position < strlen(line->text)) {
        func_000F8360();
    }
}
