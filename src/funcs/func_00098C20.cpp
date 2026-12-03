struct Object_000A1C50 {
    char unknown_000[0x11c];
    int value_11c;
    char unknown_120[0xa0c - 0x120];
    int value_a0c;
    char unknown_a10[0xb94 - 0xa10];
    int value_b94;
    int value_b98;
    int value_b9c;
    int value_ba0;
    char unknown_ba4[0xcbc - 0xba4];
    int value_cbc;
    int value_cc0;
    int value_cc4;
    char unknown_cc8[0xe50 - 0xcc8];
    int value_e50;
    char unknown_e54[0xe58 - 0xe54];
    int value_e58;
    char unknown_e5c[0x1150 - 0xe5c];
    int value_1150;
    int value_1154;
    int unknown_1158;
    int value_115c;

    void func_0009C240();
    void func_0009C2F0();
    void func_000A1F50();
    void func_00098C20();
};

// Enters state 7: copies the three words at 0x1150 / 0x1154 / 0x115c to 0xcbc / 0xcc4 / 0xcc0, sets the motion
// 0x78 with a 180-frame timer, runs func_000A1F50, func_0009C2F0 and func_0009C240, and marks 0xb94.
void Object_000A1C50::func_00098C20()
{
    value_e58 = 7;
    value_ba0 = 0xb4;
    value_b9c = 0;
    value_11c = 0x78;
    value_b98 = 0;
    value_cbc = value_1150;
    value_cc4 = value_1154;
    value_cc0 = value_115c;
    func_000A1F50();
    func_0009C2F0();
    func_0009C240();
    value_b94 = 1;
    value_a0c = 0;
    value_e50 = 7;
}
