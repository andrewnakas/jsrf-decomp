/* fuzzy: 46.8 */
extern void **data_00264F68;
extern void **data_00264F6C;
extern unsigned long data_00264F78[0x20];

unsigned long __stdcall func_00192990(void *object);
void func_0014E580(unsigned long *table, void *object);

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_0014CF20(const void *iid, void **object);  // slot 0
    void func_0014F640(unsigned int index);
    int func_00154B00(unsigned int index);
};

// Releases entry index of the table at data_00264F68 (func_00192990 until it returns 0) and drops the
// matching entry of data_00264F6C from the slot table at data_00264F78 (func_0014E580).
// Retail branches on func_00154B00's result into two identical release loops (zero result first); the
// result is not used otherwise. Retail stores the loop's final 0 from eax and keeps each loop's store
// apart; here the two stores share one tail. func_0014E580 takes the slot table in eax in retail (see that
// unit); here it is a stack parameter.
void Object_001E0F00::func_0014F640(unsigned int index)
{
    if (data_00264F68[index]) {
        if (!func_00154B00(index)) {
            while (func_00192990(data_00264F68[index])) {
            }
            data_00264F68[index] = 0;
        } else {
            while (func_00192990(data_00264F68[index])) {
            }
            data_00264F68[index] = 0;
        }
    }
    if (data_00264F6C[index]) {
        func_0014E580(data_00264F78, data_00264F6C[index]);
        data_00264F6C[index] = 0;
    }
}
