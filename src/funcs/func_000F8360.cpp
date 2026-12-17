extern "C" unsigned int strlen(const char *);

struct Game {
    void func_000127C0(int index, unsigned int value);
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
    case 18: {
        this->position = position + 2;
        int d = line[this->position];
        this->position++;
        d -= '0';
        data_0022FCE0->func_000127C0(0x193, d);
        func_000F8360();
        break;
    }
    case 19: {
        this->position = position + 2;
        int d = line[this->position];
        this->position++;
        d -= '0';
        data_0022FCE0->func_000127C0(0x195, d);
        func_000F8360();
        break;
    }
    case 20: {
        this->position = position + 2;
        int d = line[this->position];
        this->position++;
        d -= '0';
        data_0022FCE0->func_000127C0(0x194, d);
        func_000F8360();
        break;
    }
    case 21: {
        this->position = position + 2;
        int tens = line[this->position];
        this->position++;
        int ones = line[this->position];
        this->position++;
        tens -= '0';
        ones -= '0';
        data_0022FCE0->func_000127C0(0x196, tens * 10 + ones);
        func_000F8360();
        break;
    }
    }
    if (this->position > strlen(line)) {
        state |= 0x80000000;
    }
}

// Rides along: the body of src/funcs/func_000F81B0.cpp.
int Object_000F96A0::func_000F81B0(const char *text)
{
    unsigned short c = text[0] & 0xff;
    if (c >= 0x80 && c < 0xa0) {
        return 1;
    }
    int kind;
    if (c == '$') {
        switch (text[1]) {
        case 'c':
            kind = 0x3;
            break;
        case 'n':
            kind = 0xc;
            break;
        case 'r':
            kind = 0x7;
            break;
        case 'e':
            kind = 0x8;
            break;
        case '$':
            kind = 0x6;
            break;
        case 's':
            kind = 0xb;
            break;
        case 'v':
            kind = 0x9;
            break;
        case 'j':
            kind = 0xa;
            break;
        case 'x':
            kind = 0x5;
            break;
        case 'p':
            kind = 0xd;
            break;
        case 'b':
            switch (text[2]) {
            case 'c':
                kind = 0xe;
                break;
            case 'j':
                kind = 0xf;
                break;
            case 'o':
                kind = 0x10;
                break;
            }
            break;
        case 'a':
            kind = 0x11;
            break;
        case 'f':
            kind = 0x12;
            break;
        case 'm':
            kind = 0x13;
            break;
        case 'h':
            kind = 0x14;
            break;
        case 'o':
            kind = 0x15;
            break;
        case 'g':
            kind = 0x16;
            break;
        default:
            kind = 2;
            break;
        }
    } else {
        kind = 0;
    }
    return kind;
}
