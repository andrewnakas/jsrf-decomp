/* fuzzy: 46.2 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// A 4x4 matrix row (0x10 bytes); only the first three components are read here.
struct Row_0014DB40 {
    Vector3 xyz;
    float w;
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

// Transforms `v` by the three rows of `rows` (dot products) and normalizes the result into `out`.
// Retail passes `out` in esi, `rows` in edi and `v` in ebx (custom convention from link-time code
// generation); here they are ordinary stack parameters.
void func_0014DB40(Vector3 *out, const Row_0014DB40 *rows, const Vector3 *v)
{
    out->x = func_0014C800(&rows[0].xyz, v);
    out->y = func_0014C800(&rows[1].xyz, v);
    out->z = func_0014C800(&rows[2].xyz, v);
    func_0014C410(out, out);
}
