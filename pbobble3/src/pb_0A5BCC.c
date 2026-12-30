/* ROM 0x0A5BCC: step 13 transition entries at 0x41CDF0 via Pb_0B4E1C until Y < 0x80, snapping to 0x0A5C48 targets and returning 1 in D0.w when all 13 finish. */
#include "pb_auto.h"

int Pb_0A5BCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CDF0u;                      /* 0x0A5BCC lea.l $41cdf0.l, a0 */
    uint32_t a1 = 0x000A5C48u;                      /* 0x0A5BD2 lea.l $a5c48.l, a1 */
    uint16_t d0w = 0x000Cu;                         /* 0x0A5BD8 move.w #$c, d0 */
    uint8_t done_cnt;
    int rc;

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0A5BDC clr.b $41f7ca.l */

    for (;;) {
        uint8_t delay;

        r->a[7] -= 12u;                             /* 0x0A5BE2 movem.l d0/a0-a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, a0);
        wr32(m, r->a[7] + 8u, a1);

        delay = rd8(m, a0 + 1u);                    /* 0x0A5BE6 tst.b $1(a0) */
        if (delay != 0u) {                          /* 0x0A5BEA beq.b $a5bf4 */
            wr8(m, a0 + 1u, (uint8_t)(delay - 1u)); /* 0x0A5BEC subi.b #$1, $1(a0) */
        } else {
            wr8(m, a0, 1u);                         /* 0x0A5BF4 move.b #$1, (a0) */
            if (rd16(m, a0 + 0x0Eu) == 0x0080u) {   /* 0x0A5BF8..0x0A5BFE cmpi.w #$80, $e(a0) ; beq.b $a5c0e */
                wr16(m, a0 + 0x0Cu, rd16(m, a1));   /* 0x0A5C0E move.w (a1), $c(a0) */
                wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u)); /* 0x0A5C12 move.w $2(a1), $e(a0) */
                wr8(m, 0x0041F7CAu, (uint8_t)(rd8(m, 0x0041F7CAu) + 1u)); /* 0x0A5C18 addi.b #$1, $41f7ca.l */
            } else {
                push_long(m, r, 0x000A5C06u);       /* 0x0A5C00 jsr $b4e1c.l */
                if ((rc = Pb_0B4E1C(m, r)) < 0) {
                    return rc;
                }
                if (rd16(m, a0 + 0x0Eu) < 0x0080u) { /* 0x0A5C06..0x0A5C0C cmpi.w #$80, $e(a0) ; bcc.b $a5c20 */
                    wr16(m, a0 + 0x0Cu, rd16(m, a1)); /* 0x0A5C0E move.w (a1), $c(a0) */
                    wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u)); /* 0x0A5C12 move.w $2(a1), $e(a0) */
                    wr8(m, 0x0041F7CAu, (uint8_t)(rd8(m, 0x0041F7CAu) + 1u)); /* 0x0A5C18 addi.b #$1, $41f7ca.l */
                }
            }
        }

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A5C20 movem.l (a7)+, d0/a0-a1 */
        a0 = rd32(m, r->a[7] + 4u);
        a1 = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        a0 += 0x10u;                                /* 0x0A5C24 adda.l #$10, a0 */
        a1 += 4u;                                   /* 0x0A5C2A adda.l #$4, a1 */
        r->a[0] = a0;
        r->a[1] = a1;

        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x0A5C30 dbra d0, $a5be2 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    done_cnt = rd8(m, 0x0041F7CAu);                 /* 0x0A5C34..0x0A5C3C cmpi.b #$d, $41f7ca.l ; bcs.b $a5c44 */
    if (done_cnt >= 0x0Du) {
        r->d[0] = set_word(r->d[0], 1u);            /* 0x0A5C3E move.w #$1, d0 */
    } else {
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0A5C44 clr.w d0 */
    }

    r->a[7] += 4u;                                  /* 0x0A5C42/0x0A5C46 rts */
    return 0;
}
