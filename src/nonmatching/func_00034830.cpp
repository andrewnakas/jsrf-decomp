/* fuzzy: 66.7 */
struct Object_000265A0 {
    char unknown_0000[0x15fc];
    int unknown_15fc;

    int func_00034830(int unused);
};

// Says whether the field at +0x15fc is set.
int Object_000265A0::func_00034830(int)
{
    int result = unknown_15fc;
    if (result)
        result = 1;
    return result;
}
