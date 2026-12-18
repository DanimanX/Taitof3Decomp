/* ROM 0x01EE8A: initialize fighter state 0x4F on A2 (sounds 0xB5/0x69 via Kk_007C16, anim via Kk_0066D0, facing via Kk_0076F0), run Kk_0066DE until A2+0x5E != 0, clear A2+0x5C, and tail-jump via ($78,A2). */
#include "kk_auto.h"

int Kk_01EE8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int rc;

    wr16(m, a2 + 0x5Au, 0x004Fu);                                  /* 0x01EE8A move.w #$4f,$5a(a2) */

    push_long(m, r, r->d[0]);                                      /* 0x01EE90 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B5u);                          /* 0x01EE94 move.w #$b5,d0 */
    push_long(m, r, 0x0001EE9Eu);                                  /* 0x01EE98 jsr $7c16.l */
    rc = Kk_007C16(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01EE9E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01EEA2 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0069u);                          /* 0x01EEA6 move.w #$69,d0 */
    push_long(m, r, 0x0001EEB0u);                                  /* 0x01EEAA jsr $7c16.l */
    rc = Kk_007C16(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01EEB0 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0001EEB8u);                                  /* 0x01EEB4 jsr $66d0.w */
    rc = Kk_0066D0(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x0001EEBCu);                                  /* 0x01EEB8 jsr $76f0.w */
    rc = Kk_0076F0(m, r);
    if (rc < 0) {
        return rc;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01EEBC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01EEC0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01EEC4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01EEC8 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01EECC clr.w $54(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x01EED0 clr.w $9a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01EED4 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x01EED8 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x01EEDC clr.w $5e(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01EEE0 move.w #$b,$10(a2) */

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x01EEE6..0x01EEEA tst.w $5e(a2) ; bne.b $1eef2 */
        push_long(m, r, 0x0001EEF0u);                              /* 0x01EEEC jsr $66de.w */
        rc = Kk_0066DE(m, r);
        if (rc < 0) {
            return rc;
        }
    }

    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x01EEF2 clr.w $5c(a2) */
    return 0;                                                      /* 0x01EEF6 jmp ([$78,a2]) (stack untouched) */
}
