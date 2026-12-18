/* ROM 0x096C9C: tick 2x8 timed sound-effect slots at A5+0x7C0E/7BFF and queue expired 0x058F commands to sound DPRAM 0xC00000 via 0x096C5C. */
#include "kk_auto.h"

/* 0x096C5C (no capture reaches it yet, not counted): copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #$0,d0 ; move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w);              /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0,$96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a2));            /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
    return 0;
}

int Kk_096C9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1 = 0x00C00000u;                                     /* 0x096CA0 lea.l $c00000.l,a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);         /* 0x096CA6..0x096CAA move.w $480(a1),d1 ; lsr.w #$1,d1 */
    uint16_t d2w = 1u;                                             /* 0x096CAC move.w #$1,d2 */
    uint16_t d4w = 2u;                                             /* 0x096CB0 move.w #$2,d4 */

    r->a[7] = sp - 32u;                                            /* 0x096C9C movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);

    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {                                                     /* 0x096CB4 bra.b $96cfa */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x096CFA dbra d4,$96cb6 */
        if (d4w == 0xFFFFu) {
            break;
        }
        uint16_t d3w = 1u;                                         /* 0x096CB6 moveq #$1,d3 */
        do {
            uint16_t idx = (uint16_t)((d2w - 1u) << 3);            /* 0x096CB8..0x096CBE move.w d2,d0 ; subi.w #1,d0 ; asl.w #3,d0 */
            uint32_t timer_addr;
            uint16_t timer;

            idx = (idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + (uint8_t)d3w); /* 0x096CC0 add.b d3,d0 */
            timer_addr = a5 + 0x7C0Eu + (uint32_t)((int32_t)(int16_t)idx * 2); /* 0x096CC2 lea.l $7c0e(a5,d0.w*2),a2 */
            timer = rd16(m, timer_addr);                           /* 0x096CC8 tst.w (a2) */
            if (timer != 0u && (int16_t)timer >= 0) {              /* 0x096CCA..0x096CCC beq.b $96cf0 ; bmi.b $96cf0 */
                timer = (uint16_t)(timer - 1u);                    /* 0x096CCE subq.w #$1,(a2) */
                wr16(m, timer_addr, timer);
                if (timer == 0u) {                                 /* 0x096CD0 bne.b $96cf0 */
                    uint32_t cmd_addr = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx; /* 0x096CD2 lea.l $7bff(a5,d0.w),a2 */
                    uint8_t cmd = rd8(m, cmd_addr);                /* 0x096CD8 move.b (a2),d0 */
                    if (cmd != 0u) {                               /* 0x096CDA beq.b $96cf0 */
                        uint32_t pkt = a5 + 0x76A2u;               /* 0x096CDE lea.l $76a2(a5),a2 */
                        wr8(m, cmd_addr, 0u);                      /* 0x096CDC clr.b (a2) */
                        wr16(m, pkt + 0u, 0x058Fu);                /* 0x096CE2 move.w #$58f,(a2)+ */
                        wr8(m, pkt + 2u, (uint8_t)d2w);            /* 0x096CE6 move.b d2,(a2)+ */
                        wr8(m, pkt + 3u, (uint8_t)d3w);            /* 0x096CE8 move.b d3,(a2)+ */
                        wr8(m, pkt + 4u, cmd);                     /* 0x096CEA move.b d0,(a2)+ */
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
                        r->d[2] = set_word(r->d[2], d2w);
                        r->d[3] = set_word(r->d[3], d3w);
                        r->d[4] = set_word(r->d[4], d4w);
                        r->a[2] = pkt + 5u;
                        push_long(m, r, 0x00096CF0u);              /* 0x096CEC bsr.w $96c5c */
                        sKk_096C5C(m, r);
                    }
                }
            }
            d3w = (uint16_t)(d3w + 1u);                            /* 0x096CF0 addq.w #$1,d3 */
        } while (d3w <= 8u);                                       /* 0x096CF2..0x096CF6 cmpi.w #$8,d3 ; bls.b $96cb8 */
        d2w = (uint16_t)(d2w + 1u);                                /* 0x096CF8 addq.w #$1,d2 */
    }

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);                      /* 0x096CFE add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1w);                                    /* 0x096D00 move.w d1,$480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096D04 movem.l (a7)+,d0-d4/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                             /* 0x096D08 rts */
    return 0;
}
