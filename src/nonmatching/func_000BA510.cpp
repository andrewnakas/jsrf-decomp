/* fuzzy: 91.1 */
// Maps an object id to its flag word for func_000BAA30 (0x20000800 for the ids not listed). Retail passes `id` in
// eax (custom convention, see the conv column); here it is an ordinary parameter.
unsigned int func_000BA510(int id /* eax */)
{
    switch (id) {
    case 0x1e:
        return 0;
    case 0x1f:
    case 0x21:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0xae:
    case 0xaf:
    case 0xc1:
    case 0xc2:
    case 0xc3:
        return 0xa0000800;
    case 0x3f:
    case 0x5b:
        return 0x90000800;
    case 0x93:
    case 0x94:
    case 0xb1:
    case 0xb2:
        return 0x90000000;
    case 0x42:
    case 0x44:
        return 0x10000080;
    case 0x4f:
    case 0x50:
    case 0xad:
        return 0x10000800;
    case 0xbc:
    case 0xbd:
    case 0xbe:
        return 0x8000000;
    default:
        return 0x20000800;
    }
}

