/* sym: ??0Object_00066980@@QAE@XZ = 0x00066920 */
inline void *operator new(unsigned int, void *place)
{
    return place;
}

struct Object_00066980 {
    Object_00066980();
};

extern Object_00066980 data_00257C80;

// Constructs data_00257C80 (it has no destructor to register).
void func_0018AFA0()
{
    new (&data_00257C80) Object_00066980;
}
