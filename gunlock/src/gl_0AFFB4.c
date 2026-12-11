/* ROM 0x0AFFB4: Advance projectile/spark script table at +0x60(A4) and queue sprite via 0x02ED76. */
#include "gl_auto.h"

int Gl_0AFFB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t ptr14 = rd32(m, a4 + 0x14u);

    if (rd32(m, ptr14 + 0x68u) >= 0x320u) {                /* 0x0AFFB4..0x0AFFC0 */
        wr16(m, a4, 0u);                                    /* 0x0AFFFA clr.w (a4) */
        r->a[7] += 4u;                                      /* 0x0AFFFC rts */
        return 0;
    }

    uint32_t script = rd32(m, a4 + 0x60u);                  /* 0x0AFFC2 */
    uint8_t val = rd8(m, script++);                         /* 0x0AFFC6..0x0AFFC8 */
    r->a[0] = script;
    r->d[5] = val;
    if ((int8_t)val < 0) {                                  /* 0x0AFFCA bmi.b $afffa */
        wr16(m, a4, 0u);                                    /* 0x0AFFFA clr.w (a4) */
        r->a[7] += 4u;                                      /* 0x0AFFFC rts */
        return 0;
    }

    wr32(m, a4 + 0x60u, script);                            /* 0x0AFFCC */
    uint32_t ptr0c = rd32(m, a4 + 0x0Cu);
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, ptr0c) + rd16(m, a4 + 0x18u))); /* 0x0AFFD0..0x0AFFD6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, ptr0c + 4u) + rd16(m, a4 + 0x1Cu))); /* 0x0AFFDA..0x0AFFE2 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x10u));       /* 0x0AFFE6 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));       /* 0x0AFFEA */
    r->a[0] = rd32(m, a4 + 0x64u);                          /* 0x0AFFEE */

    push_long(m, r, 0x000AFFF8u);                           /* 0x0AFFF2 jsr $2ed76.l */
    if (Gl_02ED76(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                          /* 0x0AFFF8 rts */
    return 0;
}
