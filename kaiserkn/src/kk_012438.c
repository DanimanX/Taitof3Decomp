/* ROM 0x012438: thunk to the crouch/jump decision state at 0x005768; leaves through jmp ($78(A2)). */
#include "kk_auto.h"

/* jsr $66de yields at 0x006906 (move.w #1,-(a7) ; jsr $a86), ending the segment there;
 * SP still at the callee level tells the yield apart from a failing sub-call. */
#define CALL(fn, ret) do { uint32_t sp_ = r->a[7]; push_long(m, r, (ret)); \
    if (fn(m, r) < 0) { if (fn != Kk_0066DE || r->a[7] != sp_ - 4u) return -1; \
        push_word(m, r, 1u); push_long(m, r, 0x0000690Au); r->pc = 0x000A86u; return 0; } } while (0)

static int s_exit(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[2] + 0x78u);                 /* movea.l $78(a2),a0 ; jmp (a0) */
    r->pc = r->a[0];
    return 0;
}

static void s_clr_vel(const f3mem_t *m, uint32_t a2)
{
    wr32(m, a2 + 0x34u, 0u);
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
}

int Kk_012438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    int decide = 0;

    /* 0x012438 jmp $5768.w */
    if (r->pc == 0x005768u) goto L_005768;
L_005768:
    if (rd8(m, a2) & 0x08u)                             /* 0x005768 */
        return (r->pc = 0x005A1Au, Kk_005A1A(m, r));
    if (!(rd8(m, a5 + 0x3161u) & 0x20u)) {              /* 0x005772 */
        uint8_t b = (uint8_t)(~rd8(m, a2 + 0x67u) & 0x0Fu); /* 0x00577C..0x005782 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 2u)                                    /* 0x005786 */
            decide = (rd8(m, a2 + 0x0Cu) & 0x01u) ? (b & 0x04u) != 0u  /* 0x00578C */
                                                  : (b & 0x08u) != 0u; /* 0x00579C */
    }

    if (decide) {
        if (rd8(m, a2) & 0x10u) {                       /* 0x0057A2 */
            if (rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u)    /* 0x0057AA */
                return (r->pc = 0x005FA4u, Kk_005FA4(m, r));
            CALL(Kk_00774E, 0x000057BCu);
            if ((int16_t)r->d[0] <= 0x00C0)             /* 0x0057BC */
                return (r->pc = 0x005FA4u, Kk_005FA4(m, r));
            return (r->pc = 0x006016u, Kk_006016(m, r));
        }
        CALL(Kk_00774E, 0x000057CCu);                   /* 0x0057C8 */
        if ((int16_t)r->d[0] <= 0x00C0)
            return (r->pc = 0x005FA4u, Kk_005FA4(m, r));
        CALL(Kk_007722, 0x000057DAu);                   /* 0x0057D6 */
        if ((int16_t)r->d[0] <= 0x00C0 &&
            (rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u))      /* 0x0057E0 */
            return (r->pc = 0x005FA4u, Kk_005FA4(m, r));
    } else if (rd8(m, a2) & 0x10u) {                    /* 0x0057F0 */
        return (r->pc = 0x006016u, Kk_006016(m, r));
    }

    wr16(m, a2 + 0x5Au, 0x0003u);                       /* 0x0057FC */
    CALL(Kk_0066D0, 0x00005806u);
    s_clr_vel(m, a2);                                   /* 0x005806 */
    wr16(m, a2 + 0x96u, 0u);
    wr16(m, a2 + 0x98u, 0u);
    wr16(m, a2 + 0x9Cu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0xA4u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);                       /* 0x00582E */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Au));
    CALL(Kk_0066DE, 0x00005844u);                       /* 0x005840 */
    wr16(m, a2 + 0x9Au, rd16(m, a2 + 0x62u));
    CALL(Kk_00765C, 0x0000584Eu);                       /* 0x00584A */
    return s_exit(m, r);
}
