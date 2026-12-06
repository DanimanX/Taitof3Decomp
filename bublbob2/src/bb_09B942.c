/* ROM 0x09B942: place a list of tiles. Arguments on the stack: word group at
 * SP+4, long source block at SP+6, long tile list at SP+10. D1 = group << 6;
 * every nonzero word of the list is drawn with 0x09B97E into the 128-byte
 * row (SP+6) + 0x80 * n, and the list ends at 0xFFFF. A null source block
 * makes 0x09B97E fall back to the tile rows at 0x09B9FC. */
/* Fixed: SP - the capture posts at the 0x09B97C rts, so no +4 for the return address. */
#include "bb_auto.h"

/* ROM 0x09B9FC tables: 128-byte rows of 64 4-bit text attributes, indexed by
 * the tile word. */

/* ROM 0x0EA2BC Line-A 0xA01F dispatcher helper: queue one block copy. The 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already on
 * the stack; the handler returns its result in the dispatcher's D0 slot. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);                   /* the push move.w #$4 cleared N/Z */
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

/* ROM 0x09B97E: draw one list word. Word tile at SP+4, word base offset at
 * SP+6 (group << 6), long destination row at SP+8. A tile already mapped in
 * the byte array A5+0x23BC returns at once; otherwise the first free byte of
 * A5+0x22BC (stride 2, 0x40 slots) is claimed, mapped, and the 0x20-byte row
 * is copied to palette RAM 0x444000 + slot * 0x80. The routine ends at the
 * Line-A 0xA010 frame yield; the captured segment stops there. */
/* Returns 1 when the captured segment ended at the Line-A 0xA010 yield, 0
 * when the routine returned through its rts. */
static int sub_09B97E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], frame, d0, d1, d2, a0;

    frame = sp - 16u;                          /* 0x09B97E movem.l d0-d2/a0,-(a7) */
    wr32(m, frame + 0u, r->d[0]);
    wr32(m, frame + 4u, r->d[1]);
    wr32(m, frame + 8u, r->d[2]);
    wr32(m, frame + 12u, r->a[0]);
    r->a[7] = frame;

    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, frame + 0x16u); /* 0x09B982 */
    d2 = rd8(m, a5 + 0x23BCu + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu)); /* 0x09B986 */
    if (d2 != 0u)                              /* 0x09B98C bne.w */
        goto out;
    d2 = 0x0000003Fu;                          /* 0x09B990 move.w #$3f,d2 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, frame + 0x14u); /* 0x09B994 */
    for (;;) {                                 /* 0x09B998 test of one slot */
        if (rd8(m, a5 + 0x22BCu + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu)) == 0u)
            break;
        d0 += 2u;                              /* 0x09B9A0 addq.l #2,d0 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 - 1u) & 0xFFFFu); /* 0x09B9A2 dbra */
        if ((d2 & 0xFFFFu) == 0xFFFFu)         /* 0x09B9A6 bra $9b9f6 */
            goto out;
    }
    wr8(m, a5 + 0x22BCu + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu), 1u); /* 0x09B9A8 */
    wr8(m, a5 + 0x23BCu + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu), (uint8_t)d0); /* 0x09B9B0 */
    a0 = rd32(m, frame + 0x18u);               /* 0x09B9B6 movea.l $18(a7),a0 */
    if (a0 == 0u) {                            /* 0x09B9BA cmpa.l #0,a0 ; bne */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 << 7) & 0xFFFFu); /* 0x09B9C2 lsl.w #7,d1 */
        a0 = 0x0009B9FCu + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu); /* 0x09B9C4 lea */
    }
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 << 6) & 0xFFFFu); /* 0x09B9C8 lsl.w #6,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, a0);                       /* 0x09B9CA pea.l (a0) */
    push_long(m, r, 0x00444000u + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu)); /* 0x09B9CC */
    push_word(m, r, 0x0020u);                  /* 0x09B9D4 move.w #$20,-(a7) */
    push_word(m, r, 4u);                       /* 0x09B9D8 */
    push_word(m, r, 4u);                       /* 0x09B9DC */
    push_word(m, r, 4u);                       /* 0x09B9E0 */
    queue_copy(m, r, 0x0009B9E8u);             /* 0x09B9E4 dc.w $a01f ; nop */
    r->a[7] += 16u;                            /* 0x09B9E8 adda.w #$10,a7 ; D0 keeps the handler's result */
    push_word(m, r, 1u);                       /* 0x09B9EC move.w #$1,-(a7) */
    /* 0x09B9F0 dc.w $a010: task yield for one frame; the capture's post state
     * is taken at this instruction (0x09B9F4 resumes later). */
    return 1;
out:
    r->d[0] = rd32(m, frame + 0u);             /* 0x09B9F6 movem.l (a7)+,d0 */
    r->d[1] = rd32(m, frame + 4u);
    r->d[2] = rd32(m, frame + 8u);
    r->a[0] = rd32(m, frame + 12u);
    r->a[7] = sp + 4u;                         /* rts */
    return 0;
}

int Bb_09B942(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], frame, d1, a0, a1;
    uint16_t w;

    frame = sp - 16u;                          /* 0x09B942 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, frame + 0u, r->d[0]);
    wr32(m, frame + 4u, r->d[1]);
    wr32(m, frame + 8u, r->a[0]);
    wr32(m, frame + 12u, r->a[1]);
    r->a[7] = frame;
    a0 = rd32(m, frame + 0x1Au);               /* 0x09B946 */
    a1 = rd32(m, frame + 0x16u);               /* 0x09B94A */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, frame + 0x14u); /* 0x09B94E */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 << 6) & 0xFFFFu); /* 0x09B952 lsl.w #6,d1 */
    r->d[1] = d1;
    for (;;) {
        w = rd16(m, a0);                       /* 0x09B954 move.w (a0)+,d0 */
        a0 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        r->a[0] = a0;
        if (w == 0xFFFFu)                      /* 0x09B956 ; 0x09B95A beq */
            break;
        r->a[1] = a1;
        push_long(m, r, a1);                   /* 0x09B95C pea.l (a1) */
        push_word(m, r, w);                    /* 0x09B95E move.w d0,-(a7) */
        push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x09B960 move.w d1,-(a7) */
        push_long(m, r, 0x0009B966u);          /* 0x09B962 bsr.w 0x09B97E */
        if (sub_09B97E(m, r) != 0)
            return 0;                          /* captured exit at the $A010 */
        r->a[7] += 8u;                         /* 0x09B966 adda.w #$8,a7 */
        if (a1 != 0u)                          /* 0x09B96A cmpa.l #0,a1 ; beq */
            a1 += 0x80u;                       /* 0x09B972 adda.w #$80,a1 */
        r->a[1] = a1;
    }
    r->d[0] = rd32(m, frame + 0u);             /* 0x09B978 movem.l (a7)+ */
    r->d[1] = rd32(m, frame + 4u);
    r->a[0] = rd32(m, frame + 8u);
    r->a[1] = rd32(m, frame + 12u);
    /* the capture posts at this rts (0x09B97C) before executing it, so the
     * return address is still on the stack */
    r->a[7] = sp;                              /* 0x09B97C rts */
    return 0;
}
