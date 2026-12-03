extern void *data_00264BA4;
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

// Releases the lookup table and clears its pointer.
void func_0014CAD0()
{
    func_00145A5D(data_00264BA4, 0, 0x8000);
    data_00264BA4 = 0;
}
