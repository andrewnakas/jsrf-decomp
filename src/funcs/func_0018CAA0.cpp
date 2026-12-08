int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

// The object at 0x251F5C: a table of 0x5e floats in memory of its own.
struct Object_000694A0 {
    ~Object_000694A0()
    {
        func_00145A5D(table, 0, 0x8000);
    }

    float *table;
};

extern Object_000694A0 data_00251F5C;

// The destructor of data_00251F5C, registered by func_0018AEF0: frees the table.
void func_0018CAA0()
{
    data_00251F5C.~Object_000694A0();
}
