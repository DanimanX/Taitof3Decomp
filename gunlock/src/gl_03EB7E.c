/* ROM 0x03EB7E: drone/shadow object spawn+appear animation. Byte A4+0x6E is a
 * frame counter; while it stays below 0x80 the object bobs along a sine table
 * (0x009E5E) writing A4+0x10/0x18/0x1C/0x20 and integrating A4+8/0xC, then
 * hands the frame to 0x03F436. When the counter reaches 0x80 it switches to
 * state 0x03ECC2 (A4+4), sets up the sprite size/palette fields and 0x03A8EA,
 * then hands over to 0x03F4EA. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.b -> signed word from the sine table at 0x9F76. */
static int s_09E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                             /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)(r->d[0] & 0xFFu) * 2u); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                     /* 0x009E6C rts */
    return 0;
}

int Gl_03EB7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;
    uint8_t b;

    if (rd8(m, a4 + 0xD0u) != 0u)                      /* 0x03EB7E tst.b $d0(a4) ; 0x03EB82 bne.w $3f180 */
        return -1;                                     /* 0x03F180 (no capture reaches it yet, not counted) */
    r->d[0] = 0u;                                      /* 0x03EB86 moveq #$0,d0 */
    b = rd8(m, a4 + 0x6Eu);                            /* 0x03EB88 move.b $6e(a4),d0 */
    b = (uint8_t)(b + 1u);                             /* 0x03EB8C addq.b #$1,d0 */
    wr8(m, a4 + 0x6Eu, b);                             /* 0x03EB8E move.b d0,$6e(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if ((int16_t)(uint16_t)r->d[0] >= 0x80)            /* 0x03EB92 cmpi.w #$80,d0 ; 0x03EB96 bpl.b $3ebfe */
        goto appear;

    d2 = rd32(m, a4 + 0x10u);                          /* 0x03EB98 move.l $10(a4),d2 */
    push_long(m, r, 0x03EBA2u);                        /* 0x03EB9C jsr $9e5e.l */
    s_09E5E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 3);            /* 0x03EBA2 asr.l #$3,d0 */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)0x000Cu); /* 0x03EBA4 muls.w #$c,d0 */
    d0 = d0 << 2;                                      /* 0x03EBA8 asl.l #$2,d0 */
    d0 = d0 + 0x00018000u;                             /* 0x03EBAA addi.l #$18000,d0 */
    wr32(m, a4 + 0x10u, d0);                           /* 0x03EBB0 move.l d0,$10(a4) */
    d0 = d0 - d2;                                      /* 0x03EBB4 sub.l d2,d0 */
    wr32(m, a4 + 0x20u, d0);                           /* 0x03EBB6 move.l d0,$20(a4) */
    d0 = (uint32_t)((int32_t)d0 >> 3);                 /* 0x03EBBA asr.l #$3,d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);     /* 0x03EBBC add.l d0,$c(a4) */

    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu); /* 0x03EBC0 move.b $6e(a4),d0 */
    r->d[0] = d0;
    push_long(m, r, 0x03EBCAu);                        /* 0x03EBC4 jsr $9e5e.l */
    s_09E5E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 8);            /* 0x03EBCA asr.l #$8,d0 */
    d1 = rd32(m, a4 + 0x64u);                          /* 0x03EBCC move.l $64(a4),d1 */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d1); /* 0x03EBD0 muls.w d1,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 6);                 /* 0x03EBD2 asr.l #$6,d0 */
    wr32(m, a4 + 0x1Cu, d0);                           /* 0x03EBD4 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);     /* 0x03EBD8 add.l d0,$c(a4) */

    r->d[2] = 0u;                                      /* 0x03EBDC moveq #$0,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu); /* 0x03EBDE move.b $6e(a4),d2 */
    b = (uint8_t)r->d[2];
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((b & 0x80u) ? 0xFFu : 0x00u); /* 0x03EBE2 asr.b #$8,d2 */
    d2 = r->d[2] & 63u;                                /* shift count is taken modulo 64 */
    d1 = rd32(m, a4 + 0x70u);                          /* 0x03EBE4 move.l $70(a4),d1 */
    d1 = (uint32_t)((int32_t)d1 >> d2);                /* 0x03EBE8 asr.l d2,d1 */
    d0 = rd32(m, a4 + 0xA0u);                          /* 0x03EBEA move.l $a0(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> d2);                /* 0x03EBEE asr.l d2,d0 */
    d0 = d1 + d0;                                      /* 0x03EBF0 add.l d1,d0 */
    wr32(m, a4 + 0x18u, d0);                           /* 0x03EBF2 move.l d0,$18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);     /* 0x03EBF6 add.l d0,$8(a4) */
    return Gl_03F436(m, r);                            /* 0x03EBFA jmp $3f436(pc) */

appear:
    wr32(m, a4 + 0x04u, 0x0003ECC2u);                  /* 0x03EBFE move.l #$3ecc2,$4(a4) */
    wr16(m, a4 + 0x46u, 0x001Cu);                      /* 0x03EC06 move.w #$1c,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)                      /* 0x03EC0C tst.b $40(a4) ; 0x03EC10 beq.b $3ec18 */
        wr16(m, a4 + 0x46u, 0x0038u);                  /* 0x03EC12 move.w #$38,$46(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xC000u;       /* 0x03EC18 move.w #$c000,d0 */
    wr16(m, a4 + 0x38u, 0xC000u);                      /* 0x03EC1C move.w d0,$38(a4) */
    wr16(m, a4 + 0x62u, 0xC000u);                      /* 0x03EC20 move.w d0,$62(a4) */
    wr16(m, a4 + 0xC0u, 0xC000u);                      /* 0x03EC24 move.w d0,$c0(a4) */
    r->d[0] = rd32(m, a4 + 0x64u);                     /* 0x03EC28 move.l $64(a4),d0 */
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);           /* 0x03EC2C neg.l d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                      /* 0x03EC2E move.l d0,$1c(a4) */
    wr16(m, a4 + 0x88u, 0x000Au);                      /* 0x03EC32 move.w #$a,$88(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x5CF0u); /* 0x03EC38 move.w -$5cf0(a5),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];        /* 0x03EC3C ext.l d0 */
    r->d[0] = r->d[0] << 4;                            /* 0x03EC3E asl.l #$4,d0 */
    r->d[0] = r->d[0] + 0x00000500u;                   /* 0x03EC40 addi.l #$500,d0 */
    wr32(m, a4 + 0x64u, r->d[0]);                      /* 0x03EC46 move.l d0,$64(a4) */
    wr8(m, a4 + 0x60u, (uint8_t)r->d[1]);              /* 0x03EC4A move.b d1,$60(a4) */
    wr32(m, a4 + 0x10u, 0u);                           /* 0x03EC4E clr.l $10(a4) */
    return -1;                                         /* 0x03EC52 jsr $3a8ea.l (0x03A8EA not translated) */
}
