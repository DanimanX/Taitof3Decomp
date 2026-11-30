/* ROM 0x01B7D2: once the round has run 0xB4 frames (A5+0x1E4) and every
 * live enemy (A5-0x3EB8, 16 x 0x80) that is not held (bit 0 of +0xF), not
 * hit (+0x3E) and not delayed (+0x58) stands on its floor (+0x5A == y),
 * start their scripts with 0x01B816. */
#include "bb_auto.h"

/* ROM 0x01B816: every live, unhit, undelayed enemy runs its script entry
 * +0x54 through 0x01BE54. d0-d1/a6 are saved and restored. */
static int h_01B816(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = r->a[5] - 0x3EB8u;
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->a[6];
    int i;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, sv6); /* 0x01B816 movem.l */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {              /* 0x01B81E move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if ((rd8(m, a6) & 0x80u) && rd16(m, a6 + 0x3Eu) == 0u && rd16(m, a6 + 0x58u) == 0u) { /* 0x01B822-0x01B830 */
            r->a[6] = a6;
            r->a[7] -= 4u; wr32(m, r->a[7], a6); /* 0x01B836 pea (a6) */
            r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 0x54u)); /* 0x01B838 */
            push_long(m, r, 0x0001B842u);      /* 0x01B83C jsr 0x01BE54 */
            if (Bb_01BE54(m, r) < 0)
                return -1;
            r->a[7] += 6u;                     /* 0x01B842 */
        }
        a6 += 0x80u;                           /* 0x01B846 */
    }
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = sv6; /* 0x01B84E movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01B852 rts */
    return 0;
}

int Bb_01B7D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = a5 - 0x3EB8u;
    int i;

    if ((uint16_t)(rd16(m, a5 + 0x1E4u) - 0xB4u) & 0x8000u) /* 0x01B7D2 cmpi.w #$b4 ; bmi */
        goto out;
    for (i = 0x0F; i >= 0; i--) {              /* 0x01B7DE move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        r->a[6] = a6;
        if ((rd8(m, a6) & 0x80u) && !(rd8(m, a6 + 0x0Fu) & 1u) &&
            rd16(m, a6 + 0x3Eu) == 0u && rd16(m, a6 + 0x58u) == 0u) { /* 0x01B7E2-0x01B7F8 */
            uint16_t d0 = rd16(m, a6 + 0x5Au); /* 0x01B7FE */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 != rd16(m, a6 + 0x0Au))     /* 0x01B802 ; bne rts */
                goto out;
        }
        a6 += 0x80u;                           /* 0x01B808 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[6] = a6;
    push_long(m, r, 0x0001B814u);              /* 0x01B810 bsr.w 0x01B816 */
    if (h_01B816(m, r) < 0)
        return -1;
out:
    r->a[7] += 4u;                             /* 0x01B814 rts */
    return 0;
}
