struct Object_000A1C50 {
    char unknown_0000[0x118];
    int flag_118;
    int action;
    char unknown_0120[0x350];
    int flag_470;
    int trick;
    char unknown_0478[0x85c];
    float speed;
    char unknown_0cd8[0x194];
    int animId;

    unsigned int func_0007F9B0(unsigned int range);

    // One of the two tricks, evenly.
    __forceinline int pickTrick()
    {
        if (func_0007F9B0(100) < 50) {
            return 0x85;
        }
        return 0x87;
    }
    int func_00089AD0();
    int func_00089B50();
    void func_000A1FC0();
    void func_000A2040();
    void func_000A23D0();
    void func_0008D040();

};

// Updates player trick/boost state when speed (+0xcd4) exceeds 1.3888888f: dispatches func_00089AD0's
// trick kind into action (+0x11c) and calls func_000A23D0, or falls back to func_00089B50 / func_000A2040.
void Object_000A1C50::func_0008D040()
{
    int nextFlag = 0;
    if (speed > 1.3888888359069824f) {
        int kind = func_00089AD0();
        if (kind) {
            switch (animId) {
            case 0x85:
                action = 0x86;
                func_000A1FC0();
                break;
            case 0x87:
                action = 0x88;
                func_000A1FC0();
                break;
            default:
                switch (kind) {
                case 1:
                    action = func_0007F9B0(100) < 50 ? 0x8f : 0x90;
                    break;
                case 2:
                    action = 0x8a;
                    break;
                case 3:
                    action = 0x89;
                    break;
                case 4:
                    action = 0x8e;
                    break;
                case 5:
                    action = 0x8d;
                    break;
                case 6:
                    action = 0x8c;
                    break;
                case 7:
                    action = 0x8b;
                    break;
                }
                break;
            }
            flag_118 = 1;
            func_000A23D0();
            trick = pickTrick();
            nextFlag = 1;
        } else if (func_00089B50()) {
            if (!flag_470) {
                trick = pickTrick();
                func_000A2040();
            }
            nextFlag = 1;
        }
    } else if (flag_470) {
        if (flag_118) {
            flag_118 = 0;
        }
    }
    flag_470 = nextFlag;
}
