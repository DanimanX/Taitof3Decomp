/* ROM 0x157FFC: reset an object (A4) to its "leave" state. It clears +0xBA,
 * sets bit 14 of the flag word at +0x5E, clears +0x4E/+0xAC, sets +0x56 = 1,
 * releases the object block linked at +4 (0x0A6954), clears +4, installs the
 * state handler 0x1580E4 at +0x1C with +0x20 = A4+0x34 and +0x44 = 0, then
 * tail-jumps to 0x3A4A (the object's despawn transition):
 *
 *   157FFC  word 0 -> +0xBA ; bfset $5e(a4){14:1} ; word 0 -> +0x4E
 *   15800E  word 0 -> +0xAC ; word 1 -> +0x56 ; jsr $0A6954
 *   158020  long 0 -> +0x04 ; long 0x1580E4 -> +0x1C
 *   158030  A0 = A4+0x34 ; +0x20 = A0 ; word 0 -> +0x44 ; jmp $3A4A.l
 *
 * 0x0A6954 pushes the block at A4+4 onto the free list at A5-0xAE8:
 *   0A6954  d0 = long[+4] ; if d0 == 0 rts
 *   0A695A  a1 = d0 ; a0 = long[A5-0xAE8] ; long[a0-4] = a1
 *   0A6962  long[A5-0xAE8] = a0-4 ; byte 0 -> +0x13(a1) ; long 0 -> +4 */
#include "ea_auto.h"

/* ROM 0x0A6954: return the block at A4+4 to the free list at A5-0xAE8. */
static void ea_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp0 = r->a[7];
    uint32_t d0, a0, a1;

    d0 = rd32(m, a4 + 0x04u);                          /* 0x0A6954 move.l $4(a4),d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                    /* 0x0A6958 beq -> 0x0A6974 rts */
        r->a[7] = sp0 + 4u;
        return;
    }
    a1 = d0;                                           /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, r->a[5] - 0x0AE8u);                   /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;                                          /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, r->a[5] - 0x0AE8u, a0);                    /* 0x0A6962 move.l a0,-$ae8(a5) */
    wr8(m, a1 + 0x13u, 0u);                            /* 0x0A6966 move.b #0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                           /* 0x0A696C move.l #0,$4(a4) */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp0 + 4u;                                /* 0x0A6974 rts */
}

int Ea_157FFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;

    wr16(m, a4 + 0xBAu, 0u);                           /* 0x157FFC move.w #0,$ba(a4) */
    b = (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u);         /* 0x158002 bfset {14:1} */
    wr8(m, a4 + 0x5Fu, b);
    wr16(m, a4 + 0x4Eu, 0u);                           /* 0x158008 move.w #0,$4e(a4) */
    wr16(m, a4 + 0xACu, 0u);                           /* 0x15800E move.w #0,$ac(a4) */
    wr16(m, a4 + 0x56u, 1u);                           /* 0x158014 move.w #1,$56(a4) */

    push_long(m, r, 0x00158020u);                      /* 0x15801A jsr $a6954.l */
    ea_0A6954(m, r);

    wr32(m, a4 + 0x04u, 0u);                           /* 0x158020 move.l #0,$4(a4) */
    wr32(m, a4 + 0x1Cu, 0x001580E4u);                  /* 0x158028 */
    r->a[0] = a4 + 0x34u;                              /* 0x158030 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x158034 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x158038 clr.w $44(a4) */
    return 0;                                          /* 0x15803C jmp $3a4a.l */
}
