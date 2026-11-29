/* ROM 0x005100: the "clear the sprite lists and start the frame loop" task
 * body. It is not called — the boot code creates it as a task with
 * `pea 0x5100 ; trap #1` — and it never returns. Translated up to its first
 * TRAP #5 (the per-frame wait at 0x5108), which is the capture exit:
 *
 *   005100  jsr 0x004E38        (sprite-RAM init + first queue record)
 *   005104  jsr 0x005118        (reset the seven sprite queues)
 *   005108  trap #5             (wait for VBlank; loop continues at 0x510A)
 *
 * 0x004E38 blanks sprite RAM through Ea_004F82, programs the fixed sprite
 * records at 0x600000/0x600010/0x600020/0x603FF0 and the "sprite list
 * enable" word A5+0x1CDE, then allocates one queue record with 0x508A
 * (translated here as a static helper). Every data register and A0/A1 is
 * restored by 0x004E38 and Ea_005118 changes none, so the post registers
 * equal the pre ones; the work shows up in sprite RAM and the A5 queue
 * block.
 *
 * Capture: F3_INJECT=005100 F3_INJECT_ABORT=1, exit PC 0x005108,
 * F3_NOIRQ=1. */
#include "ea_auto.h"

/* 0x00508A: pop the next sprite-list record: take the pointer from the queue
 * head A5+0x1CE2, re-link the list at A5+0x1CE6 + 4*bit15(A5+0x1CE4), clear
 * the record's word 0 and terminator +0xC, set the terminator from the
 * record address, then clear the next 0x10-aligned record at the
 * 0x8000-second half. Only memory changes reach 0x004E38's restored
 * registers, so this helper leaves the registers alone. */
static void ea_508A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1CE4u); /* 0x00508A */
    uint32_t a0, a1;
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d0) & 0x7FF0u);  /* 0x00508E */
    if ((uint16_t)d0 > 0x3FF0u) {                          /* 0x005092 bls */
        w = (uint16_t)(rd16(m, a5 + 0x1CE4u) & 0x8000u);   /* 0x00509A */
        w = (uint16_t)(w | 0x3FF0u);                       /* 0x0050A0 */
        wr16(m, a5 + 0x1CE4u, w);
    }
    /* 0x0050A6 bfextu $1ce2(a5){16:1},d0 = bit 15 of the word at A5+0x1CE4 */
    d0 = (uint32_t)((rd16(m, a5 + 0x1CE4u) >> 15) & 1u);
    a0 = a5 + 0x1CE6u + d0 * 4u;                           /* 0x0050AC */
    a1 = rd32(m, a0);                                      /* 0x0050B2 */
    wr16(m, a1 + 0x0Cu, 0u);                               /* 0x0050B4 */
    a1 = rd32(m, a5 + 0x1CE2u);                            /* 0x0050B8 */
    wr32(m, a0, a1);                                       /* 0x0050BC */
    wr16(m, a1, 0u);                                       /* 0x0050BE */
    d0 = (uint32_t)((((uint16_t)d0) >> 5) | (((uint16_t)d0) << 11)); /* ror.w #5 */
    d0 = (d0 & 0xFFFFu) | 0x83FFu;                         /* 0x0050C2 */
    wr16(m, a1 + 0x0Cu, (uint16_t)d0);                     /* 0x0050C6 */
    d0 = rd32(m, a5 + 0x1CE2u);                            /* 0x0050CA */
    d0 &= 0xFFFF8000u;                                     /* 0x0050CE */
    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d0) | 0x3FF0u);  /* 0x0050D4 */
    a1 = d0;                                               /* 0x0050D8 */
    wr16(m, a1, 0u);                                       /* 0x0050DA */
    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d0) >> 4);       /* 0x0050DC lsr.w #4 */
    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d0) | 0x8000u);  /* 0x0050DE */
    wr16(m, a1 + 0x0Cu, (uint16_t)d0);                     /* 0x0050E2 */
}

/* 0x004E38: sprite-RAM init. Full-format displacements ($8002(a0) etc.) are
 * 32-bit base displacements, not sign-extended: they address the +0x8000
 * half (see Ea_004F82). */
static void ea_4E38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, d0;
    uint16_t v;

    r->a[7] = sp - 12u;                            /* 0x004E38 movem.l */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    push_long(m, r, 0x004E40u);                    /* 0x004E3C bsr.w $4f82 */
    Ea_004F82(m, r);

    a0 = 0x600000u;                                /* 0x004E40 */
    a1 = 0x600010u;                                /* 0x004E46 */
    wr16(m, a0 + 0x0002u, 0xFFFFu);                /* 0x004E4C */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                /* 0x004E52 */
    wr16(m, a0 + 0x0006u, 0x8000u);                /* 0x004E5C */
    wr16(m, a0 + 0x8006u, 0x8000u);                /* 0x004E62 */
    wr16(m, a1 + 0x0002u, 0xFFFFu);                /* 0x004E6C */
    wr16(m, a1 + 0x8002u, 0xFFFFu);                /* 0x004E72 */

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7EC2u); /* 0x004E7C */
    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d0) & 1u);      /* 0x004E80 andi.w */
    if ((uint16_t)d0 != 0u) {                      /* 0x004E84 bne 0x4ea8 */
        wr16(m, a1 + 0x0004u, 0xA092u);            /* 0x004EA8 */
        wr16(m, a1 + 0x8004u, 0xA092u);            /* 0x004EAE */
        wr16(m, a1 + 0x0006u, 0x0000u);            /* 0x004EB8 */
        wr16(m, a1 + 0x8006u, 0x0000u);            /* 0x004EBE */
    } else {
        wr16(m, a1 + 0x0004u, 0xA02Eu);            /* 0x004E86 */
        wr16(m, a1 + 0x8004u, 0xA02Eu);            /* 0x004E8C */
        wr16(m, a1 + 0x0006u, 0x0018u);            /* 0x004E96 */
        wr16(m, a1 + 0x8006u, 0x0018u);            /* 0x004E9C */
    }
    v = (uint16_t)d0;
    v = (uint16_t)((v >> 3) | (v << 13));          /* 0x004EC8 ror.w #3,d0 */
    v = (uint16_t)(v | 0x0100u);                   /* 0x004ECA ori.w #$100,d0 */
    wr16(m, a0 + 0x000Au, v);                      /* 0x004ECE */
    wr16(m, a0 + 0x800Au, v);                      /* 0x004ED2 */
    wr16(m, a5 + 0x1CDEu, v);                      /* 0x004EDA */

    a0 = 0x600020u;                                /* 0x004EDE */
    wr16(m, a0 + 0x0002u, 0xFFFFu);                /* 0x004EE4 */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                /* 0x004EEA */
    wr16(m, a0 + 0x0004u, 0x5000u);                /* 0x004EF4 */
    wr16(m, a0 + 0x8004u, 0x5000u);                /* 0x004EFA */

    a0 = 0x603FF0u;                                /* 0x004F04 */
    wr16(m, a0 + 0x0000u, 0u);                     /* 0x004F0A */
    wr16(m, a0 + 0x8000u, 0u);                     /* 0x004F0E */
    wr16(m, a0 + 0x0004u, 0u);                     /* 0x004F18 */
    wr16(m, a0 + 0x8004u, 0u);                     /* 0x004F1E */
    wr16(m, a0 + 0x0006u, 0u);                     /* 0x004F28 */
    wr16(m, a0 + 0x8006u, 0u);                     /* 0x004F2E */
    wr16(m, a0 + 0x0008u, 0u);                     /* 0x004F38 */
    wr16(m, a0 + 0x8008u, 0u);                     /* 0x004F3E */
    wr16(m, a0 + 0x000Au, 0u);                     /* 0x004F48 */
    wr16(m, a0 + 0x800Au, 0u);                     /* 0x004F4E */
    wr16(m, a0 + 0x000Cu, 0x83FFu);                /* 0x004F58 */
    wr16(m, a0 + 0x800Cu, 0x8BFFu);                /* 0x004F5E */
    wr16(m, a0 + 0x000Eu, 0u);                     /* 0x004F68 */
    wr16(m, a0 + 0x800Eu, 0u);                     /* 0x004F6E */

    ea_508A(m, r);                                 /* 0x004F78 bsr.w $508a */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x004F7C movem.l (SP)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                             /* 0x004F80 rts */
}

int Ea_005100(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x005104u);                    /* 0x005100 jsr $4e38.w */
    ea_4E38(m, r);
    push_long(m, r, 0x005108u);                    /* 0x005104 jsr $5118.w */
    Ea_005118(m, r);
    /* 0x005108 trap #5: the capture's exit; the task body then waits for the
     * VBlank and loops at 0x5108 forever, so the translation stops here. */
    return 0;
}
