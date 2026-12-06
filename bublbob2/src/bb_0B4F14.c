/* ROM 0x0B4F14: spawn one effect record (type 0x0B) for the object at the
 * caller's frame: 0x0B035C takes a free slot from the 0x2B records at
 * A5-0x60B8 and initialises it, then the record gets handler tag 0xA84,
 * sprite 0xB0, the animation 0x797A, the caller's +0x1E long into +0x34, the
 * arg byte into +0x14, its +0x15, a cleared hit box, gravity 0x800000 and,
 * through a Line-A 0xA01F (0x0EA2BC -> Bb_0ED85C) DMA job, the position from
 * the caller's +0x1A/+0x16 longs. Carry from 0x0B035C (no free slot) skips
 * the whole body. d0-d1/a0/a3 are saved and restored.
 * Fix: the Line-A format-0 frame pushes SR 0x2700 (no SR sidecar here). */
#include "bb_auto.h"

/* ROM 0x0B035C: take the first free record of the 0x2B slots of 0x40 bytes at
 * A5-0x60B8 through 0x0174FE, clear it and mark it active (0x8C). Returns 1
 * (carry set) when no slot is free, otherwise 0. */
static int s_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a3;

    r->a[7] = sp - 4u;                         /* 0x0B035C pea.l -$60b8(a5) */
    wr32(m, r->a[7], r->a[5] - 0x60B8u);
    r->a[7] -= 2u;                             /* 0x0B0360 move.w #$40,-(a7) */
    wr16(m, r->a[7], 0x0040u);
    r->a[7] -= 2u;                             /* 0x0B0364 move.w #$2b,-(a7) */
    wr16(m, r->a[7], 0x002Bu);
    r->a[7] -= 4u;                             /* 0x0B0368 move.l #$0,-(a7) */
    wr32(m, r->a[7], 0u);
    push_long(m, r, 0x0000B0374u);             /* 0x0B036E jsr $174fe.l */
    Bb_0174FE(m, r);
    a3 = rd32(m, r->a[7]);                     /* 0x0B0374 movea.l (a7),a3 */
    r->a[3] = a3;
    r->a[7] = sp;                              /* 0x0B0376 lea $c(a7),a7 */
    if (a3 == 0u) {                            /* 0x0B037A-0x0B0382 bne ; ori.b #1,ccr */
        r->a[7] = sp + 4u;                     /* 0x0B0386 rts */
        return 1;
    }
    wr32(m, a3, 0u);                           /* 0x0B0388 clr.l (a3) */
    wr8(m, a3, 0x8Cu);                         /* 0x0B038A move.b #$8c,(a3) */
    wr16(m, a3 + 4u, 0u);                      /* 0x0B038E clr.w $4(a3) */
    wr32(m, a3 + 6u, 0u);                      /* 0x0B0392 clr.l $6(a3) */
    wr32(m, a3 + 0x0Au, 0u);                   /* 0x0B0396 clr.l $a(a3) */
    wr8(m, a3 + 0x0Eu, 0u);                    /* 0x0B039A clr.b $e(a3) */
    wr16(m, a3 + 0x10u, 0u);                   /* 0x0B039E clr.w $10(a3) */
    wr16(m, a3 + 0x12u, 0xFE00u);              /* 0x0B03A2 move.w #$fe00,$12(a3) */
    wr8(m, a3 + 0x26u, 0u);                    /* 0x0B03A8 clr.b $26(a3) */
    r->a[7] = sp + 4u;                         /* 0x0B03AC andi.b #$fe,ccr ; 0x0B03B0 rts */
    return 0;
}

int Bb_0B4F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t a3, frame, la_sp;
    uint16_t d0;

    r->a[7] = sp - 16u;                        /* 0x0B4F14 movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a3);
    r->a[0] = rd32(m, sp + 0x12u);             /* 0x0B4F18 movea.l $22(a7),a0 */
    push_long(m, r, 0x000B4F22u);              /* 0x0B4F1C jsr $b035c.l */
    if (s_0B035C(m, r))                        /* 0x0B4F22 bcs.w $b4fa2 */
        goto out;
    a3 = r->a[3];

    wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) | 0x40u)); /* 0x0B4F26 bset.b #$6,$2(a3) */
    wr16(m, a3 + 4u, 0x0A84u);                 /* 0x0B4F2C move.w #$a84,$4(a3) */
    wr8(m, a3 + 0x0Eu, 0xB0u);                 /* 0x0B4F32 move.b #$b0,$e(a3) */
    wr16(m, a3 + 0x18u, 0x797Au);              /* 0x0B4F38 move.w #$797a,$18(a3) */
    wr16(m, a3 + 0x16u, 0u);                   /* 0x0B4F3E clr.w $16(a3) */
    wr32(m, a3 + 0x34u, rd32(m, sp + 0x0Eu));  /* 0x0B4F42 move.l $1e(a7),$34(a3) */
    wr8(m, a3 + 0x14u, rd8(m, sp + 5u));       /* 0x0B4F48 move.b $15(a7),$14(a3) */
    wr8(m, a3 + 0x22u, 0u);                    /* 0x0B4F4E move.b #$0,$22(a3) */
    wr16(m, a3 + 0x26u, 0u);                   /* 0x0B4F54 clr.w $26(a3) */
    wr8(m, a3, (uint8_t)(rd8(m, a3) | 0x02u)); /* 0x0B4F58 bset.b #$1,(a3) */
    wr16(m, a3 + 0x2Cu, 0u);                   /* 0x0B4F5C clr.w $2c(a3) */
    wr32(m, a3 + 0x28u, 0x00800000u);          /* 0x0B4F60 move.l #$800000,$28(a3) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Au; /* 0x0B4F68 move.w #$a,d1 */
    d0 = rd16(m, sp + 0x16u);                  /* 0x0B4F6C move.w $26(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a3 + 0x15u, (uint8_t)d0);           /* 0x0B4F70 move.b d0,$15(a3) */

    /* 0x0B4F74-0x0B4F8E: Line-A 0xA01F (0x0EA2BC -> Bb_0ED85C) DMA job */
    push_long(m, r, 0x000B424Cu);              /* 0x0B4F74 pea.l $b424c(pc) */
    push_long(m, r, 0x00446C00u);              /* 0x0B4F78 pea.l $446c00.l */
    push_word(m, r, 0x0020u);                  /* 0x0B4F7E move.w #$20,-(a7) */
    push_word(m, r, 4u);                       /* 0x0B4F82 */
    push_word(m, r, 4u);                       /* 0x0B4F86 */
    push_word(m, r, 4u);                       /* 0x0B4F8A */
    la_sp = r->a[7];
    sv_d0 = r->d[0];
    sv_a0 = r->a[0];
    r->a[7] -= 8u;                             /* 0x0B4F8E dc.w $a01f exception frame */
    /* format-0 frame pushes the 68020 supervisor SR (0x2700; the capture has
     * no SR sidecar, so the architectural trap value is used). */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, 0x000B4F92u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, a6);                       /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr $ed85c */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = la_sp + 0x10u;                   /* 0x0B4F92 adda.w #$10,a7 */
    r->d[0] = sv_d0;                           /* dispatcher restores d0/a0 from its frame */
    r->a[0] = sv_a0;

    wr32(m, a3 + 6u, rd32(m, sp + 0x0Au));     /* 0x0B4F96 move.l $1a(a7),$6(a3) */
    wr32(m, a3 + 0x0Au, rd32(m, sp + 6u));     /* 0x0B4F9C move.l $16(a7),$a(a3) */
out:
    r->d[0] = rd32(m, sp - 16u);               /* 0x0B4FA2 movem.l (a7)+,d0-d1/a0/a3 */
    r->d[1] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[3] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                         /* 0x0B4FA6 rts */
    return 0;
}
