/* ROM 0x027994: Floating/falling particle effect task (16 slots on stack frame) yielding each frame via 0x000A86 and exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_027994(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4, a6;
    uint16_t d0w, d6w, d7w;

    switch (r->pc) {
    case 0x027994u: goto L_027994;
    case 0x0279DEu: goto L_0279DE;
    case 0x027A1Au: goto L_027A1A;
    case 0x027A5Eu: goto L_027A5E;
    default: return -1;
    }

L_027994:
    push_long(m, r, r->a[6]);                                      /* 0x027994 link.w a6,#$fef0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x110u;
    a6 = r->a[6];
    d7w = 7u;                                                      /* 0x027998 moveq #$7,d7 */
    r->d[7] = 7u;
    a4 = a6 - 0x100u;                                              /* 0x02799A lea.l -$100(a6),a4 */
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x02799E moveq #$ff,d0 */
    d0w = 0xFFFFu;
    for (;;) {
        wr16(m, a4, d0w);                                          /* 0x0279A0 move.w d0,(a4) */
        wr16(m, a4 + 0x0Cu, 0x14BFu);                              /* 0x0279A2 move.w #$14bf,$c(a4) */
        a4 += 0x10u;                                               /* 0x0279A8 lea.l $10(a4),a4 */
        wr16(m, a4, d0w);                                          /* 0x0279AC move.w d0,(a4) */
        wr16(m, a4 + 0x0Cu, 0x14C0u);                              /* 0x0279AE move.w #$14c0,$c(a4) */
        a4 += 0x10u;                                               /* 0x0279B4 lea.l $10(a4),a4 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x0279B8 dbra d7,$279a0 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    r->a[4] = a4;
    wr32(m, a6 - 0x108u, 0x009C0000u);                             /* 0x0279BC move.l #$9c0000,-$108(a6) */
    wr32(m, a6 - 0x104u, 0u);                                      /* 0x0279C4 clr.l -$104(a6) */
    wr16(m, a6 - 0x10Eu, 0u);                                      /* 0x0279C8 clr.w -$10e(a6) */
    wr16(m, a6 - 0x110u, 7u);                                      /* 0x0279CC move.w #$7,-$110(a6) */

L_0279D2:
    push_long(m, r, 0x000279D6u);                                  /* 0x0279D2 jsr $27aba(pc) */
    if (Kk_027ABA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x0279D6 move.w #$1,-(a7) */
    push_long(m, r, 0x000279DEu);                                  /* 0x0279DA jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0279DE:
    r->a[7] += 2u;                                                 /* 0x0279DE addq.l #$2,a7 */
    a6 = r->a[6];
    {
        uint16_t v = (uint16_t)(rd16(m, a6 - 0x110u) - 1u);        /* 0x0279E0 subq.w #$1,-$110(a6) */
        wr16(m, a6 - 0x110u, v);
        if ((int16_t)v >= 0) {                                     /* 0x0279E4 bpl.b $279d2 */
            goto L_0279D2;
        }
    }
    wr32(m, a6 - 0x10Cu, 0x1C2D3E4Fu);                             /* 0x0279E6 move.l #$1c2d3e4f,-$10c(a6) */
    wr16(m, a6 - 0x110u, 0x007Fu);                                 /* 0x0279EE move.w #$7f,-$110(a6) */

L_0279F4:
    a6 = r->a[6];
    d7w = 0x000Fu;                                                 /* 0x0279F4 moveq #$f,d7 */
    r->d[7] = 0x000Fu;
    a4 = a6 - 0x100u;                                              /* 0x0279F6 lea.l -$100(a6),a4 */
    for (;;) {
        r->a[4] = a4;
        push_long(m, r, 0x000279FEu);                              /* 0x0279FA jsr $27afe(pc) */
        if (Kk_027AFE(m, r) < 0) {
            return -1;
        }
        a4 = r->a[4] + 0x10u;                                      /* 0x0279FE lea.l $10(a4),a4 */
        r->a[4] = a4;
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x027A02 dbra d7,$279fa */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    a6 = r->a[6];
    wr32(m, a6 - 0x104u, rd32(m, a6 - 0x104u) + 0x20u);            /* 0x027A06 addi.l #$20,-$104(a6) */
    push_long(m, r, 0x00027A12u);                                  /* 0x027A0E jsr $27aba(pc) */
    if (Kk_027ABA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x027A12 move.w #$1,-(a7) */
    push_long(m, r, 0x00027A1Au);                                  /* 0x027A16 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027A1A:
    r->a[7] += 2u;                                                 /* 0x027A1A addq.l #$2,a7 */
    a6 = r->a[6];
    d0w = (uint16_t)(rd16(m, a6 - 0x110u) & 7u);                   /* 0x027A1C..0x027A20 move.w -$110(a6),d0 ; andi.w #$7,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x027A24 bne.b $27a2a */
        push_long(m, r, 0x00027A2Au);                              /* 0x027A26 jsr $27a74(pc) */
        if (Kk_027A74(m, r) < 0) {
            return -1;
        }
        a6 = r->a[6];
    }
    {
        uint16_t v = (uint16_t)(rd16(m, a6 - 0x110u) - 1u);        /* 0x027A2A subq.w #$1,-$110(a6) */
        wr16(m, a6 - 0x110u, v);
        if ((int16_t)v >= 0) {                                     /* 0x027A2E bpl.b $279f4 */
            goto L_0279F4;
        }
    }

L_027A30:
    /* 0x027A30..0x027A70 (no capture reaches it yet, not counted) */
    a6 = r->a[6];
    d7w = 0x000Fu;
    d6w = d7w;
    r->d[7] = 0x000Fu;
    r->d[6] = set_word(r->d[6], d6w);
    a4 = a6 - 0x100u;
    for (;;) {
        r->a[4] = a4;
        push_long(m, r, 0x00027A3Cu);
        if (Kk_027AFE(m, r) < 0) {
            return -1;
        }
        a4 = r->a[4];
        if ((int16_t)rd16(m, a4) < 0) {
            d6w = (uint16_t)((uint16_t)r->d[6] - 1u);
            r->d[6] = set_word(r->d[6], d6w);
        }
        a4 += 0x10u;
        r->a[4] = a4;
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    a6 = r->a[6];
    wr32(m, a6 - 0x104u, rd32(m, a6 - 0x104u) + 0x180u);
    push_long(m, r, 0x00027A56u);
    if (Kk_027ABA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);
    push_long(m, r, 0x00027A5Eu);
    r->pc = 0x000A86u;
    return 0;

L_027A5E:
    /* 0x027A5E..0x027A70 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;
    a6 = r->a[6];
    wr16(m, a6 - 0x110u, (uint16_t)(rd16(m, a6 - 0x110u) - 1u));
    if ((int16_t)r->d[6] >= 0) {
        goto L_027A30;
    }
    if ((int16_t)rd16(m, a6 - 0x108u) <= 0x00F0) {
        goto L_027A30;
    }
    push_long(m, r, 0x00027A74u);
    r->a[6] = rd32(m, 0x0040E162u);
    wr16(m, r->a[6] - 2u, 0u);
    r->pc = 0x000A92u;
    return 0;
}
