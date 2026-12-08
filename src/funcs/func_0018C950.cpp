/* sym: ??1Object_00016200@@QAE@XZ = 0x00016160 */
struct Object_00016200 {
    ~Object_00016200();
};

extern Object_00016200 data_0022FCE8;

// The destructor of data_0022FCE8, registered by func_0018AD00.
void func_0018C950()
{
    data_0022FCE8.~Object_00016200();
}
