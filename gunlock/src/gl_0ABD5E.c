/* ROM 0x0ABD5E: clear or populate the title/copyright text layer planes. */
#include "gl_auto.h"

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

int Gl_0ABD5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5CF4u) != 4u) {                 /* 0x0ABD5E, 0x0ABD64 */
        if (call_2c50(m, r, 0x2384u, 0x1Eu, 0x000AC0A6u, 0x000ABD7Au) < 0) /* 0x0ABD68..0x0ABD74 */
            return -1;
        if (call_2c50(m, r, 0x2404u, 0x1Eu, 0x000AC38Eu, 0x000ABD8Cu) < 0) /* 0x0ABD7A..0x0ABD86 */
            return -1;
    } else {
        if (call_2c50(m, r, 0x2384u, 0x1Eu, 0x000AC068u, 0x000ABDA0u) < 0) /* 0x0ABD8E..0x0ABD9A */
            return -1;
        if (call_2c50(m, r, 0x2404u, 0x1Eu, 0x000AC068u, 0x000ABDB2u) < 0) /* 0x0ABDA0..0x0ABDAC */
            return -1;
    }

    if (call_2c50(m, r, 0x2304u, 0x1Eu, 0x000AC068u, 0x000ABDC4u) < 0) /* 0x0ABDB2..0x0ABDBE */
        return -1;
    if (call_2c50(m, r, 0x2484u, 0x1Eu, 0x000AC068u, 0x000ABDD6u) < 0) /* 0x0ABDC4..0x0ABDD0 */
        return -1;
    if (call_2c50(m, r, 0x0404u, 0x0Eu, 0x000AC068u, 0x000ABDE8u) < 0) /* 0x0ABDD6..0x0ABDE2 */
        return -1;

    r->a[7] += 4u;                                     /* 0x0ABDE8 */
    return 0;
}
