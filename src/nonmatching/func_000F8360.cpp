/* fuzzy: 55.1 */
extern "C" unsigned int strlen(const char *);

struct Game {
    void func_000127C0(int index, int value);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();
    char unknown_04[0x3c];
};

struct Line {
    char text[0x114];
};

// A direct child of Node (table 0x1D07B0) that shows its lines of text a character or a code at a time.
struct Object_000F96A0 : Node {
    int func_000F81B0(const char *text);
    void func_000F8360();

    char unknown_040[4];
    unsigned int state;
    char unknown_048[8];
    Line *lines;
    char buffer[0x100];
    char unknown_154[8];
    int current;
    char unknown_160[8];
    int length;
    int position;
};

// Not byte-matchable: retail keeps the text pointer in edx across the call to func_000F81B0 and reads `mov dl,
// [edx]` after the jump table, relying on edx surviving the call (func_000F81B0 preserves it); this source reloads it.
//
// Copies the next character or code of the current line to the buffer and keeps the buffer terminated: a plain
// character (kind 0) or a two-byte one (1, "$$") ends the step; "$" codes of two (unknown, "$n"), three ("$c"),
// four (kind 4) or five ("$x") bytes are copied and the next one follows at once; "$f", "$h", "$m" (one digit) and
// "$o" (two digits) set game values 0x193 to 0x196 and go on. Past the line's end the state's top bit is set.
void Object_000F96A0::func_000F8360()
{
    int position = this->position;
    char *line = lines[current].text;
    const char *text = line + position;
    switch (func_000F81B0(text)) {
    case 0:
        buffer[length] = *text;
        length++;
        this->position++;
        buffer[length] = 0;
        break;
    case 1:
    case 6:
        buffer[length] = *text;
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = 0;
        break;
    case 2:
    case 12:
        buffer[length] = *text;
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        func_000F8360();
        break;
    case 3:
        buffer[length] = *text;
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        func_000F8360();
        break;
    case 4:
        buffer[length] = *text;
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        func_000F8360();
        break;
    case 5:
        buffer[length] = *text;
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        buffer[length] = line[this->position];
        length++;
        this->position++;
        func_000F8360();
        break;
    case 18:
        this->position = position + 2;
        data_0022FCE0->func_000127C0(0x193, line[this->position++] - '0');
        func_000F8360();
        break;
    case 19:
        this->position = position + 2;
        data_0022FCE0->func_000127C0(0x195, line[this->position++] - '0');
        func_000F8360();
        break;
    case 20:
        this->position = position + 2;
        data_0022FCE0->func_000127C0(0x194, line[this->position++] - '0');
        func_000F8360();
        break;
    case 21: {
        this->position = position + 2;
        int tens = line[this->position++];
        int ones = line[this->position++];
        data_0022FCE0->func_000127C0(0x196, (tens - '0') * 10 + (ones - '0'));
        func_000F8360();
        break;
    }
    }
    if (this->position > strlen(line)) {
        state |= 0x80000000;
    }
}
