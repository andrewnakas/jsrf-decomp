/* fuzzy: 53.5 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
int func_0014C7A0(float cosine);

// The heading of `direction` about the y axis (16-bit angle, 65536 a turn): the angle between its level part and
// -z, taken the other way round when it points to +x. Retail takes `direction` in eax (a link-time convention);
// here it is an ordinary parameter.
int func_00060BD0(const Vector3 *direction)
{
    Vector3 forward;
    Vector3 level;
    level = *direction;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = -1.0f;
    level.y = 0.0f;
    func_0014C410(&level, &level);
    float cosine = func_0014C800(&level, &forward);
    int angle = func_0014C7A0(cosine);
    if (level.x > 0.0f) {
        return 0x10000 - angle;
    }
    return angle;
}
