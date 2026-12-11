/* fuzzy: 90.0 */
struct Vector3 { float x; float y; float z; };
float __fastcall func_0014C6B0(const Vector3 *vector);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
struct Contact_00088550 { char unknown_00[0x10]; Vector3 normal; char unknown_1c[0x108]; };
struct Object_000A1C50 { unsigned int func_00088550(Contact_00088550 *contacts, unsigned int count); };
unsigned int Object_000A1C50::func_00088550(Contact_00088550 *contacts, unsigned int count)
{
    Vector3 up; up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
    for (unsigned int i = 0; i < count; i++) {
        if (func_0014C6B0(&contacts[i].normal) > 0.1f) {
            Vector3 normal;
            normal.x = contacts[i].normal.x; normal.y = contacts[i].normal.y; normal.z = contacts[i].normal.z;
            func_0014C410(&normal, &normal);
            if (func_0014C800(&normal, &up) > 0.17365) continue;
        }
        unsigned int j = i;
        while (j < count) {
            contacts[j] = contacts[j + 1];
            j++;
        }
        count--;
    }
    return count;
}
