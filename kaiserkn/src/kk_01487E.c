/* ROM 0x01487E: restore saved D0, play sound 0xAE via Kk_007C16, update fighter A2 offset/hitbox via Kk_0075F8, and save D6/A1/A3 before Kk_0066DE. */
#include "kk_auto.h"

int Kk_01487E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01487E movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x014882 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x014886 move.w #$ae,d0 */
    push_long(m, r, 0x00014890u);                                  /* 0x01488A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014890 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    /* 0x014894 bra.w $1491e */
    d0w = rd16(m, r->a[4]);                                        /* 0x01491E move.w $0(a4),d0 */
    if (d0w == rd16(m, a2 + 0x62u)) {                              /* 0x014922..0x014926 cmp.w $62(a2),d0 ; bne.b $1492c */
        a1 += 0x0Cu;                                               /* 0x014928 lea.l $c(a1),a1 */
        r->a[1] = a1;
    }
    r->a[0] = rd32(m, a2 + 0xAAu);                                 /* 0x01492C movea.l $aa(a2),a0 */

    d0w = rd16(m, a5 + 0x615Eu);                                   /* 0x014930 move.w $615e(a5),d0 */
    d0w = (uint16_t)(d0w + 0x00A0u);                               /* 0x014934 addi.w #$a0,d0 */
    d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                      /* 0x014938 sub.w $4(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if ((int16_t)d0w > 0x0040) {                                   /* 0x01493C..0x014940 cmpi.w #$40,d0 ; bgt.b $14952 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x014952..0x014958 btst.b #$0,$c(a2) ; bne.b $14962 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x014962 move.w $a(a1),$1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x08u));              /* 0x01495A move.w $8(a1),$1c(a2) */
        }
    } else if ((int16_t)d0w < -0x0040) {                           /* 0x014942..0x014946 cmpi.w #$ffc0,d0 ; bge.b $14968 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x014948..0x01494E btst.b #$0,$c(a2) ; bne.b $1495a */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x08u));              /* 0x01495A move.w $8(a1),$1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x014962 move.w $a(a1),$1c(a2) */
        }
    }

    push_long(m, r, 0x0001496Cu);                                  /* 0x014968 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)(r->d[7] & 0xFFFFu) != 0u) {                     /* 0x01496C..0x01496E tst.w d7 ; beq.b $14976 */
        wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                  /* 0x014970 move.w $bc(a2),$1c(a2) */
    }

    push_long(m, r, r->a[3]);                                      /* 0x014976 movem.l d6/a1/a3,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    { r->pc = 0x01497Au; return 0; }                                                      /* 0x01497A jsr $66de.w (exit before frame-wait coroutine) */
}
