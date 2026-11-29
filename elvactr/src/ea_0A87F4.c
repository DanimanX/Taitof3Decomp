/* ROM 0x0A87F4: actor step handler.  It asks 0x0045E2 for the blocker/edge
 * result and re-arms the actor: when the result is "blocked" and the timer at
 * A0+6 has run out it forces that timer to 0x3B and installs script 0x0A8F2C;
 * otherwise it raises the 0x5E flag window, bumps the A4+0xCC cooldown and
 * installs 0x0A900A (or 0x0A8DC0 once the cooldown passed 0x258), then tail
 * jumps through 0x3FDE (jmp ([$14,A4])).
 *
 *   0A87F4  jsr $45e2.w ; cmpi.w #1,D0 ; bne 0A882E
 *   0A87FE  cmpi.w #$3C,$6(A0) ; blt 0A882A
 *   0A8806  bfset $5E(A4){4:1} ; move.w #$3B,$6(A0) ; clr.w $CC(A4)
 *           move.l #$A8F2C,$1C(A4) ; lea $34(A4),A0 ; move.l A0,$20(A4)
 *           clr.w $44(A4) ; jmp 0A882A
 *   0A882E  bfset $5E(A4){2:1} ; addq.w #2,$CC(A4) ; cmpi.w #$258,$CC(A4)
 *           bgt 0A8862 ; tst.w D0 ; beq 0A882A ; cmpi.w #2,D0 ; beq 0A882A
 *           move.l #$A900A,$1C(A4) ; lea $34(A4),A0 ; move.l A0,$20(A4)
 *           clr.w $44(A4) ; jmp 0A882A
 *   0A8862  clr.w $CC(A4) ; move.l #$A8DC0,$1C(A4) ; lea $34(A4),A0
 *           move.l A0,$20(A4) ; clr.w $44(A4)
 *   0A882A  jmp $3fde.w
 *
 * 0x003FDE is `jmp ([$14,A4])`, the object's step slot.  It either names a
 * handler directly (0x0A8A7A for this actor) or the shared 0x003FE4
 * trampoline, whose `jmp ([$18,A4])` reaches the current step body
 * (0x0A8BA4), the 0x003FF0 "retire the task" thunk (clr.l (A4) ; rts) or the
 * 0x003FEA epilogue (bsr $3FF4 ; bra $3FB6, which re-arms the task at A4+0).
 * A tail jump pushes no return address, so the chain's last rts pops ours. */
#include "ea_auto.h"

/* 0x003FDE: resolve the object's step slot and run the handler it names.
 * `entry_sp` is the SP at our entry; the chain's final rts pops the caller's
 * return address. */
static int tail_3fde(const f3mem_t *m, f3regs_t *r, uint32_t entry_sp)
{
    uint32_t a4 = r->a[4];
    uint32_t target = 0x00003FDEu;

    for (unsigned hop = 0; hop < 4u; ++hop) {
        if (target == 0x00003FDEu)
            target = rd32(m, a4 + 0x0014u);       /* 0x003FDE jmp ([$14,A4]) */
        else if (target == 0x00003FE4u)
            target = rd32(m, a4 + 0x0018u);       /* 0x003FE4 jmp ([$18,A4]) */
        else
            break;
    }

    switch (target) {
    case 0x000A8A7A:                              /* the object's step handler */
        return Ea_0A8A7A(m, r);
    case 0x000A8BA4:                              /* the body behind 0x3FE4 */
        return Ea_0A8BA4(m, r);
    case 0x00003FF0u:                             /* 0x003FF0 clr.l (A4) ; rts */
        return Ea_003FF0(m, r);
    case 0x00003FEAu: {
        /* 0x003FEA bsr.w $3ff4 ; 0x003FEE bra.w $3fb6 */
        push_long(m, r, 0x00003FEEu);             /* the bsr's return address */
        (void)Ea_003FF4(m, r);
        r->a[6] = 0x00003FBEu;                    /* 0x003FB6 lea $3fbe(pc),a6 */
        wr32(m, a4, r->a[6]);                     /* 0x003FBA move.l a6,(A4) */
        r->a[7] = entry_sp + 4u;                  /* 0x003FBC rts */
        return 0;
    }
    default:
        return -1;                                /* slot target not decompiled */
    }
}

int Ea_0A87F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t entry_sp = r->a[7];
    uint16_t d0, cooldown;

    push_long(m, r, 0x0A87F8u);                   /* 0x0A87F4 jsr $45e2.w */
    (void)Ea_0045E2(m, r);

    d0 = (uint16_t)r->d[0];                       /* 0x0A87F8 cmpi.w #$1,D0 */
    if (d0 != 1u) {                               /* 0x0A87FC bne -> 0A882E */
        /* 0x0A882E: the blocker test did not pass. */
        wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) | 0x20u)); /* bfset {2:1} */

        cooldown = (uint16_t)(rd16(m, a4 + 0x00CCu) + 2u); /* 0x0A8834 addq.w #2 */
        wr16(m, a4 + 0x00CCu, cooldown);
        if ((int16_t)cooldown > 0x0258) {         /* 0x0A8838 ; 0x0A883E bgt */
            wr16(m, a4 + 0x00CCu, 0u);            /* 0x0A8862 clr.w $CC(A4) */
            wr32(m, a4 + 0x001Cu, 0x000A8DC0u);   /* 0x0A8866 */
        } else {
            if (d0 == 0u)                         /* 0x0A8840 tst.w D0 ; beq */
                return tail_3fde(m, r, entry_sp); /* 0x0A882A jmp $3fde.w */
            if (d0 == 2u)                         /* 0x0A8844 ; 0x0A8848 beq */
                return tail_3fde(m, r, entry_sp); /* 0x0A882A jmp $3fde.w */
            wr32(m, a4 + 0x001Cu, 0x000A900Au);   /* 0x0A884A */
        }
    } else {
        /* 0x0A8800: the blocker test passed; is the actor's timer spent? */
        if ((int16_t)rd16(m, r->a[0] + 0x0006u) < 0x003C) /* 0x0A87FE ; 0x0A8804 blt */
            return tail_3fde(m, r, entry_sp);     /* 0x0A882A jmp $3fde.w */
        wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) | 0x08u)); /* bfset {4:1} */
        wr16(m, r->a[0] + 0x0006u, 0x003Bu);      /* 0x0A880C move.w #$3B,$6(A0) */
        wr16(m, a4 + 0x00CCu, 0u);                /* 0x0A8812 clr.w $CC(A4) */
        wr32(m, a4 + 0x001Cu, 0x000A8F2Cu);       /* 0x0A8816 */
    }

    r->a[0] = a4 + 0x0034u;                       /* 0x0A881E / 0A8852 / 0A886E lea */
    wr32(m, a4 + 0x0020u, r->a[0]);               /* 0x0A8822 / 0A8856 / 0A8872 */
    wr16(m, a4 + 0x0044u, 0u);                    /* 0x0A8826 / 0A885A / 0A8876 */

    return tail_3fde(m, r, entry_sp);             /* 0x0A882A / 0A885E / 0A887A */
}
