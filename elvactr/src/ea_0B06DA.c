/* ROM 0x0B06DA: decide the actor's next sub-state and tail-call it. 0x0B030A
 * says whether the actor may act at all (D0) and hands back a script id in
 * D1; D1 == -1 selects the "idle" gate, otherwise the +0xAC flag picks
 * 0x004540 (D0 = 0x10) or 0x004512 (D0 = 0xFFF0 / 0), and that gate's D0
 * picks the 0x0B0F8E or 0x0B0E22 body (with the A5-0x60CA flag suppressing
 * the former). The bit 0x5E(a4){12:1} marks "in the actor's own gate".
 *
 *   0B06DA  bsr.w $b030a ; tst.w d0 ; beq.w $b0772
 *   0B06E4  cmpi.w #$ffff, d1 ; beq.b $b073c
 *   0B06EA  bftst $5e(a4){12:1} ; bne $b06f8 ; bsr $b06ae ; tst.w d0 ; beq $b0720
 *   0B06F8  bfset $5e(a4){12:1} ; d1 = 1
 *   0B0702  jsr $4540 (D0 = $10) or jsr $4512 (D0 = $fff0) ; cmp #4
 *   0B073C  d1 = 0 ; jsr $4540 (D0 = 0) or jsr $4512 (D0 = 0) ; cmp #9
 *   0B0726  long[+0x1C] = 0x0B0F8E (or 0x0B0E22) ; +0x20 = A4+0x34 ; +0x44 = 0
 *   0B0772  bfclr $5e(a4){12:1}
 *   0B0778  jmp $3fde.w   ; 0x3FDE = jmp ([$14,a4]) ; 0x3FE4 = jmp ([$18,a4])
 *
 * The tail chain is the actor family's shared slot chain: the captured object
 * parks 0x0B06DA itself at +0x10 (so 0x3FD8 re-enters this step), 0x0B0A92 at
 * +0x14 and 0x0B0BE0 at +0x18. So 0x3FDE hops to 0x0B0A92 (probe 0x4466 /
 * 0x49F2, pick the next script or jmp $3fe4), which ends at 0x0B0BE0 -- the
 * actor tick that queues the 18-byte sprite record and re-arms (A4) = 0x3FBE.
 * 0x3FEA is "bsr 0x3FF4 ; bra 0x3FB6" (A6 = 0x3FBE, parked at (A4), then rts).
 * The chain's final rts pops our caller's return address, so A7 = entry SP + 4. */
#include "ea_auto.h"

/* bftst/bfset/bfclr on memory count the field from the MSB of the byte at the
 * adjusted address; {12:1} at $5e(a4) is bit 4 of the byte at A4+0x5F, and a
 * width-1 field touches that one byte only. */
static int bftst_mem1(const f3mem_t *m, uint32_t ea, unsigned off)
{
    return (rd8(m, ea + (off >> 3)) & (0x80u >> (off & 7u))) != 0u;
}

static void bfset_mem1(const f3mem_t *m, uint32_t ea, unsigned off)
{
    uint32_t a = ea + (off >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (off & 7u))));
}

static void bfclr_mem1(const f3mem_t *m, uint32_t ea, unsigned off)
{
    uint32_t a = ea + (off >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) & ~(0x80u >> (off & 7u))));
}

/* 0x0B0778 jmp $3fde.w: hop the object's dispatcher slots and run the handler
 * found there. 0x3FEA = bsr.w 0x3FF4 ; bra 0x3FB6 (re-arm: (A4) = 0x3FBE). */
static int tail_0B0778(const f3mem_t *m, f3regs_t *r, uint32_t entry_sp)
{
    uint32_t a4 = r->a[4];
    uint32_t target = 0x003FDEu;

    for (unsigned hop = 0; hop < 4u; ++hop) {
        if (target == 0x003FDEu)
            target = rd32(m, a4 + 0x0014u);
        else if (target == 0x003FE4u)
            target = rd32(m, a4 + 0x0018u);
        else if (target == 0x003FD8u)
            target = rd32(m, a4 + 0x0010u);
        else
            break;
    }

    switch (target) {
    case 0x003FEAu:                              /* bsr.w $3ff4 ; bra $3fb6 */
        push_long(m, r, 0x003FEEu);
        if (Ea_003FF4(m, r) < 0)
            return -1;
        r->a[6] = 0x003FBEu;                     /* 0x003FB6 lea.l $3fbe(pc),a6 */
        wr32(m, r->a[4] + 0x0000u, r->a[6]);     /* 0x003FBA move.l a6,(a4) */
        break;
    case 0x0B0A92u:                              /* probe, then jmp $3fe4 */
        if (Ea_0B0A92(m, r) < 0)
            return -1;
        break;
    case 0x0B0BE0u:                              /* the actor's tick (queues it) */
        if (Ea_0B0BE0(m, r) < 0)
            return -1;
        break;
    case 0x003FF4u:                              /* the sprite/physics body */
        if (Ea_003FF4(m, r) < 0)
            return -1;
        break;
    case 0x003FF0u:                              /* clr.l (a4) ; rts */
        if (Ea_003FF0(m, r) < 0)
            return -1;
        break;
    case 0x0A8A7Au:
        if (Ea_0A8A7A(m, r) < 0)
            return -1;
        break;
    case 0x0A8BA4u:
        if (Ea_0A8BA4(m, r) < 0)
            return -1;
        break;
    default:
        return -1;                               /* handler not decompiled */
    }

    r->a[7] = entry_sp + 4u;                     /* the chain's final rts */
    return 0;
}

int Ea_0B06DA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t entry_sp = r->a[7];
    uint32_t a4;

    push_long(m, r, 0x0B06DEu);                  /* 0x0B06DA bsr.w $b030a */
    if (Ea_0B030A(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[0] == 0u)                 /* 0x0B06DE tst.w d0 */
        goto L_0B0772;                           /* 0x0B06E0 beq.w */

    if ((uint16_t)r->d[1] == 0xFFFFu)            /* 0x0B06E4 cmpi.w #$ffff,d1 */
        goto L_0B073C;                           /* 0x0B06E8 beq.b */

    a4 = r->a[4];
    if (bftst_mem1(m, a4 + 0x005Eu, 12u))        /* 0x0B06EA bftst {12:1} */
        goto L_0B06F8;                           /* 0x0B06F0 bne.b */

    push_long(m, r, 0x0B06F4u);                  /* 0x0B06F2 bsr.b $b06ae */
    if (Ea_0B06AE(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[0] == 0u)                 /* 0x0B06F4 tst.w d0 */
        goto L_0B0720;                           /* 0x0B06F6 beq.b */

L_0B06F8:
    a4 = r->a[4];
    bfset_mem1(m, a4 + 0x005Eu, 12u);            /* 0x0B06F8 bfset {12:1} */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0001u; /* 0x0B06FE move.w #1,d1 */

    if (rd16(m, a4 + 0x00ACu) == 0u)             /* 0x0B0702 tst.w $ac(a4) */
        goto L_0B0712;                           /* 0x0B0706 beq.b */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0010u; /* 0x0B0708 move.w #$10,d0 */
    push_long(m, r, 0x0B0710u);                  /* 0x0B070C jsr $4540.w */
    if (Ea_004540(m, r) < 0)
        return -1;
    goto L_0B071A;                               /* 0x0B0710 bra.b */

L_0B0712:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFF0u; /* 0x0B0712 move.w #$fff0,d0 */
    push_long(m, r, 0x0B0716u);                  /* 0x0B0716 jsr $4512.w */
    if (Ea_004512(m, r) < 0)
        return -1;

L_0B071A:
    if ((int16_t)(uint16_t)r->d[0] < 4)          /* 0x0B071A cmpi.w #4,d0 */
        goto L_0B0778;                           /* 0x0B071E blt.b */

L_0B0720:
    a4 = r->a[4];
    if (rd16(m, r->a[5] - 0x60CAu) == 0u)        /* 0x0B0720 tst.w -$60ca(a5) */
        goto L_0B075E;                           /* 0x0B0724 beq.b */

    wr32(m, a4 + 0x001Cu, 0x000B0F8Eu);          /* 0x0B0726 move.l #$b0f8e,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                      /* 0x0B072E lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x0B0732 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                   /* 0x0B0736 clr.w $44(a4) */
    goto L_0B0778;                               /* 0x0B073A bra.b */

L_0B073C:
    a4 = r->a[4];
    r->d[1] &= 0xFFFF0000u;                      /* 0x0B073C move.w #0,d1 */

    if (rd16(m, a4 + 0x00ACu) == 0u)             /* 0x0B0740 tst.w $ac(a4) */
        goto L_0B0750;                           /* 0x0B0744 beq.b */

    r->d[0] &= 0xFFFF0000u;                      /* 0x0B0746 move.w #0,d0 */
    push_long(m, r, 0x0B074Eu);                  /* 0x0B074A jsr $4540.w */
    if (Ea_004540(m, r) < 0)
        return -1;
    goto L_0B0758;                               /* 0x0B074E bra.b */

L_0B0750:
    r->d[0] &= 0xFFFF0000u;                      /* 0x0B0750 move.w #0,d0 */
    push_long(m, r, 0x0B0754u);                  /* 0x0B0754 jsr $4512.w */
    if (Ea_004512(m, r) < 0)
        return -1;

L_0B0758:
    if ((int16_t)(uint16_t)r->d[0] < 9)          /* 0x0B0758 cmpi.w #9,d0 */
        goto L_0B0772;                           /* 0x0B075C blt.b */

L_0B075E:
    a4 = r->a[4];
    wr32(m, a4 + 0x001Cu, 0x000B0E22u);          /* 0x0B075E move.l #$b0e22,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                      /* 0x0B0766 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x0B076A move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                   /* 0x0B076E clr.w $44(a4) */

L_0B0772:
    a4 = r->a[4];
    bfclr_mem1(m, a4 + 0x005Eu, 12u);            /* 0x0B0772 bfclr {12:1} */

L_0B0778:
    return tail_0B0778(m, r, entry_sp);          /* 0x0B0778 jmp $3fde.w */
}
