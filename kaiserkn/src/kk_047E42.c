/* ROM 0x047E42: update scrolling background layer A2 and enqueue newly revealed tilemap columns. */
#include "kk_auto.h"

int Kk_047E42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a4 = rd32(m, a2);                                     /* 0x047E42 movea.l (a2),a4 */
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d6w, d7w;
    uint32_t a0, a3, a6;
    int32_t dividend;
    int16_t divisor, q, rem;

    r->a[4] = a4;
    if ((int16_t)rd16(m, a5 + 0x5EA0u) < 0) {                      /* 0x047E44..0x047E48 tst.w $5ea0(a5) ; bmi.b $47e24 */
        /* 0x047E24..0x047E3E, 0x047F2A..0x047F3A (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], (uint16_t)rd8(m, a5 + 0x5EA1u));
        r->a[0] = rd32(m, a4 + 0x0Au);
        r->a[1] = rd32(m, a2 - 8u);
        push_long(m, r, 0x00047E36u);
        if (Kk_047FDE(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x00047E3Au);
        if (Kk_047EF2(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, a4 + 0x0Au);
        r->a[0] = a0;

        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        d1w = (uint16_t)(r->d[1] & 0xFFFFu);
        wr16(m, a4 + 8u, d0w);
        d1w = 0x000Au;
        d0w = (uint16_t)((int16_t)d0w >> 5);
        d1w = (uint16_t)(d1w + d0w);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = d1w;
        wr16(m, a4, d0w);
        wr16(m, a4 + 2u, d1w);
    } else {
        push_long(m, r, 0x00047E4Eu);                              /* 0x047E4A jsr $47ef2(pc) */
        if (Kk_047EF2(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, a4 + 0x0Au);                                  /* 0x047E4E movea.l $a(a4),a0 */
        r->a[0] = a0;

        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        d1w = rd16(m, a4 + 8u);                                    /* 0x047F3C move.w $8(a4),d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a4 + 8u, d0w);                                     /* 0x047F40 move.w d0,$8(a4) */
        if ((int16_t)d0w < (int16_t)d1w) {                         /* 0x047F44..0x047F46 cmp.w d1,d0 ; blt.b $47f68 */
            /* 0x047F68..0x047F70 (no capture reaches it yet, not counted) */
            d0w = (uint16_t)((int16_t)d0w >> 5);
            d1w = (uint16_t)((int16_t)d1w >> 5);
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            if (d1w == d0w) {
                wr32(m, a4, 0x7FFF8000u);
                r->a[7] += 4u;
                return 0;
            }
            d1w = (uint16_t)(d1w - 1u);
            r->d[1] = set_word(r->d[1], d1w);
        } else if (d0w == d1w) {                                   /* 0x047F48 bne.b $47f52 */
            /* 0x047F4A (no capture reaches it yet, not counted) */
            wr32(m, a4, 0x7FFF8000u);
            r->a[7] += 4u;
            return 0;
        } else {
            d0w = (uint16_t)(d0w + 0x013Fu);                       /* 0x047F52 addi.w #$13f,d0 */
            d1w = (uint16_t)(d1w + 0x013Fu);                       /* 0x047F56 addi.w #$13f,d1 */
            d0w = (uint16_t)((int16_t)d0w >> 5);                   /* 0x047F5A asr.w #$5,d0 */
            d1w = (uint16_t)((int16_t)d1w >> 5);                   /* 0x047F5C asr.w #$5,d1 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            if (d0w == d1w) {                                      /* 0x047F5E..0x047F60 cmp.w d1,d0 ; beq.b $47f4a */
                /* 0x047F4A (no capture reaches it yet, not counted) */
                wr32(m, a4, 0x7FFF8000u);
                r->a[7] += 4u;
                return 0;
            }
            d1w = (uint16_t)(d1w + 1u);                            /* 0x047F62 addq.w #$1,d1 */
            r->d[1] = set_word(r->d[1], d1w);
            {
                uint32_t tmp = r->d[0];                            /* 0x047F64 exg.l d0,d1 */
                r->d[0] = r->d[1];
                r->d[1] = tmp;
                d0w = (uint16_t)(r->d[0] & 0xFFFFu);
                d1w = (uint16_t)(r->d[1] & 0xFFFFu);
            }
        }
        wr16(m, a4, d0w);                                          /* 0x047F72 move.w d0,(a4) */
        wr16(m, a4 + 2u, d1w);                                     /* 0x047F74 move.w d1,$2(a4) */
    }

    push_long(m, r, r->a[2]);                                      /* 0x047F78 move.l a2,-(a7) */
    d4w = (uint16_t)(rd16(m, a4 + 6u) - 1u);                       /* 0x047F7A..0x047F7E move.w $6(a4),d4 ; subq.w #1,d4 */
    d7w = rd16(m, a4 + 4u);                                        /* 0x047F80 move.w $4(a4),d7 */
    r->d[7] = set_word(r->d[7], d7w);
    r->d[6] = 0u;                                                  /* 0x047F84 moveq #$0,d6 */
    a6 = a0;                                                       /* 0x047F86 movea.l a0,a6 */
    d3w = (uint16_t)(d1w - d0w);                                   /* 0x047F88..0x047F8A move.w d1,d3 ; sub.w d0,d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d5w = d1w;                                                     /* 0x047F8C move.w d1,d5 */
    r->d[6] = set_word(r->d[6], d1w);                              /* 0x047F8E move.w d1,d6 */

    dividend = (int32_t)r->d[6];                                   /* 0x047F90 divs.w d7,d6 */
    divisor = (int16_t)d7w;
    q = (int16_t)(dividend / divisor);
    rem = (int16_t)(dividend % divisor);
    r->d[6] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
    r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16);                   /* 0x047F92 swap d6 */
    if ((int32_t)r->d[6] < 0) {                                    /* 0x047F94 bpl.b $47f98 */
        r->d[6] = set_word(r->d[6], (uint16_t)((r->d[6] & 0xFFFFu) + d7w)); /* 0x047F96 add.w d7,d6 */
    }
    d6w = (uint16_t)(r->d[6] & 0xFFFFu);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);

    for (;;) {
        r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);               /* 0x047F98 swap d4 */
        d2w = d6w;                                                 /* 0x047F9A move.w d6,d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[4] = set_word(r->d[4], d3w);                          /* 0x047F9C move.w d3,d4 */
        r->a[2] = rd32(m, a6);                                     /* 0x047F9E movea.l (a6),a2 */
        a3 = a6 + 8u + (uint32_t)((int32_t)(int16_t)d2w * 4);      /* 0x047FA0 lea.l $8(a6,d2.w*4),a3 */
        r->a[3] = a3;

        for (;;) {
            uint32_t ptr;
            a3 -= 4u;                                              /* 0x047FB0 move.l -(a3),d0 */
            r->a[3] = a3;
            ptr = rd32(m, a3);
            r->d[0] = ptr;
            if (ptr != 0u) {                                       /* 0x047FB2 beq.b $47fc4 */
                r->a[1] = ptr;                                     /* 0x047FB4 movea.l d0,a1 */
                r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] & 0x000Fu)); /* 0x047FB6 andi.w #$f,d5 */
                r->a[0] = r->a[2] + 8u + (uint32_t)((int32_t)(int16_t)(r->d[5] & 0xFFFFu) * 8); /* 0x047FBA lea.l $8(a2,d5.w*8),a0 */
                push_long(m, r, 0x00047FC4u);                      /* 0x047FBE jsr $407a.l */
                if (Kk_00407A(m, r) < 0) {
                    return -1;
                }
            }
            r->d[5] = set_word(r->d[5], (uint16_t)((r->d[5] & 0xFFFFu) - 1u)); /* 0x047FC4 subq.w #$1,d5 */
            d4w = (uint16_t)((r->d[4] & 0xFFFFu) - 1u);            /* 0x047FC6 dbra d4,$47fa6 */
            r->d[4] = set_word(r->d[4], d4w);
            if (d4w == 0xFFFFu) {
                break;
            }
            d2w = (uint16_t)((r->d[2] & 0xFFFFu) - 1u);            /* 0x047FA6 subq.w #$1,d2 */
            r->d[2] = set_word(r->d[2], d2w);
            if ((int16_t)d2w < 0) {                                /* 0x047FA8 bpl.b $47fb0 */
                d2w = (uint16_t)(d2w + d7w);                       /* 0x047FAA add.w d7,d2 */
                r->d[2] = set_word(r->d[2], d2w);
                a3 = a6 + 8u + (uint32_t)((int32_t)(int16_t)d2w * 4); /* 0x047FAC lea.l $8(a6,d2.w*4),a3 */
                r->a[3] = a3;
            }
        }

        r->d[5] = set_word(r->d[5], (uint16_t)((r->d[5] & 0xFFFFu) + d3w + 1u)); /* 0x047FCA..0x047FCC */
        a6 = a6 + 4u + (uint32_t)((int32_t)(int16_t)d7w * 4);      /* 0x047FCE lea.l $4(a6,d7.w*4),a6 */
        r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);               /* 0x047FD2 swap d4 */
        d4w = (uint16_t)((r->d[4] & 0xFFFFu) - 1u);                /* 0x047FD4 dbra d4,$47f98 */
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->a[6] = a6;
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x047FD8 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->d[0] = 0u;                                                  /* 0x047FDA moveq #$0,d0 */
    r->a[7] += 4u;                                                 /* 0x047FDC rts */
    return 0;
}
