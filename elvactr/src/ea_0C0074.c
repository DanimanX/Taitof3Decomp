/* ROM 0x0C0074: player/panel "action pending?" predicate.  When the signed
 * word A4+0x106 is positive the routine TAIL-JUMPS (bgt.w) into the shared
 * test block at 0x0C2A48, which returns 0 or -1 in D0; otherwise it returns 0.
 * It writes no memory and changes only D0 (and D1 in the two slot loops).
 *
 *   0C0074  tst.w $106(a4)
 *   0C0078  bgt.w $c2a48
 *   0C007C  moveq #0,d0
 *   0C007E  rts
 *
 * 0x0C2A48 (the tail-jump target, entered with the caller's return address
 * still on the stack, so its rts pops it):
 *   0C2A48  tst.w $80(a4) ; beq.b 0C2A68
 *   0C2A4E  bftst ([$9c,a4],$20){9:1}  ; beq.b 0C2A68
 *   0C2A5A  bftst ([$9c,a4],$20){12:1} ; bne.w 0C28E4 (moveq #0,d0)
 *           -- memory-indirect post-indexed EA: EA = *(A4+0x9C) + 0x20, the
 *              cell record whose +0x20 long holds the flags (bit 9 = 0x40 of
 *              byte EA+1, bit 12 = 0x08 of byte EA+1).
 *   0C2A68  move.l $38(a4),d0 ; beq.w 0C28E8 (moveq #-1,d0)
 *   0C2A70  tst.w d0 ; beq.w 0C2A9E  (low word 0 -> the bit-4 slot loop)
 *   0C2A76  swap d0 ; tst.w d0 ; bne.w 0C28E4 (moveq #0,d0)
 *   0C2A7E  D1 = -4 ; D0 = (word)$c(a4)
 *   0C2A84  D0 += D1                     <- executed ONCE, the loop back edge
 *   0C2A86  andi.w #$1E,d0               <- is the andi (0x0C2A98 ble.b 0C2A86),
 *   0C2A8A  btst.b #5,$e(a4,D0.w)          so the three probes are
 *   0C2A90  bne.w 0C28E8 (moveq #-1,d0)     (wC-4)&0x1E, +2, +4
 *   0C2A94  addq.w #2,d0 ; addq.w #2,d1
 *   0C2A98  ble.b 0C2A86   (D1.w = -4 -> -2 -> 0 -> 2: three probes, and
 *           moveq #-4 sets the whole register, so the .w adds leave D1
 *           sign-filled, 0xFFFFFFFC / 0xFFFFFFFE / 0xFFFF0000 / 0xFFFF0002)
 *   0C2A9A  moveq #0,d0 ; rts
 *   0C2A9E  the same loop with btst.b #4 (bit 4 of the slot byte)
 *   0C2ABA  moveq #0,d0 ; rts
 */
#include "ea_auto.h"

/* .w ops on a long field touch only its low word. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x0C2A48: the shared test block.  Only D0/D1 are left modified. */
static void ea_0C2A48(const f3mem_t *m, uint32_t a4, uint32_t *pd0, uint32_t *pd1)
{
    uint32_t d0 = *pd0, d1 = *pd1, ea;

    if (rd16(m, a4 + 0x0080u) != 0u) {                  /* 0x0C2A48 tst.w $80(a4) */
        ea = rd32(m, a4 + 0x009Cu) + 0x20u;             /* 0x0C2A4E memory-indirect EA */
        if ((rd8(m, ea + 1u) & 0x40u) != 0u) {          /* bftst {9:1} ; beq.b 0C2A68 */
            if ((rd8(m, ea + 1u) & 0x08u) != 0u) {      /* 0x0C2A5A bftst {12:1} ; bne.w */
                d0 = 0u;                                /* 0x0C28E4 moveq #0,d0 */
                goto out;
            }
        }
    }

    d0 = rd32(m, a4 + 0x0038u);                         /* 0x0C2A68 move.l $38(a4),d0 */
    if (d0 == 0u) {                                     /* 0x0C2A6C beq.w 0C28E8 */
        d0 = 0xFFFFFFFFu;                               /* 0x0C28E8 moveq #-1,d0 */
        goto out;
    }
    if ((uint16_t)d0 == 0u)                             /* 0x0C2A70 tst.w d0 ; beq.w 0C2A9E */
        goto slots_bit4;

    d0 = (d0 << 16) | (d0 >> 16);                       /* 0x0C2A76 swap d0 */
    if ((uint16_t)d0 != 0u) {                           /* 0x0C2A78 tst.w d0 ; bne.w 0C28E4 */
        d0 = 0u;
        goto out;
    }

    /* 0x0C2A7E..0x0C2A9C: probe the slot bytes A4+0xE+((word)(0xC+D1)&0x1E)
     * for bit 5; ble.b loops while D1.w <= 0. */
    d1 = 0xFFFFFFFCu;                                   /* moveq #-4,d1 */
    d0 = wset(d0, rd16(m, a4 + 0x000Cu));               /* move.w $c(a4),d0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1));  /* 0x0C2A84 add.w d1,d0 */
    for (;;) {
        d0 = wset(d0, (uint16_t)((uint16_t)d0 & 0x1Eu));         /* andi.w #$1e,d0 */
        if ((rd8(m, a4 + 0x000Eu + ((uint16_t)d0 & 0xFFu)) & 0x20u) != 0u) {
            d0 = 0xFFFFFFFFu;                           /* 0x0C2A90 btst.b #5 ; bne.w 0C28E8 */
            goto out;
        }
        d0 = wset(d0, (uint16_t)((uint16_t)d0 + 2u));   /* addq.w #2,d0 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 + 2u));   /* addq.w #2,d1 */
        if ((int16_t)(uint16_t)d1 > 0)                  /* 0x0C2A98 ble.b 0C2A86 */
            break;
    }
    d0 = 0u;                                            /* 0x0C2A9A moveq #0,d0 */
    goto out;

slots_bit4:                                             /* 0x0C2A9E..0x0C2ABC */
    d1 = 0xFFFFFFFCu;                                   /* 0x0C2A9E moveq #-4,d1 */
    d0 = wset(d0, rd16(m, a4 + 0x000Cu));               /* move.w $c(a4),d0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1));  /* 0x0C2AA4 add.w d1,d0 */
    for (;;) {
        d0 = wset(d0, (uint16_t)((uint16_t)d0 & 0x1Eu));         /* andi.w #$1e,d0 */
        if ((rd8(m, a4 + 0x000Eu + ((uint16_t)d0 & 0xFFu)) & 0x10u) != 0u) {
            d0 = 0xFFFFFFFFu;                           /* 0x0C2AB0 btst.b #4 ; bne.w 0C28E8 */
            goto out;
        }
        d0 = wset(d0, (uint16_t)((uint16_t)d0 + 2u));
        d1 = wset(d1, (uint16_t)((uint16_t)d1 + 2u));
        if ((int16_t)(uint16_t)d1 > 0)
            break;
    }
    d0 = 0u;                                            /* 0x0C2ABA moveq #0,d0 */

out:
    *pd0 = d0;
    *pd1 = d1;
}

int Ea_0C0074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    if ((int16_t)rd16(m, a4 + 0x0106u) > 0) {           /* 0x0C0074 tst.w $106(a4) ; bgt.w */
        ea_0C2A48(m, a4, &d0, &d1);
    } else {
        d0 = 0u;                                        /* 0x0C007C moveq #0,d0 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                  /* the block's rts pops the caller's PC */
    return 0;
}
