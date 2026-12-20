/* ROM 0x01ECF0: initialize fighter action 0x4A (zero velocity/counters, load script via 0x0066D0), yield via 0x0066DE until A4+6 is nonzero, play SFX 0x68, set X velocity from 0x01ECD4[1] and frame count from 0x01ECE0[1], then exit to 0x005A74/0x005D4A or yield via 0x0066DE. */
#include "kk_auto.h"

int Kk_01ECF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4;
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t d7w;

    r->d[7] = 1u;                                                  /* 0x01ECF0 moveq #$1, d7 */
    wr16(m, a2 + 0x5Au, 0x004Au);                                  /* 0x01ECF2 move.w #$4a, $5a(a2) */
    push_long(m, r, 0x0001ED06u);                                  /* 0x01ED02 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01ED06 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01ED0A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01ED0E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01ED12 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01ED16 clr.w $54(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x01ED1A clr.w $9a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01ED1E clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                  /* 0x01ED22 move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01ED28 move.w #$b, $10(a2) */
    push_long(m, r, 0x0001ED32u);                                  /* 0x01ED2E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    a4 = r->a[4];
    if (rd8(m, a4 + 6u) == 0u) {                                   /* 0x01ED32..0x01ED36 tst.b $6(a4) ; bne.b $1ed3c */
        push_long(m, r, 0x0001ED3Au);                              /* 0x01ED38 bsr.b $1edaa -> 0x01EDAA jmp $66de.w */
        r->pc = 0x000066DEu;
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01ED3C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0068u);                          /* 0x01ED40 move.w #$68, d0 */
    push_long(m, r, 0x0001ED4Au);                                  /* 0x01ED44 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01ED4A movem.l (a7)+, d0 */
    r->a[7] += 4u;

    a4 += 0x1Au;                                                   /* 0x01ED4E lea.l $1a(a4), a4 */
    r->a[4] = a4;
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01ED52 clr.w $62(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x01ED56 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 8u, 0x0010u);                                     /* 0x01ED5C move.w #$10, $8(a2) */

    d0 = rd32(m, 0x0001ECD4u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u); /* 0x01ED62 move.l $ff70(pc, d7.w * 4), d0 (base 0x01ECD4) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x01ED68..0x01ED6E btst.b #$0, $c(a2) ; bne.b $1ed72 */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x01ED70 neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 0x34u, d0);                                       /* 0x01ED72 move.l d0, $34(a2) */

    d7w = rd16(m, 0x0001ECE0u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u); /* 0x01ED76 move.w $ff68(pc, d7.w * 2), d7 (base 0x01ECE0) */
    r->d[7] = set_word(r->d[7], d7w);

    d0 = set_word(d0, (uint16_t)(d7w & 3u));                       /* 0x01ED7C..0x01ED7E move.w d7, d0 ; andi.w #$3, d0 */
    r->d[0] = d0;
    if ((d7w & 3u) == 0u) {                                        /* 0x01ED82 bne.b $1ed96 */
        /* 0x01ED84 (no capture reaches it yet, not counted) */
        push_long(m, r, r->d[0]);                                  /* 0x01ED84 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x00ABu);                      /* 0x01ED88 move.w #$ab, d0 */
        push_long(m, r, 0x0001ED92u);                              /* 0x01ED8C jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01ED92 movem.l (a7)+, d0 */
        r->a[7] += 4u;
    }

    if (rd16(m, a2 + 0x54u) != 0u) {                               /* 0x01ED96..0x01ED9A tst.w $54(a2) ; bne.b $1edb6 */
        /* 0x01EDB6 (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x01EDB6 clr.w $5c(a2) */
        r->pc = 0x00005D4Au;                                       /* 0x01EDBA jmp $5d4a.w */
        return 0;
    }

    if (rd8(m, a5 + 0x6175u) != 0u) {                              /* 0x01ED9C..0x01EDA0 tst.b $6175(a5) ; bne.b $1edae */
        /* 0x01EDAE (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x01EDAE clr.w $5c(a2) */
        r->pc = 0x00005A74u;                                       /* 0x01EDB2 jmp $5a74.w */
        return 0;
    }

    d7w = (uint16_t)(d7w - 1u);                                    /* 0x01EDA2 subq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)d7w < 0) {                                        /* 0x01EDA4 bmi.b $1edae */
        /* 0x01EDAE (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x5Cu, 0u);
        r->pc = 0x00005A74u;
        return 0;
    }

    push_long(m, r, 0x0001EDA8u);                                  /* 0x01EDA6 bsr.b $1edaa -> 0x01EDAA jmp $66de.w */
    r->pc = 0x000066DEu;
    return 0;
}
