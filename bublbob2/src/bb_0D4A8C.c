/* ROM 0x0D4A8C: initialize the enemy with palette group 15, mode 4 and a starting angle.
 * Fix: 0x01BC70's movem.l d0-d2/a0 frame (with its slot-allocation path and Line-A frame) and 0x0C95AA's movem.l d0-d2 frame.
 * Fixed (stack compare): 0x01BC70 movem.l d0-d2/a0 frame (with allocation path) + 0x0C95AA movem.l d0-d2 frame were missing
 */
#include "bb_auto.h"

/* ROM 0x0EA2BC Line-A 0xA01F dispatcher helper: queue one block copy. The 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already on
 * the stack; the handler returns its result in the dispatcher's D0 slot. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);            /* Line-A frame SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* andi.w #$7f,d0 ($a01f) */
    push_long(m, r, 0x000EA2DAu);              /* jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x01BC70: return a cached palette slot, or allocate the next one. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t a0;
    uint16_t d1, d2, d0w;

    push_movem(m, r, 0x0107u);                         /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    d1 = rd16(m, r->a[7] + 0x14u);                     /* 0x01BC74 move.w $14(a7),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = rd8(m, a5 + 0x32Bu + (uint32_t)d1);           /* 0x01BC78 move.b $32b(a5,d1.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    if (d2 != 0u) {                                    /* 0x01BC7E bne 0x01BCCA */
        wr16(m, r->a[7] + 0x14u, d2);                  /* 0x01BCCA move.w d2,$14(a7) */
    } else {
        r->d[0] = 0u;                                  /* 0x01BC80 moveq #$0,d0 */
        d0w = rd8(m, a5 + 0x32Au);                     /* 0x01BC82 move.b $32a(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
        if (d0w < 8u) {                                /* 0x01BC86 cmpi.b #$8 ; bpl */
            d0w = (uint16_t)((uint16_t)(d0w + d0w) + 0x50u); /* 0x01BC8C-0x01BC90 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, r->a[7] + 0x14u, d0w);             /* 0x01BC92 move.w d0,$14(a7) */
            wr8(m, a5 + 0x32Bu + (uint32_t)d1, (uint8_t)d0w); /* 0x01BC96 */
            wr8(m, a5 + 0x32Au, (uint8_t)(rd8(m, a5 + 0x32Au) + 1u)); /* 0x01BC9C */
            a0 = rd32(m, r->a[7] + 0x16u);             /* 0x01BCA0 movea.l $16(a7),a0 */
            r->a[0] = a0;                              /* the Line-A frame saves this A0 */
            d0w = (uint16_t)(d0w << 6);                /* 0x01BCA4 lsl.w #$6,d0 */
            push_long(m, r, a0);                       /* 0x01BCA6 pea.l (a0) */
            push_long(m, r, 0x00444000u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x01BCA8 */
            push_word(m, r, 0x0020u);                  /* 0x01BCB0 */
            push_word(m, r, 4u);                       /* 0x01BCB4 */
            push_word(m, r, 4u);                       /* 0x01BCB8 */
            push_word(m, r, 4u);                       /* 0x01BCBC */
            /* 0x01BCC0 dc.w $a01f ; 0x01BCC2 nop: 0x0EA2BC reads the opcode at the saved PC
             * and advances it 4 bytes past the nop. */
            queue_copy(m, r, 0x0001BCC4u);
            r->a[7] += 16u;                            /* 0x01BCC4 adda.w #$10,a7 */
        } else {
            wr16(m, r->a[7] + 0x14u, 0u);              /* 0x01BCD0 move.w #$0,$14(a7) */
        }
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                 /* rts */
    return 0;
}

/* ROM 0x0C95AA: cycle the two enemy timer tables. */
static void select_timers(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], object = r->a[6];

    push_movem(m, r, 0x0007u);                         /* 0x0C95AA movem.l d0-d2,-(a7) */
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);

    if ((int8_t)first > 0x14)                         /* 0x0C95B2-0x0C95BA */
        first = 0u;
    if ((int8_t)second > 0x14)                        /* 0x0C95BE-0x0C95C6 */
        second = 0u;
    uint16_t timer = rd16(m, 0x0C94F4u + first * 2u); /* 0x0C95CA-0x0C95CE */
    if (timer & 0x80u) {                              /* 0x0C95D4-0x0C95DC */
        timer = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, object + 0x7Au, timer);                   /* 0x0C95E0 */
    timer = rd16(m, 0x0C951Eu + second * 2u);          /* 0x0C95E4-0x0C95E8 */
    if (timer & 0x80u) {                              /* 0x0C95EE-0x0C95F6 */
        timer = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, object + 0x78u, timer);                   /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));       /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));      /* 0x0C9602 */
    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x0C9606 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                    /* 0x0C9606-0x0C960A rts */
}

int Bb_0D4A8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6], a5 = r->a[5];
    const uint32_t sp = r->a[7], saved_d0 = r->d[0];

    push_long(m, r, saved_d0);                        /* 0x0D4A8C */
    push_long(m, r, 0x0D4B50u);                       /* 0x0D4A90 */
    push_word(m, r, 0x0Fu);                           /* 0x0D4A94 */
    push_long(m, r, 0x0D4A9Eu);                       /* 0x0D4A98 */
    if (cached_palette(m, r) < 0)
        return -1;
    const uint16_t slot = rd16(m, r->a[7]);           /* 0x0D4A9E */
    r->a[7] += 6u;                                    /* 0x0D4AA0 */
    if (slot == 0u) {                                 /* 0x0D4AA4-0x0D4AA6 */
        wr32(m, object, 0u);                          /* 0x0D4AAA-0x0D4AAC */
        goto out;
    }
    wr8(m, object + 0x0Eu, (uint8_t)slot);            /* 0x0D4AB0 */
    wr8(m, object + 0x5Eu, (uint8_t)slot);            /* 0x0D4AB4 */
    wr16(m, object + 4u, 0x14u);                      /* 0x0D4AB8 */
    wr16(m, object + 0x10u, 0u);                      /* 0x0D4ABE */
    wr16(m, object + 0x12u, 0x100u);                  /* 0x0D4AC4 */
    wr8(m, object + 0x0Eu, 0u);                       /* 0x0D4ACA */
    wr16(m, object + 0x18u, 0x8387u);                 /* 0x0D4AD0 */
    const uint16_t sequence = rd16(m, a5 + 0x6E7Au); /* 0x0D4AD6 */
    wr16(m, object + 0x12u, (uint16_t)(0x100u + (sequence & 0x3Fu))); /* 0x0D4ADA-0x0D4ADE */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u)); /* 0x0D4AE2 */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | (sequence & 0x3Fu);
    push_long(m, r, 0x0D4AECu);                       /* 0x0D4AE6 */
    select_timers(m, r);
    wr16(m, object + 0x76u, 0u);                      /* 0x0D4AEC */
    for (uint32_t offset = 0x60u; offset <= 0x66u; ++offset)
        wr8(m, object + offset, 0u);                 /* 0x0D4AF0-0x0D4B08 */
    push_long(m, r, object);                         /* 0x0D4B0C */
    push_word(m, r, 4u);                              /* 0x0D4B0E */
    push_long(m, r, 0x0D4B18u);                       /* 0x0D4B12 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x0D4B18 */
    wr8(m, object + 2u, (uint8_t)(rd8(m, object + 2u) | 4u)); /* 0x0D4B1C */
    const uint8_t angle = (rd8(m, object) & 2u) ? 0xE2u : 0x9Eu; /* 0x0D4B22-0x0D4B2E */
    wr8(m, object + 0x60u, angle);
    wr8(m, object + 0x66u, 0xFFu);                    /* 0x0D4B34 */
    wr8(m, object + 0x62u, angle);                    /* 0x0D4B3A */
    wr8(m, object + 0x65u, angle);                    /* 0x0D4B40 */
    wr8(m, object + 0x61u, 0u);                       /* 0x0D4B46 */

out:
    r->d[0] = saved_d0;                               /* 0x0D4B4A */
    r->a[7] = sp + 4u;                               /* 0x0D4B4E */
    return 0;
}
