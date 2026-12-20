/* ROM 0x020DCC: effect sprite task that pops target object A2, looks up per-character offset at 0x020D02, draws sprites 0x12EF..0x12F4 every 4 frames via 0x003E34, yields via jsr $A86, and exits via jsr $CFE. */
#include "kk_auto.h"

int Kk_020DCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w, d3w, d4w, d5w, d6w, d7w;
    int32_t idx;

    switch (r->pc) {
    case 0x020DCCu: goto L_020DCC;
    case 0x020E2Au: goto L_020E2A;
    default: return -1;
    }

L_020DCC:
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x020DCC movea.l (a7)+,a2 */
    r->a[7] += 4u;
    d0w = rd16(m, r->a[2] + 0x56u);                                /* 0x020DCE move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    idx = (int32_t)(int16_t)d0w * 4;
    d6w = rd16(m, (uint32_t)(0x00020D02 + idx));                   /* 0x020DD2 move.w $ff2e(pc,d0.w*4),d6 (base 0x020D02) */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = rd16(m, (uint32_t)(0x00020D04 + idx));                   /* 0x020DD8 move.w $ff2a(pc,d0.w*4),d7 (base 0x020D04) */
    r->d[7] = set_word(r->d[7], d7w);
    r->a[4] = 0u;                                                  /* 0x020DDE movea.l #$0,a4 */
    if ((rd8(m, r->a[2] + 0x0Cu) & 0x01u) != 0u) {                 /* 0x020DE4..0x020DEA btst.b #$0,$c(a2) ; beq.b $20dee */
        d6w = (uint16_t)(0u - d6w);                                /* 0x020DEC neg.w d6 */
        r->d[6] = set_word(r->d[6], d6w);
    }

L_020DEE:
    d0w = (uint16_t)r->a[4];                                       /* 0x020DEE move.w a4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x01u) != 0u) {                                     /* 0x020DF0..0x020DF4 btst.b #$0,d0 ; bne.b $20e22 */
        goto L_020E22;
    }
    d0w = (uint16_t)((int16_t)d0w >> 2);                           /* 0x020DF6 asr.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0x0006u) {                                          /* 0x020DF8..0x020DFC cmpi.w #$6,d0 ; beq.b $20e3e */
        push_long(m, r, 0x00020E42u);                              /* 0x020E3E jsr $cfe.w */
        r->pc = 0x000CFEu;
        return 0;
    }
    d0w = (uint16_t)(d0w + 0x12EFu);                               /* 0x020DFE addi.w #$12ef,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d2w = (uint16_t)(rd16(m, r->a[2] + 0x04u) + (uint16_t)r->d[6]);/* 0x020E02..0x020E06 move.w $4(a2),d2 ; add.w d6,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(rd16(m, r->a[2] + 0x08u) + (uint16_t)r->d[7]);/* 0x020E08..0x020E0C move.w $8(a2),d3 ; add.w d7,d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d4w = (uint16_t)(rd16(m, r->a[2] + 0x10u) + 1u);               /* 0x020E0E..0x020E12 move.w $10(a2),d4 ; addq.w #$1,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = 6u;                                                  /* 0x020E14 moveq #$6,d5 */
    d5w = (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0x0Cu));/* 0x020E16 or.w $c(a2),d5 */
    d5w = (uint16_t)(d5w ^ 0x0100u);                               /* 0x020E1A eori.w #$100,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    push_long(m, r, 0x00020E22u);                                  /* 0x020E1E jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }

L_020E22:
    push_word(m, r, 0x0001u);                                      /* 0x020E22 move.w #$1,-(a7) */
    push_long(m, r, 0x00020E2Au);                                  /* 0x020E26 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_020E2A:
    r->a[7] += 2u;                                                 /* 0x020E2A addq.l #$2,a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) {                          /* 0x020E2C..0x020E30 tst.w $64(a2) ; bne.b $20dee */
        goto L_020DEE;
    }
    if ((rd8(m, a5 + 0x13A9u) & 0x01u) != 0u) {                    /* 0x020E32..0x020E38 btst.b #$0,$13a9(a5) ; bne.b $20dee */
        goto L_020DEE;
    }
    r->a[4] = (uint32_t)((int32_t)r->a[4] + 1);                    /* 0x020E3A addq.w #$1,a4 */
    goto L_020DEE;                                                 /* 0x020E3C bra.b $20dee */
}
