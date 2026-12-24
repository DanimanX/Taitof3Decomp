/* ROM 0x01AE8A: start fighter throw/attack state 0x4B, initialize pair A2/A3, update sprite entry via 0x0075F8, and advance animation via 0x0066DE (yields at 0x000A86). */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, next);
    return routine(m, r);
}

int Kk_01AE8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t flags;

    if (r->pc == 0x01AF26u) goto L_01AF26;
    if (r->pc != 0x0001AE8Au) {
        return -1;
    }

    flags = rd16(m, a2 + 0x0Cu);                                   /* 0x01AE8A move.w $c(a2), $c(a3) */
    wr16(m, a3 + 0x0Cu, flags);
    wr16(m, a2 + 0x0Cu, (uint16_t)(flags ^ 0x0100u));              /* 0x01AE90 eori.w #$100, $c(a2) */
    wr16(m, a3 + 0x1Au, 0x0028u);                                  /* 0x01AE96 move.w #$28, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Bu);                                  /* 0x01AE9C move.w #$4b, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0x0000u);                                  /* 0x01AEA2 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01AEA6 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x01AEAC move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0x0010u);                                  /* 0x01AEB2 move.w #$10, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0010u);                                  /* 0x01AEB8 move.w #$10, $b2(a2) */
    wr16(m, a3 + 0x1Eu, 0x0000u);                                  /* 0x01AEBE clr.w $1e(a3) */
    push_long(m, r, 0x00000000u);                                  /* 0x01AEC2 move.l #$0, -(a7) */
    wr32(m, a2 + 0xB8u, 0x00000000u);                              /* 0x01AEC8 clr.l $b8(a2) */

    /* 0x01AECC bra.b $1af26 */
L_01AF26:
    if (call(m, r, 0x0001AF2Au, Kk_0066D0) < 0) {                  /* 0x01AF26 jsr $66d0.w */
        return -1;
    }
    push_long(m, r, r->d[0]);                                          /* 0x01AF2A..0x01AF2D movem.l d0, -(a7) (after the table the linear listing is out of step) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x01AF2E move.w $14(a3), d0 */
    if (call(m, r, 0x0001AF38u, Kk_007C2E) < 0) {                  /* 0x01AF32 jsr $7c2e.l */
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01AF38 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a3 + 0x00u, (uint8_t)(rd8(m, a3 + 0x00u) | 0x04u));     /* 0x01AF3C bset.b #$2, $0(a3) */
    wr8(m, a3 + 0x00u, (uint8_t)(rd8(m, a3 + 0x00u) | 0x01u));     /* 0x01AF42 bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));     /* 0x01AF48 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x01u));    /* 0x01AF4E bclr.b #$0, $3(a2) */
    wr32(m, a3 + 0x04u, rd32(m, a2 + 0x04u));                      /* 0x01AF54 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01AF5A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01AF5E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01AF62 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01AF66 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01AF6A clr.w $62(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x01AF6E move.w #$30, $a8(a2) */
    r->d[5] = 0u;                                                  /* 0x01AF74 moveq #$0, d5 */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x01AF76 clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x01AF7A moveq #$0, d7 */

    r->pc = 0x01AF7Cu;
    return Kk_01B076(m, r);
}
