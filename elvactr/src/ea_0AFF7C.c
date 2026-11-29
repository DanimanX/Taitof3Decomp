/* ROM 0x0AFF7C: "run away / flee" entry -- set bit-field {11:1} of +0x5E and
 * arm the +0x5A state counter with 11 -- then fall through into the 0x0AFF88
 * sibling reset: clear the +0x5E bit-fields {1:1}/{0:1}/{2:1}/{12:1}, zero
 * +0x8C/+0x90/+0x94/+0xE4, re-arm the timer +0x56 = -1 and pick the follow-up
 * script at +0x1C. Because {11:1} was just set, the 0x0AFFB6 bftst is always
 * true: the +0x46 offset is left alone and +0x1C = 0x0B0DAA. Then the common
 * object tail 0x003F92 runs (A5-0x60D6/A5-0x60D4 counters, the 0x4D70 handler
 * slots, +0x20 = A4+0x34, +0x00 = 0x3FBE) and its rts returns to the caller.
 *
 *   0AFF7C  bfset $5e(a4){11:1} ; move.w #$b,$5a(a4)
 *   0AFF88  bfclr $5e(a4){1:1}/{0:1}/{2:1}/{12:1}
 *   0AFFA0  clr.w $8c/$90/$94/$e4(a4) ; move.w #$ffff,$56(a4)
 *   0AFFB6  bftst $5e(a4){11:1} ; beq $affc6 ; move.l #$b0daa,d0
 *   0AFFC6  addi.w #$fff0,$46(a4) ; move.l #$b0d98,d0
 *   0AFFD2  move.l d0,$1c(a4) ; jmp $3f92.l
 *
 * Bit-field offsets count from the MSB of the word, so {11:1} is word bit 4
 * (0x0010) and the four cleared fields are word bits 14/15/13/3
 * (0x4000/0x8000/0x2000/0x0008). The 0x0AFFC6 arm is unreachable for this
 * entry (the first instruction sets the tested bit), but is kept for byte
 * fidelity. The 0x003F92 sign test is taken both ways by the capture. */
#include "ea_auto.h"

/* 0x004D70: install the four handler slots 0x3FD8/0x3FDE/0x3FE4/0x3FEA and
 * clear the +0x70..+0x78 box. Called by jsr, pops its own return address. */
static void s_004d70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003FD8u);            /* 0x004D70 move.l #$3fd8,$c(a4) */
    wr32(m, a4 + 0x0010u, 0x00003FDEu);            /* 0x004D78 move.l #$3fde,$10(a4) */
    wr32(m, a4 + 0x0014u, 0x00003FE4u);            /* 0x004D80 move.l #$3fe4,$14(a4) */
    wr32(m, a4 + 0x0018u, 0x00003FEAu);            /* 0x004D88 move.l #$3fea,$18(a4) */
    wr16(m, a4 + 0x0070u, 0u);                     /* 0x004D90 clr.w $70(a4) */
    wr16(m, a4 + 0x0072u, 0u);                     /* 0x004D94 clr.w $72(a4) */
    wr16(m, a4 + 0x0074u, 0u);                     /* 0x004D98 clr.w $74(a4) */
    wr16(m, a4 + 0x0076u, 0u);                     /* 0x004D9C clr.w $76(a4) */
    wr16(m, a4 + 0x0078u, 0u);                     /* 0x004DA0 clr.w $78(a4) */
    r->a[7] += 4u;                                 /* 0x004DA4 rts */
}

int Ea_0AFF7C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t flags;
    uint32_t d0;

    /* 0x0AFF7C bfset $5e(a4){11:1} (= word bit 4) ; 0x0AFF82 move.w #$b,$5a(a4) */
    flags = (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0010u);
    wr16(m, a4 + 0x005Eu, flags);
    wr16(m, a4 + 0x005Au, 0x000Bu);

    /* 0x0AFF88..0x0AFF9A bfclr $5e(a4){1:1}/{0:1}/{2:1}/{12:1} = bits 14/15/13/3 */
    flags = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~(0x4000u | 0x8000u | 0x2000u | 0x0008u));
    wr16(m, a4 + 0x005Eu, flags);
    wr16(m, a4 + 0x008Cu, 0u);                     /* 0x0AFFA0 clr.w $8c(a4) */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0AFFA4 clr.w $90(a4) */
    wr16(m, a4 + 0x0094u, 0u);                     /* 0x0AFFA8 clr.w $94(a4) */
    wr16(m, a4 + 0x00E4u, 0u);                     /* 0x0AFFAC clr.w $e4(a4) */
    wr16(m, a4 + 0x0056u, 0xFFFFu);                /* 0x0AFFB0 move.w #$ffff,$56(a4) */

    /* 0x0AFFB6 bftst $5e(a4){11:1} ; 0x0AFFBC beq.b $affc6 -- always taken path */
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {
        d0 = 0x000B0DAAu;                          /* 0x0AFFBE move.l #$b0daa,d0 */
    } else {
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x10u)); /* 0x0AFFC6 */
        d0 = 0x000B0D98u;                          /* 0x0AFFCC move.l #$b0d98,d0 */
    }
    r->d[0] = d0;
    wr32(m, a4 + 0x001Cu, d0);                     /* 0x0AFFD2 move.l d0,$1c(a4) */

    /* 0x0AFFD6 jmp $3f92.l -- the object tail, which rts's to our caller */
    if ((int16_t)rd16(m, a4 + 0x005Cu) < 0) {
        /* 0x3FA2 addq.w #$1,-$60d4(a5) */
        wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u));
    } else {
        /* 0x3F98 move.w -$60d6(a5),d2 ; 0x3F9C sub.w -$60d4(a5),d2 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a5 - 0x60D6u) - rd16(m, a5 - 0x60D4u)));
    }
    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u)); /* 0x3FA6 */
    push_long(m, r, 0x00003FAEu);                  /* 0x3FAA jsr $4d70.w */
    s_004d70(m, r);
    r->a[0] = a4 + 0x0034u;                        /* 0x3FAE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x3FB2 move.l a0,$20(a4) */
    r->a[6] = 0x00003FBEu;                         /* 0x3FB6 lea.l $3fbe(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x3FBA move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x3FBC rts */
    return 0;
}
