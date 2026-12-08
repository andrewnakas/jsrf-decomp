// The zone tracker (data_001EB994): only its vtable shows here.
struct Object_00015130 {
    virtual ~Object_00015130() {}
};

extern Object_00015130 data_001EB994;

// The zone tracker's destructor, registered by func_0018ACF0.
void func_0018C940()
{
    data_001EB994.~Object_00015130();
}
