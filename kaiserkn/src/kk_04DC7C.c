/* ROM 0x04DC7C: advance stage object (A2) script cursor when A5+0x5EA0 is non-zero; skip sentinel 1 or tail-jump to the new handler (A0).
 * Returns 0 after its rts, 1 when it went to the new handler: the return address was dropped, the caller must return too. */
#include "kk_auto.h"

int Kk_04DC7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d0w;
    uint32_t a0, a1;

    if (rd8(m, a5 + 0x5EA0u) == 0u) {                              /* 0x04DC7C..0x04DC80 tst.b $5ea0(a5) ; beq.b $4dc7a */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                             /* 0x04DC7A rts */
        return 0;
    }

    d0w = rd16(m, a2 + 2u);                                        /* 0x04DC82 move.w $2(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w);          /* 0x04DC86..0x04DC88 movea.l a6, a0 ; adda.w d0, a0 */
    a1 = rd32(m, a0);                                              /* 0x04DC8A movea.l (a0), a1 */
    r->a[0] = a0;
    r->a[1] = a1;
    if (a1 == 1u) {                                                /* 0x04DC8C..0x04DC92 cmpa.l #1, a1 ; beq.b $4dca4 */
        wr16(m, a2 + 2u, (uint16_t)(d0w + 4u));                    /* 0x04DCA4 addq.w #4, $2(a2) */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                             /* 0x04DCA8 rts */
        return 0;
    }

    r->a[7] += 4u;                                                 /* 0x04DC94 addq.l #$4, a7 (drops the return address) */
    r->a[4] = a0;                                                  /* 0x04DC96 movea.l a0, a4 */
    r->a[0] = a0 + 4u;                                             /* 0x04DC98 addq.l #$4, a0 */
    wr16(m, a2, d0w);                                              /* 0x04DC9A move.w d0, (a2) */
    d0w = (uint16_t)(d0w + 4u);                                    /* 0x04DC9C addq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 2u, d0w);                                         /* 0x04DC9E move.w d0, $2(a2) */
    r->pc = a1;                                                    /* 0x04DCA2 jmp (a1) */
    if (a1 == 0x0004DCAAu) return Kk_04DCAA(m, r) < 0 ? -1 : 1;
    if (a1 == 0x0004DEACu) return Kk_04DEAC(m, r) < 0 ? -1 : 1;
    return 1;                                                      /* another handler: the dispatcher goes on at r->pc */
}
