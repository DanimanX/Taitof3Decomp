/* ROM 0x0ACE24: fade out and clear the scene planes once the parent timer passes 0x2C0/0x320. */
#include "gl_auto.h"

static int call_2cca(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002CCA(m, r);
}

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

int Gl_0ACE24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t v68 = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);

    if (v68 <= 0x2C0u) {                               /* 0x0ACE24, 0x0ACE30 */
        r->a[7] += 4u;                                 /* 0x0ACE32 */
        return 0;
    }

    wr32(m, a4 + 4u, 0x000ACE3Cu);                     /* 0x0ACE34 */
    if (call_2cca(m, r, 0x2804u, 0x1Eu, 2u, 0x000B1D2Cu, 0x000ACE50u) < 0) /* 0x0ACE3C..0x0ACE4A */
        return -1;
    if (call_2cca(m, r, 0x4904u, 0x1Au, 2u, 0x000B1D2Cu, 0x000ACE64u) < 0) /* 0x0ACE50..0x0ACE5E */
        return -1;
    if (call_2cca(m, r, 0x5584u, 0x1Au, 2u, 0x000B1D2Cu, 0x000ACE78u) < 0) /* 0x0ACE64..0x0ACE72 */
        return -1;

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) <= 0x320u) { /* 0x0ACE78, 0x0ACE84 */
        r->a[7] += 4u;                                 /* 0x0ACE86 */
        return 0;
    }

    r->a[2] = 0x000B12FAu;                             /* 0x0ACE88 */
    r->a[3] = 0x00612000u;                             /* 0x0ACE8E */
    push_long(m, r, 0x000ACE9Au);                      /* 0x0ACE94 */
    if (Gl_013090(m, r) < 0)
        return -1;

    if (call_2c50(m, r, 0x4904u, 0x1Eu, 0x000B1A06u, 0x000ACEACu) < 0) /* 0x0ACE9A..0x0ACEA6 */
        return -1;
    if (call_2c50(m, r, 0x5584u, 0x1Eu, 0x000B1A06u, 0x000ACEBEu) < 0) /* 0x0ACEAC..0x0ACEB8 */
        return -1;

    wr16(m, a4, 0u);                                   /* 0x0ACEBE */
    r->a[7] += 4u;                                     /* 0x0ACEC0 */
    return 0;
}
