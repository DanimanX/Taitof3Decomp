/* ROM 0x01C9D8: task-body segment that arms the text copy for the current
 * screen mode and returns through Line-A 0xA038.
 *
 *   01C9D8  byte A5+0x203 ? d0 = word A5+0xFA : d0 = word A5+0xF6
 *   01C9E8  if word (0x1D184 + d0*2) != 0 -> 0x1CBCA (other mode handler,
 *           no capture reaches it)
 *   01C9F2  push word 0, long A5+0x34C ; jsr $2186 (three 0x40-byte row
 *           copies at 0x444000 through Line-A 0xA01F)
 *   01CA04  d1 = 0x67, d3 = 0, d4 = word A5+0xFE * 0x1A, d5 = (d4-0x1A)<<5 +
 *           0x40, d4 += 2, d2 = 0
 *   01CA26  push $0301 and the 0x64D4[mode] word, then Line-A 0xA038
 *
 * Fixed round 2: the 0x2186 movem.l d0/a0-a2 frame is written in movem order
 * (d0 at the lowest address) and the 0x01C9FA jsr pushes 0x01CA00.
 * The capture closes on the 0xA038 trap PC: the text-RAM address that
 * 0x0EE180 would return is not reached, so the draft stops there. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A 0xA01F dispatcher helper (same model as bb_09B942.c):
 * queue one block copy; the 16 argument bytes are already on the stack. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | (r->sr & 0x00FFu)));
    wr32(m, r->a[7] + 2u, ret_pc + 4u);   /* dispatcher stores opcode+4 */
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

/* ROM 0x21CC: copy the 0x40-byte character row selected by the byte at
 * A2+D0 to text RAM 0x444000; the row comes from the 0x21FA table (+0x40 per
 * character code). A0 advances by 0x40. */
static void sub_21CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2];
    uint16_t d0;

    d0 = (uint16_t)((r->d[0] & 0xFF00u) | rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0])); /* 0x21CC move.b (a2,d0.w),d0 */
    d0 = (uint16_t)(d0 & 0x00FFu);             /* 0x21D0 andi.w #$ff,d0 */
    d0 = (uint16_t)(d0 << 6);                  /* 0x21D4 lsl.w #$6,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    push_long(m, r, 0x000021FAu + (uint32_t)(int32_t)(int16_t)d0); /* 0x21D6 pea */
    push_long(m, r, a0);                       /* 0x21DA pea.l (a0) */
    push_word(m, r, 0x0010u);                  /* 0x21DC */
    push_word(m, r, 4u);                       /* 0x21E0 */
    push_word(m, r, 4u);                       /* 0x21E4 */
    push_word(m, r, 4u);                       /* 0x21E8 */
    /* move.w #4,-(a7) leaves N=Z=V=C=0 (only X survives) for the trap SR */
    r->sr = (uint16_t)(r->sr & 0xFF10u);
    queue_copy(m, r, 0x000021ECu);             /* 0x21EC dc.w $a01f ; nop */
    r->a[7] += 0x10u;                          /* 0x21F0 adda.w #$10,a7 */
    r->a[0] = a0 + 0x40u;                      /* 0x21F4 adda.w #$40,a0 */
    r->a[7] += 4u;                             /* 0x21F8 rts */
}

/* ROM 0x2186: draw the three rows (0xC, 4, 0x14) of the 0x18-byte record
 * selected by A5+0x1AC from the 0x257A table, offset by A5-0x3272 and the
 * word argument, into the 0x40-byte rows starting at the long argument. */
static void sub_2186(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7], a0, a2;
    uint16_t d0;

    /* 0x2186 movem.l d0/a0-a2,-(a7): 4 longs, d0 at the LOWEST address */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    a0 = rd32(m, r->a[7] + 0x14u);             /* 0x218A movea.l $14(a7),a0 */
    d0 = rd16(m, a5 + 0x1ACu);                 /* 0x218E */
    d0 = (uint16_t)(((uint32_t)d0 * 0x18u) & 0xFFFFu); /* 0x2192 mulu.w #$18,d0 */
    a2 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)d0; /* 0x2196 lea $257a(d0.w),a2 */
    d0 = rd16(m, a5 - 0x3272u);                /* 0x219E */
    a2 += (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x21A2 lea (a2,d0.w*2),a2 */
    d0 = rd16(m, r->a[7] + 0x18u);             /* 0x21A6 move.w $18(a7),d0 */
    a2 += (uint32_t)(int32_t)(int16_t)d0;      /* 0x21AA lea (a2,d0.w),a2 */
    r->a[0] = a0;
    r->a[2] = a2;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Cu; /* 0x21AE move.w #$c,d0 */
    push_long(m, r, 0x000021B6u);              /* 0x21B2 bsr $21cc */
    sub_21CC(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0004u; /* 0x21B6 */
    push_long(m, r, 0x000021BEu);              /* 0x21BA bsr $21cc */
    sub_21CC(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0014u; /* 0x21BE */
    push_long(m, r, 0x000021C6u);              /* 0x21C2 bsr $21cc */
    sub_21CC(m, r);

    r->d[0] = rd32(m, sp - 16u);               /* 0x21C6 movem.l (a7)+,d0/a0-a2 */
    r->a[0] = rd32(m, sp - 12u);
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                          /* 0x21CA rts */
}

int Bb_01C9D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d4, d5;

    if (rd8(m, a5 + 0x203u) == 0u)             /* 0x01C9D8 tst.b $203(a5) */
        d0 = rd16(m, a5 + 0x0F6u);             /* 0x01C9E4 */
    else
        d0 = rd16(m, a5 + 0x0FAu);             /* 0x01C9DE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd16(m, 0x0001D184u + (uint32_t)(int32_t)(int16_t)d0 * 2u) != 0u)
        return -1;                             /* 0x01C9EE bne $1cbcA: not captured */

    push_word(m, r, 0u);                       /* 0x01C9F2 */
    push_long(m, r, rd32(m, a5 + 0x34Cu));     /* 0x01C9F6 */
    push_long(m, r, 0x0001CA00u);              /* 0x01C9FA jsr $2186 (ret 0x01CA00) */
    sub_2186(m, r);
    r->a[7] += 6u;                             /* 0x01CA00 adda.w #$6,a7 */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0067u; /* 0x01CA04 move.w #$67,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0000u; /* 0x01CA08 move.w #0,d3 */
    d4 = rd16(m, a5 + 0x0FEu);                 /* 0x01CA0C */
    d4 = (uint16_t)(((uint32_t)d4 * 0x1Au) & 0xFFFFu); /* 0x01CA10 mulu.w #$1a,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    d5 = d4;                                   /* 0x01CA14 move.w d4,d5 */
    d5 = (uint16_t)(d5 - 0x001Au);             /* 0x01CA16 subi.w #$1a,d5 */
    d5 = (uint16_t)(d5 << 5);                  /* 0x01CA1A lsl.w #$5,d5 */
    d5 = (uint16_t)(d5 + 0x0040u);             /* 0x01CA1C addi.w #$40,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    d4 = (uint16_t)(d4 + 2u);                  /* 0x01CA20 addq.w #$2,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0000u; /* 0x01CA22 move.w #0,d2 */

    push_word(m, r, 0x0301u);                  /* 0x01CA26 */
    d0 = rd16(m, a5 - 0x8000u);                /* 0x01CA2A move.w -$8000(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, rd16(m, 0x000064D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x01CA2E */
    /* 0x01CA36 dc.w $a038: capture exit (the 0x0EE180 result is not reached). */
    return 0;
}
