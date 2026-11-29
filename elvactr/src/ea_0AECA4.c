/* ROM 0x0AECA4: start script of the actor type 0x25 (set 0x0A62A2[36]).
 * Called by the spawner 0x003E90 with A4 = a freshly blanked 0x100-byte
 * block whose +0x46/+0x4A origin, +0x5A type id (0x25) and +0x5C spawn word
 * are staged. It flags the object as a subordinate (bit 11 of the +0x5E
 * control field), rewrites +0x5A to state 0x0A, clears control bits 0-2 and
 * the +0x8C/+0x90/+0x94 words, arms the +0x56 timer to -1, points +0x1C at
 * the 0xAF542 script and then jumps into the shared arming tail 0x003F92
 * (fixed handler slots 0xC..0x18, +0x20 = A4+0x34, tick function 0x3FBE),
 * whose rts returns to our caller. 0x003F92 also bumps the live-object
 * counters at A5-0x60D6 and, for a negative +0x5C, A5-0x60D4.
 *
 *   0AECA4  bfset $5e(a4){11:1}                      ; 0x10 in byte +0x5F
 *   0AECAA  move.w #$a,$5a(a4)
 *   0AECB0  bfclr {1:1} ; bfclr {0:1} ; bfclr {2:1}  ; +0x5E bits 0x40/0x80/0x20
 *   0AECC2  clr.w +0x8C ; +0x90 ; +0x94
 *   0AECCE  move.w #$ffff,$56(a4)
 *   0AECD4  bftst {11:1} ; beq 0AECE6   ; just set -> always the 0AF542 arm
 *   0AECDC  move.l #$af542,$1c(a4)
 *   0AECF4  jmp $3f92.w
 *
 * 0x003F92: tst.w +0x5C / blt -> addq.w #$1,A5-0x60D4 (sub-object count),
 * else D2.w = (A5-0x60D6) - (A5-0x60D4); always addq.w #$1,A5-0x60D6;
 * jsr 0x004D70 (Ea_004D70); A0 = +0x34 pointer into +0x20; (A4) = 0x3FBE.
 *
 * A4/A5 are the inputs; A0 and A6 are outputs, D2 only on the >= 0 arm. */
#include "ea_auto.h"

int Ea_0AECA4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d2 = r->d[2];

    /* 0x0AECA4 bfset $5e(a4){11:1}: bit 11 of the field at +0x5E is 0x10 of
     * the second byte (bit 0 = MSB of the byte at +0x5E). */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x10u));
    wr16(m, a4 + 0x5Au, 0x000Au);                  /* 0x0AECAA move.w #$a,$5a(a4) */
    /* 0x0AECB0/0x0AECB6/0x0AECBC bfclr {1:1} {0:1} {2:1} on +0x5E */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x80u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x20u));
    wr16(m, a4 + 0x8Cu, 0u);                       /* 0x0AECC2 clr.w +0x8C */
    wr16(m, a4 + 0x90u, 0u);                       /* 0x0AECC6 clr.w +0x90 */
    wr16(m, a4 + 0x94u, 0u);                       /* 0x0AECCA clr.w +0x94 */
    wr16(m, a4 + 0x56u, 0xFFFFu);                  /* 0x0AECCE move.w #$ffff,$56(a4) */

    /* 0x0AECD4 bftst {11:1} ; 0x0AECDA beq 0AECE6 -- already set above, so the
     * 0xAF542 arm is taken and the 0xAF530 / +0x46-8 arm at 0x0AECE6 is dead. */
    wr32(m, a4 + 0x1Cu, 0x000AF542u);              /* 0x0AECDC move.l #$af542,$1c(a4) */

    /* 0x0AECF4 jmp $3f92.w -- shared arming tail, its rts pops our return PC. */
    /* 0x003F92 tst.w $5c(a4) ; 0x003F96 blt.b 0x003FA2 */
    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0) {
        /* 0x003FA2 addq.w #$1,-$60d4(a5) */
        wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u));
    } else {
        /* 0x003F98 move.w -$60d6(a5),d2 ; 0x003F9C sub.w -$60d4(a5),d2 */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a5 - 0x60D6u);
        d2 = (d2 & 0xFFFF0000u)
             | (uint16_t)((uint16_t)d2 - rd16(m, a5 - 0x60D4u));
        r->d[2] = d2;
    }
    /* 0x003FA6 addq.w #$1,-$60d6(a5) */
    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u));

    push_long(m, r, 0x00003FAEu);                  /* 0x003FAA jsr $4d70.w */
    Ea_004D70(m, r);                               /* pops that return PC */

    r->a[0] = a4 + 0x34u;                          /* 0x003FAE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x003FB2 move.l a0,$20(a4) */
    r->a[6] = 0x00003FBEu;                         /* 0x003FB6 lea.l $3fbe(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                  /* 0x003FBA move.l a6,(a4) */

    r->a[7] = r->a[7] + 4u;                        /* 0x003FBC rts */
    return 0;
}
