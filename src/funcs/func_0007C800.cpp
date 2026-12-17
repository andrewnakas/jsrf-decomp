void func_00025740(unsigned int index, int argument);
void func_0004EAF0();

struct Game {
    void func_000126D0(int argument);
    void func_000127C0(int first, unsigned int second);
    int func_000127E0(int id);
};

extern Game *data_0022FCE0;

struct Object_000667D0 {
    void func_000666F0(int first, int second);
};

extern Object_000667D0 *data_00251F24;

struct Object_0007C250 {
    char unknown_00[0x48];
    int state;

    void func_0007C800();
};

// State handler: sends the game's entry 0x1a8 to need 0x12 (func_00025740), then by that entry. At 1: with entry 0x1ab
// at 1, entry 0 to 0xa, func_000666F0(0, 1) of 0x251F24 and state 0xa; otherwise func_0004EAF0, entry 0 to 0x1c and
// state 0x1c. At 0: need 0xa (0), func_000126D0(0), then by entry 0x1a3: 0 picks by entry 0x1a4 (1: state 0x1c with
// entry 3 at 0x5f and 0x1a4 cleared; 3: state 0x2c, entry 0 to 0x14 and func_000666F0(0, 1); else state 0x1c with
// entry 3 cleared), 2 is state 0x1c with entry 3 at 0x5f, 3 is state 0x20, 8-11 state 0x24, anything else state 0.
void Object_0007C250::func_0007C800()
{
    func_00025740(0x12, data_0022FCE0->func_000127E0(0x1a8));
    switch (data_0022FCE0->func_000127E0(0x1a8)) {
    case 1:
        if (data_0022FCE0->func_000127E0(0x1ab) == 1) {
            data_0022FCE0->func_000127C0(0, 0xa);
            data_00251F24->func_000666F0(0, 1);
            state = 0xa;
        } else {
            func_0004EAF0();
            data_0022FCE0->func_000127C0(0, 0x1c);
            state = 0x1c;
        }
        break;
    case 0:
        func_00025740(0xa, 0);
        data_0022FCE0->func_000126D0(0);
        switch (data_0022FCE0->func_000127E0(0x1a3)) {
        case 0:
            switch (data_0022FCE0->func_000127E0(0x1a4)) {
            case 1:
                func_0004EAF0();
                data_0022FCE0->func_000127C0(0, 0x1c);
                data_0022FCE0->func_000127C0(3, 0x5f);
                data_0022FCE0->func_000127C0(0x1a4, 0);
                state = 0x1c;
                break;
            case 3:
                state = 0x2c;
                data_0022FCE0->func_000127C0(0, 0x14);
                data_00251F24->func_000666F0(0, 1);
                break;
            default:
                func_0004EAF0();
                data_0022FCE0->func_000127C0(0, 0x1c);
                data_0022FCE0->func_000127C0(3, 0);
                state = 0x1c;
                break;
            }
            break;
        case 3:
            data_0022FCE0->func_000127C0(0, 0x20);
            state = 0x20;
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            data_0022FCE0->func_000127C0(0, 0x24);
            state = 0x24;
            break;
        case 2:
            func_0004EAF0();
            data_0022FCE0->func_000127C0(0, 0x1c);
            data_0022FCE0->func_000127C0(3, 0x5f);
            state = 0x1c;
            break;
        default:
            state = 0;
            break;
        }
        break;
    }
}
