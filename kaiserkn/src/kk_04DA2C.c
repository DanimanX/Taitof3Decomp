/* ROM 0x04DA2C: step palette-cycle object A2 if active for current stage (A5+0x5EA1), wrapping at 0x0000 terminator and tail-jumping to 0x002D7A to queue palette DMA via Kk_002C70. */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 below return address and find a free slot in A5-0x28C (returns 1 if found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0;
    uint16_t cnt;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A lea.l -$28c(a5),a0 */
    cnt = 0x000Fu;                                                 /* 0x002C9E moveq #$f,d1 */

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], cnt);
            r->a[7] += 4u;                                         /* 0x002CAC rts */
            return 1;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], cnt);
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return 0;
}

int Kk_04DA2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6, a0, d0;
    uint8_t stg;
    uint16_t timer, cnt;

    if (rd8(m, a5 + 0x5796u) != 0u ||                              /* 0x04DA2C..0x04DA30 tst.b $5796(a5) ; bne.b $4da2a */
        (rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04DA32..0x04DA38 btst.b #$0,$13a9(a5) ; bne.b $4da2a */
        r->a[7] += 4u;                                             /* 0x04DA2A rts */
        return 0;
    }

    a6 = rd32(m, a2 - 8u);                                         /* 0x04DA3A movea.l -$8(a2),a6 */
    r->a[6] = a6;
    stg = rd8(m, a5 + 0x5EA1u);                                    /* 0x04DA3E move.b $5ea1(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | stg;
    if ((rd8(m, a6 + 7u) & (uint8_t)(1u << (stg & 7u))) == 0u) {   /* 0x04DA42..0x04DA46 btst d0,$7(a6) ; beq.b $4da2a */
        r->a[7] += 4u;                                             /* 0x04DA2A rts */
        return 0;
    }

    timer = (uint16_t)(rd16(m, a2) - 1u);                          /* 0x04DA48 subq.w #$1,(a2) */
    wr16(m, a2, timer);
    if (timer != 0u) {                                             /* 0x04DA4A bne.b $4da2a */
        r->a[7] += 4u;                                             /* 0x04DA2A rts */
        return 0;
    }

    a0 = rd32(m, a2 + 2u);                                         /* 0x04DA4C movea.l $2(a2),a0 */
    cnt = rd16(m, a0);                                             /* 0x04DA50 move.w (a0)+,(a2) */
    a0 += 2u;
    wr16(m, a2, cnt);
    if (cnt == 0u) {                                               /* 0x04DA52 bne.b $4da5a */
        a0 = a6 + 8u;                                              /* 0x04DA54 lea.l $8(a6),a0 */
        cnt = rd16(m, a0);                                         /* 0x04DA58 move.w (a0)+,(a2) */
        a0 += 2u;
        wr16(m, a2, cnt);
    }

    d0 = (uint32_t)(uint16_t)(((uint16_t)(rd16(m, a6 + 4u) + 1u)) * 2u); /* 0x04DA5A..0x04DA62 */
    d0 += a0;                                                      /* 0x04DA64 add.l a0,d0 */
    wr32(m, a2 + 2u, d0);                                          /* 0x04DA66 move.l d0,$2(a2) */
    d0 = (uint32_t)rd16(m, a6 + 4u);                               /* 0x04DA6A..0x04DA6C moveq #$0,d0 ; move.w $4(a6),d0 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = rd32(m, a6);                                         /* 0x04DA70 movea.l (a6),a1 */

    /* 0x04DA72 jmp $2d7a.w -> 0x002D7A jsr $2c92(pc) */
    push_long(m, r, 0x00002D7Eu);
    if (!sKk_002C92(m, r)) {                                       /* 0x002D7E bne.w $2c8c */
        /* 0x002C8C (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;
        return 0;
    }

    r->a[1] = 0x00002E84u;                                         /* 0x002D82 lea.l $2e84(pc),a1 */
    return Kk_002C70(m, r);                                        /* 0x002D86 bra.w $2c70 */
}
