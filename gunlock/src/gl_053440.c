/* ROM 0x053440: initialize scripted sprite sub-slots 0..8 at A4+0x60 (unless
 * A4+0x42 == 2, which dispatches to 0x053658) and re-arm handler at 0x053476. */
#include "gl_auto.h"

int Gl_053440(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d7;

    /* 0x053440 cmpi.w #$2, $42(a4) ; beq.w $53658 */
    if (rd16(m, a4 + 0x42u) == 2u) {
        return -1; /* 0x053658 (checking if reached) */
    }

    /* 0x05344A move.w #$6a, $46(a4) */
    wr16(m, a4 + 0x46u, 0x006Au);
    /* 0x053450 cmpi.w #$3, $42(a4) ; bne.b $5345e ; move.w #$36, $46(a4) */
    if (rd16(m, a4 + 0x42u) == 3u) {
        wr16(m, a4 + 0x46u, 0x0036u);
    }

    /* 0x05345E move.l #$53476, $4(a4) */
    wr32(m, a4 + 4u, 0x00053476u);

    /* 0x053466 moveq #$8, d7 ; lea.l $60(a4), a3 */
    d7 = 8u;
    a3 = a4 + 0x60u;
    for (;;) {
        wr16(m, a3, 0u);                        /* 0x05346C clr.w (a3) */
        a3 += 0x1Cu;                            /* 0x05346E lea.l $1c(a3), a3 */
        d7 = (uint16_t)(d7 - 1u);               /* 0x053472 dbra d7, $5346c */
        if (d7 == 0xFFFFu)
            break;
    }

    /* 0x053476 tst.w -$5ce2(a5) ; bmi.b $534a0 */
    if ((int16_t)rd16(m, a5 - 0x5CE2u) < 0) {
        wr16(m, a4, 0u);                        /* 0x0534A0 clr.w (a4) */
        r->a[3] = a3;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->a[7] += 4u;                          /* 0x0534A2 rts */
        return 0;
    }

    /* 0x05347C lea.l $60(a4), a3 ; moveq #$8, d7 */
    a3 = a4 + 0x60u;
    d7 = 8u;
    r->a[3] = a3;
    r->d[7] = (uint32_t)d7;
    for (;;) {
        if (rd16(m, r->a[3]) != 0u) {           /* 0x053482 tst.w (a3) ; beq.b $53496 */
            if (rd16(m, a4 + 0x42u) == 0u) {    /* 0x053486 tst.w $42(a4) ; bne.b $53492 */
                push_long(m, r, 0x00053490u);   /* 0x05348C jsr $534a4(pc) */
                if (Gl_0534A4(m, r) < 0)
                    return -1;
            } else {
                push_long(m, r, 0x00053496u);   /* 0x053492 jsr $5359c(pc) */
                if (Gl_05359C(m, r) < 0)
                    return -1;
            }
        }
        r->a[3] += 0x1Cu;                       /* 0x053496 lea.l $1c(a3), a3 */
        d7 = (uint16_t)((r->d[7] & 0xFFFFu) - 1u); /* 0x05349A dbra d7, $53482 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)
            break;
    }

    r->a[7] += 4u;                              /* 0x05349E rts */
    return 0;
}
