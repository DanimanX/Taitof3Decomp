/* ROM 0x0302F8: walk eight 0x1C0-byte sprite slots starting at A0 and, for
 * each live slot (word at +0x30 non-zero) whose owner pointer (+0x34) is
 * 0x40C5FC, copy D0-D2 into +0x3C..+0x45 and stamp a "culled/dirty" flag pair
 * into D4 (clamped 0x3fff position + 0x4000/0x8000 half-screen bit). D3 counts
 * the eight slots down to 0xFFFF, A0 ends past the last slot. */
#include "gl_auto.h"

int Gl_0302F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d3 = 7u;                              /* 0x0302F8 moveq #$7,d3 */

    r->d[3] = d3;  /* moveq sets the whole long */

    for (;;) {
        /* 0x0302FA tst.w $30(a0) ; 0x0302FE beq */
        if (rd16(m, a0 + 0x30u) != 0u
            /* 0x030300 cmpi.l #$40c5fc,$34(a0) ; 0x030308 bne */
            && rd32(m, a0 + 0x34u) == 0x40C5FCu) {
            wr32(m, a0 + 0x3Cu, r->d[0]);          /* 0x03030A movem.l d0-d2,$3c(a0) */
            wr32(m, a0 + 0x40u, r->d[1]);
            wr32(m, a0 + 0x44u, r->d[2]);

            /* 0x030310 tst.w $1a(a0) ; 0x030314 bmi */
            if ((rd16(m, a0 + 0x1Au) & 0x8000u) == 0u) {
                uint16_t w = (uint16_t)((uint16_t)r->d[4] & 0x3FFFu); /* 0x030316..0x030318 */
                uint16_t v;

                w = (uint16_t)(w + 0x10u);                    /* 0x03031C addi.w #$10 */
                if (w > 0x3FFFu)                              /* 0x030320 cmpi.w #$3fff ; bls */
                    w = 0x3FFFu;                              /* 0x030326 move.w #$3fff */
                push_word(m, r, w);                           /* the pushed word */
                v = (uint16_t)(((uint16_t)r->d[4] & 0xC000u) | w); /* 0x03032A andi.w #$c000 ; 0x03032E or.w */
                r->a[7] += 2u;                                /* 0x03032E (a7)+ */
                if (a0 < 0x40D400u)                           /* 0x030330 cmpa.l #$40d400 ; bcc */
                    v = (uint16_t)(v | 0x4000u);              /* 0x030338 ori.w #$4000 */
                else
                    v = (uint16_t)(v | 0x8000u);              /* 0x03033E ori.w #$8000 */
                r->d[4] = set_word(r->d[4], v);
            }
        }

        a0 += 0x1C0u;                                  /* 0x030342 lea.l $1c0(a0),a0 */
        d3 = (uint16_t)(d3 - 1u);                      /* 0x030346 dbra d3 */
        r->d[3] = set_word(r->d[3], d3);
        if (d3 == 0xFFFFu)
            break;
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x03034A rts */
    return 0;
}
