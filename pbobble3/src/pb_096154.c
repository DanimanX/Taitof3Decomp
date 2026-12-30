/* ROM 0x096154: blink "WAIT" message for the active player when credits exist and joinable flag is set. */
#include "pb_auto.h"

int Pb_096154(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t cnt;
    int rc;

    r->a[7] -= 16u;                             /* 0x096154 movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    if (rd8(m, a5 - 0x0696u) != 0u &&           /* 0x096158..0x09615C tst.b -$696(a5) ; beq.b $9619e */
        rd16(m, a5 - 0x2420u) != 0u &&          /* 0x09615E..0x096162 tst.w -$2420(a5) ; beq.b $9619e */
        rd8(m, a5 - 0x0691u) != 0u) {           /* 0x096164..0x096168 tst.b -$691(a5) ; beq.b $9619e */
        d0 = (uint32_t)rd8(m, 0x0041F85Eu);     /* 0x09616A..0x09616C moveq #$0, d0 ; move.b $41f85e.l, d0 */
        r->d[0] = d0;
        if ((uint8_t)d0 != 3u) {                /* 0x096172..0x096176 cmpi.b #$3, d0 ; beq.b $9619e */
            cnt = (uint16_t)(rd16(m, a5 + 0x3062u) + 1u); /* 0x096178 addq.w #$1, $3062(a5) */
            wr16(m, a5 + 0x3062u, cnt);
            if ((rd8(m, a5 + 0x3063u) & 0x20u) == 0u) { /* 0x09617C..0x096182 btst.b #$5, $3063(a5) ; bne.b $9619e */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x096184 subq.w #$1, d0 */
                d0 = set_word(d0, rd16(m, 0x000961A4u + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x096186 move.w $961a4(pc, d0.w*2), d0 */
                r->d[0] = d0;
                r->d[1] = 0u;                   /* 0x09618E moveq #$0, d1 */
                r->d[2] = set_word(r->d[2], 0x0127u); /* 0x096190 move.w #$127, d2 */
                r->a[0] = 0x000961A8u;          /* 0x096194 lea.l $961a8(pc), a0 */
                push_long(m, r, 0x0009619Eu);   /* 0x096198 jsr $8a8a8.l */
                rc = Pb_08A8A8(m, r);
                if (rc < 0) {
                    return rc;
                }
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x09619E movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                              /* 0x0961A2 rts */
    return 0;
}
