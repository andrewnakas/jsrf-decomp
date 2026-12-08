struct Vector3 {
    float x;
    float y;
    float z;
};

struct Entry_50 {
    Vector3 diffuse;
    float diffuseAlpha;
    Vector3 ambient;
    float ambientAlpha;
    Vector3 specular;
    float specularAlpha;
    Vector3 emissive;
    float emissiveAlpha;
    float power;
    char unknown_44[0xC];
};

struct Entry {
    unsigned long unknown_00;
    unsigned long index;
    unsigned long state;
    Vector3 diffuse;
    float diffuseAlpha;
    Vector3 specular;
    float specularAlpha;
    char unknown_2C[0x10];
    Vector3 position;
    char unknown_48[0xC];
    float range;
    char unknown_58[0xC];
    float attenuation;
    char unknown_68[0x8];
};

void __fastcall func_001BAC00(Vector3 *destination, const Vector3 *source);
void __fastcall func_001BAB20(Vector3 *destination, const Vector3 *source);
void __fastcall func_0014C410(Vector3 *destination, const Vector3 *source);
void __fastcall func_00186950(Vector3 *destination, const Vector3 *first, const Vector3 *second);
float __fastcall func_0014C800(const Vector3 *first, const Vector3 *second);
float __cdecl func_0014C850(float first, float second);
void __fastcall func_0014C370(Vector3 *destination, const Vector3 *source, float scale);
void __fastcall func_00186A30(float *destination, unsigned long color);
void __fastcall func_001869E0(float *destination, unsigned long color);
void __fastcall func_0014C300(Vector3 *destination, const Vector3 *first, const Vector3 *second);
float __cdecl func_00186AB0(float base, float exponent);
void __fastcall func_0014C4C0(Vector3 *destination, const Vector3 *first, const Vector3 *second);
float __fastcall func_0014C6B0(const Vector3 *vector);
float __cdecl func_00186A90(float value);
void __fastcall func_0014C730(Vector3 *destination, Vector3 *source, float scale);
float __cdecl func_0014CCA0(float value, float minimum, float maximum);

extern float data_00264D38[];
extern Vector3 data_00264CC4;
extern Vector3 data_00264D08;
extern Vector3 data_00264D18;
extern Vector3 data_00264CA4;
extern Vector3 data_00264CB4;
extern Entry_50 *data_00264D48;
extern Entry **data_00264E6C;

struct Stats {
    unsigned long func_00156050(const float *color);
    unsigned long func_001560C0(const float *color);
};

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_00154560(unsigned long argument1, unsigned long argument2, unsigned long argument3,
                                         unsigned long argument4);  // slot 23

    Stats stats;
};

// Evaluates directional and point lighting at position argument2 with normal argument3 (using vertex colors argument4
// when given, otherwise the current material at data_00264D48) and writes packed diffuse and specular colours to
// argument1.
long __stdcall Object_001E0F00::func_00154560(unsigned long argument1, unsigned long argument2,
                                              unsigned long argument3, unsigned long argument4)
{
    if (!argument1 || !argument3)
        return 0x80070057;

    float diffuse[4];
    float specular[4];
    float ambient[4];
    float normal[4];
    func_001BAC00((Vector3 *)normal, (const Vector3 *)argument3);
    func_0014C410((Vector3 *)normal, (const Vector3 *)normal);

    ambient[0] = data_00264D38[0];
    ambient[1] = data_00264D38[1];
    ambient[2] = data_00264D38[2];
    func_00186950((Vector3 *)ambient, (const Vector3 *)ambient, &data_00264CC4);

    float ndotl1 = func_0014C850(-func_0014C800((const Vector3 *)normal, &data_00264D08), 0.0f);
    float ndotl2 = func_0014C850(-func_0014C800((const Vector3 *)normal, &data_00264D18), 0.0f);

    float alpha;
    func_0014C370((Vector3 *)diffuse, &data_00264CA4, ndotl1);

    if (argument4) {
        const unsigned long *colors = (const unsigned long *)argument4;
        func_0014C370((Vector3 *)specular, &data_00264CB4, ndotl2);
        float matDiffuse[4];
        float matSpecular[4];
        func_00186A30(matDiffuse, colors[0]);
        func_001869E0(matSpecular, colors[1]);
        alpha = matDiffuse[3];
        func_00186950((Vector3 *)diffuse, (const Vector3 *)diffuse, (const Vector3 *)matDiffuse);
        func_0014C300((Vector3 *)diffuse, (const Vector3 *)diffuse, (const Vector3 *)ambient);
        func_00186950((Vector3 *)specular, (const Vector3 *)specular, (const Vector3 *)matSpecular);
        func_0014C300((Vector3 *)specular, (const Vector3 *)specular, (const Vector3 *)ambient);
    } else {
        Entry_50 *material = data_00264D48;
        func_0014C370((Vector3 *)specular, &data_00264CB4, func_00186AB0(ndotl2, material->power));
        alpha = material->diffuseAlpha;
        func_00186950((Vector3 *)ambient, (const Vector3 *)ambient, &material->ambient);
        func_00186950((Vector3 *)diffuse, (const Vector3 *)diffuse, &material->diffuse);
        func_0014C300((Vector3 *)diffuse, (const Vector3 *)diffuse, &material->emissive);
        func_0014C300((Vector3 *)diffuse, (const Vector3 *)diffuse, (const Vector3 *)ambient);
        func_00186950((Vector3 *)specular, (const Vector3 *)specular, &material->specular);
        func_0014C300((Vector3 *)specular, (const Vector3 *)specular, &material->ambient);
    }

    if (data_00264E6C && argument2) {
        float delta[4];
        float worldPos[4];
        func_001BAB20((Vector3 *)worldPos, (const Vector3 *)argument2);
        for (Entry **list = data_00264E6C; *list; list++) {
            Entry *light = *list;
            func_0014C4C0((Vector3 *)delta, (const Vector3 *)worldPos, &light->position);
            float dist = func_0014C6B0((const Vector3 *)delta);
            if (dist < light->range) {
                func_0014C410((Vector3 *)delta, (const Vector3 *)delta);
                ndotl2 = func_0014C850(-func_0014C800((const Vector3 *)normal, (const Vector3 *)delta), 0.0f);
                float weight = func_00186A90(dist * light->attenuation * dist) * ndotl2;
                func_0014C730((Vector3 *)diffuse, &light->diffuse, weight);
                func_0014C730((Vector3 *)specular, &light->specular, weight);
            }
        }
    }

    diffuse[0] = func_0014CCA0(diffuse[0], 0.0f, 1.0f);
    diffuse[1] = func_0014CCA0(diffuse[1], 0.0f, 1.0f);
    diffuse[2] = func_0014CCA0(diffuse[2], 0.0f, 1.0f);
    diffuse[3] = alpha;
    specular[0] = func_0014CCA0(specular[0], 0.0f, 1.0f);
    specular[1] = func_0014CCA0(specular[1], 0.0f, 1.0f);
    specular[2] = func_0014CCA0(specular[2], 0.0f, 1.0f);

    unsigned long *out = (unsigned long *)argument1;
    out[0] = stats.func_00156050(diffuse);
    out[1] = stats.func_001560C0(specular);
    return 0;
}
