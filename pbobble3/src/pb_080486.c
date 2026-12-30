/* ROM 0x080486: if bit 3 or 4 of A5-0x6B3 is set, kill tasks (TRAP #2), spawn test task 0x009F7C (TRAP #1), reset sprites/VRAM/palette/sound, and enter halt loop at 0x0804F6. */
#include "pb_auto.h"

/* ROM 0x000F9E: TRAP #2 handler; clear task bits in A5-0x29B8 matching mask at SP+8 (preserving bit 0 and current task bit A5-0x29BA). */
static int sub_000F9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t d0;
    uint16_t d1w;

    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */
    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1w & 31u));                     /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, sp);                            /* 0x000FC0 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

/* partial 0x001006: TRAP #1 handler; allocate task slot D0 (or scan 0..15 / 15..0), initialize task stack frame at 0x0014F2[slot], and record stack pointer in A5-0x29FC. */
static int sub_001006(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;                     /* 0x00100E lea.l -$29b8(a5), a1 */
    uint32_t d6 = rd32(m, a1);                      /* 0x001012 move.l (a1), d6 */
    uint32_t d0 = rd32(m, save_sp + 0x1Cu);         /* 0x001014 move.l $1c(a7), d0 */
    int ok = 1;

    r->sr |= 0x0700u;                               /* 0x001006 ori.w #$700, sr */
    r->a[7] = save_sp;                              /* 0x00100A movem.l d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[6]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    if (d0 == 0u) {                                 /* 0x001018 bne.b $102a (no capture reaches it yet, not counted) */
        ok = 0;
        while ((uint16_t)d0 < 0x0010u) {            /* 0x00101A..0x001024 (no capture reaches it yet, not counted) */
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                ok = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));
        }
    } else if (d0 >= 0x0010u) {                     /* 0x00102A..0x00102E (no capture reaches it yet, not counted) */
        uint16_t cnt = 0x000Fu;                     /* 0x001030 moveq #$f, d0 (no capture reaches it yet, not counted) */
        ok = 0;
        for (;;) {                                  /* 0x001032..0x001036 (no capture reaches it yet, not counted) */
            if ((d6 & (1u << (cnt & 31u))) == 0u) {
                d0 = (uint32_t)cnt;
                ok = 1;
                break;
            }
            if (cnt == 0u) {
                break;
            }
            cnt--;
        }
    }

    if (ok) {
        uint16_t d7w = (uint16_t)d0;                /* 0x00103E move.w d0, d7 */
        if ((d6 & (1u << (d7w & 31u))) != 0u) {     /* 0x001040..0x001042 bset d7, d6 ; beq.b $1048 */
            d0 = 0u;                                /* 0x001044 moveq #$0, d0 (no capture reaches it yet, not counted) */
        } else {
            uint32_t a0 = a5 - 0x292Cu;             /* 0x00104A lea.l -$292c(a5), a0 */
            uint32_t tstack;

            d6 |= (1u << (d7w & 31u));
            wr32(m, a1, d6);                        /* 0x001048 move.l d6, (a1) */
            d7w = (uint16_t)(d7w + d7w);            /* 0x00104E add.w d7, d7 */
            if (d7w < 0x0020u) {                    /* 0x001050..0x001054 cmpi.w #$20, d7 ; bcc.b $105c */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, 0xFFFFu); /* 0x001056 */
            }
            d7w = (uint16_t)(d7w + d7w);            /* 0x00105C add.w d7, d7 */
            d6 = (uint32_t)rd16(m, a5 - 0x29BAu) << 16; /* 0x00105E..0x001064 */
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)d7w, d6); /* 0x001066 */

            tstack = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)d7w); /* 0x00106A..0x00106E */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x20u)); /* 0x001072 move.l $20(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, 0x00000FD8u);              /* 0x001076 move.l #$fd8, -(a1) */
            tstack -= 2u; wr16(m, tstack, 0u);                       /* 0x00107C clr.w -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x18u)); /* 0x00107E move.l $18(a7), -(a1) */
            tstack -= 2u; wr16(m, tstack, 0x2000u);                  /* 0x001082 move.w #$2000, -(a1) */
            tstack -= 20u;                                           /* 0x001086 movem.l a2-a6, -(a1) */
            wr32(m, tstack + 0u, r->a[2]);
            wr32(m, tstack + 4u, r->a[3]);
            wr32(m, tstack + 8u, r->a[4]);
            wr32(m, tstack + 12u, r->a[5]);
            wr32(m, tstack + 16u, r->a[6]);
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x0Cu)); /* 0x00108A move.l $c(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x08u)); /* 0x00108E move.l $8(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x04u)); /* 0x001092 move.l $4(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x00u)); /* 0x001096 move.l (a7), -(a1) */
            tstack -= 24u;                                           /* 0x001098 movem.l d0-d5, -(a1) */
            wr32(m, tstack + 0u, d0);
            wr32(m, tstack + 4u, r->d[1]);
            wr32(m, tstack + 8u, r->d[2]);
            wr32(m, tstack + 12u, r->d[3]);
            wr32(m, tstack + 16u, r->d[4]);
            wr32(m, tstack + 20u, r->d[5]);

            a0 = a5 - 0x29FCu;                      /* 0x00109C lea.l -$29fc(a5), a0 */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, tstack); /* 0x0010A0 move.l a1, (a0, d7.w) */
        }
    } else {
        d0 = 0u;
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);                /* 0x0010A4 movem.l (a7)+, d6-d7/a0-a1 */
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, sp);                            /* 0x0010A8 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

/* ROM 0x00593C: clear all playfield/char/line RAM planes via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x005B96: fill 256 words at A1 with D0.w. */
static int sub_005B96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = 0x00FFu;                         /* 0x005B96 move.w #$ff, d1 */

    for (;;) {                                      /* 0x005B9A..0x005B9C */
        wr16(m, a1, d0w);                           /* 0x005B9A move.w d0, (a1)+ */
        a1 += 2u;
        if (d1w == 0u) break;
        d1w--;
    }
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x005BA0 rts */
    return 0;
}

/* ROM 0x005AD2: initialize playfield tilemaps at 0x624000 and 0x620000 and set scroll/clip registers. */
static int sub_005AD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00005BA2u;                      /* 0x005AD2 lea.l $5ba2(pc), a0 */
    uint32_t a1 = 0x00624000u;                      /* 0x005AD6 lea.l $624000.l, a1 */
    uint16_t d3w = 7u;                              /* 0x005ADC move.w #$7, d3 */
    uint32_t d0 = 0u;                               /* 0x005AE0 moveq #$0, d0 */
    uint32_t d2 = r->d[2];
    uint16_t d1w;

    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x005AE2..0x005AE6 */
        d0 = 0x30u;                                 /* 0x005AE8 moveq #$30, d0 */
    }
    wr16(m, a5 - 0x0626u, (uint16_t)d0);            /* 0x005AEA move.w d0, -$626(a5) */
    d0 = set_word(d0, (uint16_t)(d0 + 0x01CEu));    /* 0x005AEE addi.w #$1ce, d0 */
    wr16(m, a5 - 0x0624u, (uint16_t)d0);            /* 0x005AF2 move.w d0, -$624(a5) */

    for (;;) {                                      /* 0x005AF6..0x005B12 */
        static const uint32_t ret_pcs[4] = { 0x00005AFCu, 0x00005B02u, 0x00005B08u, 0x00005B0Eu };
        int k;
        r->a[1] = a1;
        for (k = 0; k < 4; k++) {
            d0 = set_word(d0, rd16(m, a0));
            a0 += 2u;
            r->d[0] = d0;
            push_long(m, r, ret_pcs[k]);
            sub_005B96(m, r);
        }
        a1 = r->a[1] + 0x0800u;                     /* 0x005B0E lea.l $800(a1), a1 */
        if (d3w == 0u) break;
        d3w--;
    }

    a1 = 0x00620000u;                               /* 0x005B16 lea.l $620000.l, a1 */
    d3w = 7u;                                       /* 0x005B1C moveq #$7, d3 */
    d0 = 0x00624000u;                               /* 0x005B1E move.l #$624000, d0 */
    d0 >>= 8;                                       /* 0x005B24 lsr.l #$8, d0 */
    d0 >>= 4;                                       /* 0x005B26 lsr.l #$4, d0 */
    d0 <<= 8;                                       /* 0x005B28 lsl.l #$8, d0 */
    d0 <<= 2;                                       /* 0x005B2A lsl.l #$2, d0 */
    d0 = set_word(d0, (uint16_t)(d0 + 0x000Fu));    /* 0x005B2C addi.w #$f, d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x7FFFu));    /* 0x005B30 andi.w #$7fff, d0 */

    for (;;) {                                      /* 0x005B34..0x005B44 */
        d1w = 0x00FFu;                              /* 0x005B34 move.w #$ff, d1 */
        for (;;) {                                  /* 0x005B38..0x005B3A */
            wr16(m, a1, (uint16_t)d0);              /* 0x005B38 move.w d0, (a1)+ */
            a1 += 2u;
            if (d1w == 0u) break;
            d1w--;
        }
        d2 = (d2 >> 4) | (d2 << 28);                /* 0x005B3E ror.l #$4, d2 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x0400u)); /* 0x005B40 addi.w #$400, d0 */
        if (d3w == 0u) break;
        d3w--;
    }

    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x005B48..0x005B4C */
        wr16(m, 0x00626000u, 0x0800u);              /* 0x005B50 */
        wr16(m, 0x0062B02Eu, 0u);                   /* 0x005B58 */
        wr16(m, 0x0062B22Eu, 0u);                   /* 0x005B5E */
        wr16(m, 0x0062B42Eu, 0u);                   /* 0x005B64 */
        wr16(m, 0x0062B62Eu, 0u);                   /* 0x005B6A */
    } else {
        wr16(m, 0x006261FEu, 0x0800u);              /* 0x005B74 */
        wr16(m, 0x0062B1D0u, 0u);                   /* 0x005B7C */
        wr16(m, 0x0062B3D0u, 0u);                   /* 0x005B82 */
        wr16(m, 0x0062B5D0u, 0u);                   /* 0x005B88 */
        wr16(m, 0x0062B7D0u, 0u);                   /* 0x005B8E */
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x005B94 rts */
    return 0;
}

/* ROM 0x003F14: flush queued sound stop/channel packets from A5-0x1B54 and A5-0x4A1 into C00480 ring via Pb_003C32. */
static int sub_003F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;                      /* 0x003F18 lea.l $c00000.l, a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x003F1E..0x003F22 */
    uint16_t d3w = 0u;                              /* 0x003F24 moveq #$0, d3 */
    uint16_t d2w = 0x007Fu;                         /* 0x003F28 moveq #$7f, d2 */
    uint16_t d4w;

    r->a[7] = save_sp;                              /* 0x003F14 movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    for (;;) {                                      /* 0x003F2A..0x003F5A */
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003F2A lea.l -$1b54(a5), a2 */
        uint8_t val = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x003F2E move.b (a2, d3.w), d4 */
        if (val != 0u) {                            /* 0x003F32 beq.b $3f58 */
            uint32_t pkt = a5 - 0x1AD4u;
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u); /* 0x003F34 clr.b (a2, d3.w) */
            wr16(m, pkt, 0x0486u);                  /* 0x003F38..0x003F3C */
            wr8(m, pkt + 2u, val);                  /* 0x003F40 */
            wr8(m, pkt + 3u, 0u);                   /* 0x003F42 */
            r->a[2] = pkt + 4u;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | val;
            push_long(m, r, 0x00003F4Au);           /* 0x003F46 bsr.w $3c32 */
            if (Pb_003C32(m, r) < 0) return -1;

            wr16(m, pkt, 0x0382u);                  /* 0x003F4A..0x003F4E */
            wr8(m, pkt + 2u, val);                  /* 0x003F52 */
            r->a[2] = pkt + 3u;
            push_long(m, r, 0x00003F58u);           /* 0x003F54 bsr.w $3c32 */
            if (Pb_003C32(m, r) < 0) return -1;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003F58 addq.w #$1, d3 */
        if (d2w == 0u) break;                       /* 0x003F5A dbra d2, $3f2a */
        d2w--;
    }

    d2w = 1u;                                       /* 0x003F5E move.w #$1, d2 */
    d4w = 2u;                                       /* 0x003F62 move.w #$2, d4 */
    for (;;) {                                      /* 0x003F66..0x003F9A */
        if (d4w == 0u) break;
        d4w--;
        d3w = 1u;                                   /* 0x003F68 moveq #$1, d3 */
        do {                                        /* 0x003F6A..0x003F96 */
            uint16_t idx = (uint16_t)((uint16_t)(d2w - 1u) << 3);
            uint8_t val;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + (uint8_t)d3w));
            val = rd8(m, a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)idx); /* 0x003F74..0x003F7A */
            if (val != 0u) {                        /* 0x003F7C beq.b $3f90 */
                uint32_t pkt = a5 - 0x1AD4u;
                wr16(m, pkt, 0x058Fu);              /* 0x003F7E..0x003F82 */
                wr8(m, pkt + 2u, (uint8_t)d2w);     /* 0x003F86 */
                wr8(m, pkt + 3u, (uint8_t)d3w);     /* 0x003F88 */
                wr8(m, pkt + 4u, val);              /* 0x003F8A */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
                r->a[2] = pkt + 5u;
                push_long(m, r, 0x00003F90u);       /* 0x003F8C bsr.w $3c32 */
                if (Pb_003C32(m, r) < 0) return -1;
            }
            d3w = (uint16_t)(d3w + 1u);             /* 0x003F90 addq.w #$1, d3 */
        } while (d3w <= 8u);                        /* 0x003F92..0x003F96 */
        d2w = (uint16_t)(d2w + 1u);                 /* 0x003F98 addq.w #$1, d2 */
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003F9E add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                     /* 0x003FA0 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003FA4 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003FA8 rts */
    return 0;
}

int Pb_080486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flags = rd8(m, a5 - 0x06B3u);

    if ((flags & 0x08u) == 0u && (flags & 0x10u) == 0u) { /* 0x080486..0x080494 */
        /* Capture stops at 0x0804FA (before rts), SP stays at entry_SP. */
        return 0;
    }

    wr8(m, a5 - 0x069Cu, rd8(m, a5 - 0x069Cu) & ~0x03u); /* 0x080496..0x08049C */
    wr8(m, a5 - 0x069Bu, rd8(m, a5 - 0x069Bu) & ~0x03u); /* 0x0804A2..0x0804A8 */

    push_long(m, r, 0x0000FFFEu);                   /* 0x0804AE move.l #$fffe, -(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0088u);       /* 0x0804B4 trap #$2 (vector 34) */
    push_long(m, r, 0x000804B6u);
    r->a[7] -= 2u; wr16(m, r->a[7], r->sr);
    sub_000F9E(m, r);
    r->a[7] += 4u;                                  /* 0x0804B6 addq.l #$4, a7 */

    push_long(m, r, rd32(m, 0u));                   /* 0x0804B8 move.l $0.w, -(a7) */
    push_long(m, r, 1u);                            /* 0x0804BC move.l #$1, -(a7) */
    push_long(m, r, 0x00009F7Cu);                   /* 0x0804C2 pea.l $9f7c.l */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0084u);       /* 0x0804C8 trap #$1 (vector 33) */
    push_long(m, r, 0x000804CAu);
    r->a[7] -= 2u; wr16(m, r->a[7], r->sr);
    sub_001006(m, r);
    r->a[7] += 0x0Cu;                               /* 0x0804CA lea.l $c(a7), a7 */

    wr8(m, a5 - 0x0697u, 0u);                       /* 0x0804CE clr.b -$697(a5) */
    wr8(m, a5 - 0x1B58u, 0u);                       /* 0x0804D2 move.b #$0, -$1b58(a5) */

    push_long(m, r, 0x000804DEu);                   /* 0x0804D8 jsr $294c.l */
    if (Pb_00294C(m, r) < 0) return -1;
    push_long(m, r, 0x000804E4u);                   /* 0x0804DE jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    push_long(m, r, 0x000804EAu);                   /* 0x0804E4 jsr $5ad2.l */
    if (sub_005AD2(m, r) < 0) return -1;
    push_long(m, r, 0x000804F0u);                   /* 0x0804EA jsr $2d2c.l */
    if (Pb_002D2C(m, r) < 0) return -1;
    push_long(m, r, 0x000804F6u);                   /* 0x0804F0 jsr $3f14.l */
    if (sub_003F14(m, r) < 0) return -1;

    /* Capture stops at 0x0804F6 (trap #5 halt loop), SP stays at entry_SP. */
    return 0;
}
