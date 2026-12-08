/* ROM 0x064592: spins the object's $82(A4) angle by $83(A4) and draws it
 * twice through 0x0645B4: first with the base angle D5 = ($38(A4)+8)&0xF0
 * plus $82(A4) (the call at 0x0645AC), then, after the D5 save/restore, with
 * the base angle again by falling straight into 0x0645B4. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = (int16)0x9EF6[D0.b], A0 = 0x9EF6 (rts pops). */
static void p4592_ang4e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                                   /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                            /* 0x009E5C rts */
}

/* ROM 0x009E5E: D0 = (int16)0x9F76[D0.b], A0 = 0x9F76 (rts pops). */
static void p4592_ang5e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                                   /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                            /* 0x009E6C rts */
}

/* ROM 0x03C830: effect sprite at (D0,D1) around A0, angle D5.b, jitter word
 * 0x3C59C[(D4&3)*16+($-5cf0)(a5)] as D4; A1 = slot (0 when the pool is off). */
static void p4592_3c830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d4;

    push_long(m, r, 0x0003C834u);                            /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0) { r->a[7] -= 4u; return; }
    a1 = r->a[1];
    d4 = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 3u)); /* 0x03C834 andi.w #3, d4 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 << 4));         /* 0x03C838 lsl.w #$4, d4 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + rd16(m, a5 - 0x5CF0u))); /* 0x03C83A add.w -$5cf0(a5), d4 */
    d4 = set_word(d4, rd16(m, 0x0003C59Cu +
                          (uint32_t)(int32_t)(int16_t)(uint16_t)d4 * 2u)); /* 0x03C83E move.w $fd5c(a16,d4.w*2),d4 */
    if (rd8(m, a5 - 0x34EFu) == 0u) {                        /* 0x03C844 tst.b -$34ef(a5) ; 0x03C848 beq.w */
        wr32(m, a1, 0xFFFFFFFFu);                            /* 0x03C87A move.l #$ffffffff, (a1) */
        a1 = 0u;                                             /* 0x03C880 suba.l a1, a1 */
        r->d[4] = d4;                                        /* d4 already rewritten at 0x03C83E */
        r->a[1] = a1;                                        /* 0x03C882 tst.l a1 */
        r->a[7] += 4u;                                       /* 0x03C884 rts */
        return;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];    /* 0x03C84C move.b d5, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];    /* 0x03C84E move.b d0, d1 */
    push_long(m, r, 0x0003C856u);                            /* 0x03C850 jsr $9e5e.l */
    p4592_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)d4);     /* 0x03C856 muls.w d4, d0 */
    r->d[0] = r->d[0] << 6;                                  /* 0x03C858 asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);             /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x03C85C ext.l d0 */
    wr32(m, a1 + 0x14u, r->d[0]);                            /* 0x03C85E move.l d0, $14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];    /* 0x03C862 move.b d1, d0 */
    push_long(m, r, 0x0003C86Au);                            /* 0x03C864 jsr $9e4e.l */
    p4592_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)d4);     /* 0x03C86A muls.w d4, d0 */
    r->d[0] = r->d[0] << 6;                                  /* 0x03C86C asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);             /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x03C870 ext.l d0 */
    wr32(m, a1 + 0x18u, r->d[0]);                            /* 0x03C872 move.l d0, $18(a1) */
    r->d[4] = d4;                                            /* 0x03C876 tst.l a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                           /* 0x03C878 rts */
}

/* ROM 0x0645B4 (shared body; its jmp 0x03C830 ends in that rts). */
static int p4592_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];    /* 0x0645B4 move.b d5, d0 */
    push_long(m, r, 0x000645BCu);                            /* 0x0645B6 jsr $9e4e.l */
    p4592_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x0645BC asr.l #$2, d0 */
    r->d[0] += rd32(m, a4 + 0x0Cu);                          /* 0x0645BE add.l $c(a4), d0 */
    r->d[1] = r->d[0];                                       /* 0x0645C2 move.l d0, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];    /* 0x0645C4 move.b d5, d0 */
    push_long(m, r, 0x000645CCu);                            /* 0x0645C6 jsr $9e5e.l */
    p4592_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x0645CC asr.l #$2, d0 */
    r->d[0] += rd32(m, a4 + 0x08u);                          /* 0x0645CE add.l $8(a4), d0 */
    r->d[4] = 0x00070001u;                                   /* 0x0645D2 move.l #$70001, d4 */
    r->a[0] = a4 + 0x08u;                                    /* 0x0645D8 lea.l $8(a4), a0 */
    p4592_3c830(m, r);                                       /* 0x0645DC jmp $3c830.l */
    return 0;
}

int Gl_064592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7 = r->d[7];

    d7 = (d7 & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x82u);   /* 0x064592 move.b $82(a4), d7 */
    d7 = (d7 & 0xFFFFFF00u) |
         (uint8_t)((uint8_t)d7 + (uint8_t)rd8(m, a4 + 0x83u)); /* 0x064596 add.b $83(a4), d7 */
    r->d[7] = d7;
    wr8(m, a4 + 0x82u, (uint8_t)d7);                         /* 0x06459A move.b d7, $82(a4) */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u); /* 0x06459E move.b $38(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(((uint16_t)r->d[5] & 0x00FFu) + 8u)); /* 0x0645A2 addq.b #8, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x00F0u)); /* 0x0645A4 andi.b #$f0, d5 */
    push_word(m, r, (uint16_t)r->d[5]);                      /* 0x0645A8 move.w d5, -(a7) */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[5] + (uint8_t)d7);     /* 0x0645AA add.b d7, d5 */
    push_long(m, r, 0x000645B0u);                            /* 0x0645AC jsr $645b4(pc) */
    p4592_body(m, r);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[7]);   /* 0x0645B0 move.w (a7)+, d5 */
    r->a[7] += 2u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[5] - (uint8_t)d7);     /* 0x0645B2 sub.b d7, d5 */
    return p4592_body(m, r);                                 /* falls into 0x0645B4 */
}
