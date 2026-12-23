/* ROM 0x016270: initialize throw state 0x5A on attacker A2 / victim A3 with script 0x162B2 and tail-jump to 0x005D7A. */
#include "kk_auto.h"

/* ROM 0x005D7A: initialize throw sequence on A2/A3, stop victim sound via Kk_007C2E, and exit via jmp ($78(A2)) when A2+0x5E != 0. */
static int sKk_005D7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    push_long(m, r, 0x00005D7Eu);                                  /* 0x005D7A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x005D7E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x005D82 move.w $14(a3), d0 */
    push_long(m, r, 0x00005D8Cu);                                  /* 0x005D86 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x005D8C movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a3, (uint8_t)(rd8(m, a3) | 0x04u));                     /* 0x005D90 bset.b #$2, $0(a3) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));           /* 0x005D96 bset.b #$2, $2(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));          /* 0x005D9C bclr.b #$0, $3(a2) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x005DA2 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005DA8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005DAC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005DB0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005DB4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005DB8 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x005DBC clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x005DC0 moveq #$0, d7 */

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x005DC2..0x005DC6 tst.w $5e(a2) ; beq.b $5ddc */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x005DC8 bclr.b #$0, $3(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005DCE clr.w $5e(a2) */
        push_long(m, r, 0x00005DD6u);                              /* 0x005DD2 jsr $76f6(pc) */
        if (Kk_0076F6(m, r) < 0) {
            return -1;
        }
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005DD6 movea.l $78(a2), a0 */
        { r->pc = r->a[0]; return 0; }                                                  /* 0x005DDA jmp (a0) (stack untouched) */
    }

    r->pc = 0x005DC2u;                                             /* nothing changed since: the loop head of 0x005D7A */
    return Kk_005D7A(m, r);
}

int Kk_016270(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x08u));           /* 0x016270 bset.b #$3, $3(a2) */
    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x016276 move.w $c(a2), $c(a3) */
    wr16(m, a3 + 0x0Cu, (uint16_t)(rd16(m, a3 + 0x0Cu) ^ 0x0100u));/* 0x01627C eori.w #$100, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0023u);                                  /* 0x016282 move.w #$23, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x005Au);                                  /* 0x016288 move.w #$5a, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x01628E clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x016292 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x016298 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                       /* 0x01629E clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                       /* 0x0162A2 clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x000162B2u);                              /* 0x0162A6 move.l #$162b2, $b8(a2) */
    return sKk_005D7A(m, r);                                       /* 0x0162AE jmp $5d7a.w */
}
