/* ROM 0x020D56: effect sprite task that pops target object A2, looks up per-character offset at 0x020CD2, draws sprites 0x12E9..0x12F0 every 4 frames via 0x003E34, yields via jsr $A86, and exits via jsr $CFE. */
#include "kk_auto.h"

int Kk_020D56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w, d3w, d4w, d5w, d6w, d7w;
    int32_t idx;

    switch (r->pc) {
    case 0x020D56u: goto L_020D56;
    case 0x020DB4u: goto L_020DB4;
    default: return -1;
    }

L_020D56:
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x020D56 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    d0w = rd16(m, r->a[2] + 0x56u);                                /* 0x020D58 move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    idx = (int32_t)(int16_t)d0w * 4;
    d6w = rd16(m, (uint32_t)(0x00020CD2 + idx));                   /* 0x020D5C move.w $ff74(pc,d0.w*4),d6 (base 0x020CD2) */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = rd16(m, (uint32_t)(0x00020CD4 + idx));                   /* 0x020D62 move.w $ff70(pc,d0.w*4),d7 (base 0x020CD4) */
    r->d[7] = set_word(r->d[7], d7w);
    r->a[4] = 0u;                                                  /* 0x020D68 movea.l #$0,a4 */
    if ((rd8(m, r->a[2] + 0x0Cu) & 0x01u) != 0u) {                 /* 0x020D6E..0x020D74 btst.b #$0,$c(a2) ; beq.b $20d78 */
        d6w = (uint16_t)(0u - d6w);                                /* 0x020D76 neg.w d6 */
        r->d[6] = set_word(r->d[6], d6w);
    }

L_020D78:
    d0w = (uint16_t)r->a[4];                                       /* 0x020D78 move.w a4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x01u) != 0u) {                                     /* 0x020D7A..0x020D7E btst.b #$0,d0 ; bne.b $20dac */
        goto L_020DAC;
    }
    d0w = (uint16_t)((int16_t)d0w >> 2);                           /* 0x020D80 asr.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0x0008u) {                                          /* 0x020D82..0x020D86 cmpi.w #$8,d0 ; beq.b $20dc8 */
        push_long(m, r, 0x00020DCCu);                              /* 0x020DC8 jsr $cfe.w */
        r->pc = 0x000CFEu;
        return 0;
    }
    d0w = (uint16_t)(d0w + 0x12E9u);                               /* 0x020D88 addi.w #$12e9,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d2w = (uint16_t)(rd16(m, r->a[2] + 0x04u) + (uint16_t)r->d[6]);/* 0x020D8C..0x020D90 move.w $4(a2),d2 ; add.w d6,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(rd16(m, r->a[2] + 0x08u) + (uint16_t)r->d[7]);/* 0x020D92..0x020D96 move.w $8(a2),d3 ; add.w d7,d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d4w = (uint16_t)(rd16(m, r->a[2] + 0x10u) + 1u);               /* 0x020D98..0x020D9C move.w $10(a2),d4 ; addq.w #$1,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = 6u;                                                  /* 0x020D9E moveq #$6,d5 */
    d5w = (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0x0Cu));/* 0x020DA0 or.w $c(a2),d5 */
    d5w = (uint16_t)(d5w ^ 0x0100u);                               /* 0x020DA4 eori.w #$100,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    push_long(m, r, 0x00020DACu);                                  /* 0x020DA8 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }

L_020DAC:
    push_word(m, r, 0x0001u);                                      /* 0x020DAC move.w #$1,-(a7) */
    push_long(m, r, 0x00020DB4u);                                  /* 0x020DB0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_020DB4:
    r->a[7] += 2u;                                                 /* 0x020DB4 addq.l #$2,a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) {                          /* 0x020DB6..0x020DBA tst.w $64(a2) ; bne.b $20d78 */
        goto L_020D78;
    }
    if ((rd8(m, a5 + 0x13A9u) & 0x01u) != 0u) {                    /* 0x020DBC..0x020DC2 btst.b #$0,$13a9(a5) ; bne.b $20d78 */
        goto L_020D78;
    }
    r->a[4] = (uint32_t)((int32_t)r->a[4] + 1);                    /* 0x020DC4 addq.w #$1,a4 (note: sign-extended? 68k addq.w on An is 32-bit add!) */
    goto L_020D78;                                                 /* 0x020DC6 bra.b $20d78 */
}
