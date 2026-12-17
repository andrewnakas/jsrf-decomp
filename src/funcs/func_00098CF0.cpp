struct Object_000A1C50 {
    int func_0007F880();
    void func_00089E00();
    void func_0008D280();
    void func_0008E5A0();
    int func_00090CA0(int *result, int flag);
    int func_00091380(int *first, int *second);
    void func_00098CF0();
};

extern int (Object_000A1C50::*data_0020E524[])(int first, int second);
extern void (Object_000A1C50::*data_0020E554[])(int result);

void Object_000A1C50::func_00098CF0()
{
    int first;
    int second;
    func_0008E5A0();
    func_0008D280();
    func_00089E00();
    int index = func_00091380(&first, &second);
    int flag;
    unsigned int word = func_0007F880();
    if (word & 0x10) {
        flag = 1;
    } else {
        flag = 0;
    }
    int result = 0;
    int kind = func_00090CA0(&result, flag);
    if (!data_0020E524[index] || !(this->*data_0020E524[index])(first, second)) {
        if (data_0020E554[kind]) {
            (this->*data_0020E554[kind])(result);
        }
    }
}
