/* fuzzy: 66.7 */
struct Object_000265A0 {
    char unknown_0000[0x15bc];
    int unknown_15bc;

    int func_0002BFF0(int unused);
};

// Says whether the field at +0x15bc is set.
int Object_000265A0::func_0002BFF0(int)
{
    int result = unknown_15bc;
    if (result)
        result = 1;
    return result;
}
