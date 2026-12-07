/* ROM 0x0A83D8: per-frame update of the object at A4.  Calls 0x45B2 which
 * probes the tile ahead of the object and returns the result in D0; on a clear
 * probe (D0.w <= 0) the object re-arms with the script pointer 0xA8D9C, on a
 * hit it moves the object by the box offsets at A0+0x18 / A0+0x1A (A0 as the
 * probe left it) and then runs its 4-frame animation counter at A4+0x94.
 *
 *   0A83D8  jsr $45b2.w ; tst.w D0 ; bgt 0A83E2 ; bra 0A8458
 *   0A83E2  D0 = (A0+0x18).w ; A4+0x46 += D0.w
 *   0A83EA  D0 = (A0+0x1A).w ; A4+0x4A += D0.w
 *   0A83F2  bfset  A4+0x5E{4:1}
 *   0A83F8  tst.w D0 ; bne 0A8440
 *   0A83FC  bftst A4+0x5E{13:1} ; bne 0A843C
 *   0A8404  A4+0x94 += 1 ; if (A4+0x94).w <= 0x1E -> 0A843C
 *   0A8410  bftst A4+0x5E{0:1} ; bne 0A843C
 *   0A8418  bfclr A4+0x5E{2:1} ; bfclr A4+0x5E{4:1} ; clr.w A4+0x94
 *   0A8428  A4+0x1C = 0xA9034 ; A0 = A4+0x34 ; A4+0x20 = A0 ; clr.w A4+0x44
 *   0A843C  jmp 0x3FD8
 *   0A8440  A4+0x94 += 1 ; if (A4+0x94).w <= 4 -> 0A8454
 *   0A844C  clr.w A4+0x94 ; bsr 0A827A
 *   0A8454  jmp 0x3FD8
 *   0A8458  A4+0x1C = 0xA8D9C ; A0 = A4+0x34 ; A4+0x20 = A0 ; clr.w A4+0x44
 *   0A846C  jmp 0x3FD8
 *
 * 0x3FD8 is the object's step slot, `jmp ([0x10,A4])`; on this object it holds
 * 0x0A88CE, which is entered with the stack untouched (tail jump, no return
 * address pushed) and pops the caller's return address itself.
 *
 * Memory bitfield ops use a byte operand at A4+0x5E, bit 0 = its MSB, so
 * {0:1}=0x80, {2:1}=0x20, {4:1}=0x08 in byte 0x5E and {13:1}=0x04 in 0x5F.
 * Only Work RAM at the object and A0/D0 change. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* 0x0A827A: clear the "blocked" bits 7 and 6 of the byte at A4+0x5E. */
static void ea_0A827A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & (uint8_t)~0x01u)); /* 0x0A827A bfclr {7:1} */
    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & (uint8_t)~0x02u)); /* 0x0A8280 bfclr {6:1} */
}

/* 0x003FD8: `jmp ([0x10,A4])`, the object's step slot. */
static int ea_tail_3fd8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x0010u);

    switch (target) {
    case 0x0A88CEu: return Ea_0A88CE(m, r);
    default: return -1;
    }
}

static int ea_0a83d8_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a4;
    uint16_t d0w, v;
    uint8_t b;

    /* 0x0A83D8 jsr $45b2.w */
    push_long(m, r, 0x0A83DCu);
    if (Ea_0045B2(m, r) != 0) ea_callee_bailed = 1;

    /* 0x0A83DC tst.w d0 ; bgt 0A83E2 ; bra 0A8458 */
    if ((int16_t)(r->d[0] & 0xFFFFu) > 0) {
        a0 = r->a[0];
        a4 = r->a[4];

        /* 0x0A83E2 move.w 0x18(A0),D0 ; add.w D0,0x46(A4) */
        d0w = rd16(m, a0 + 0x0018u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + d0w));

        /* 0x0A83EA move.w 0x1A(A0),D0 ; add.w D0,0x4A(A4) */
        d0w = rd16(m, a0 + 0x001Au);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + d0w));

        /* 0x0A83F2 bfset {4:1} on byte 0x5E(A4) */
        b = rd8(m, a4 + 0x005Eu);
        wr8(m, a4 + 0x005Eu, (uint8_t)(b | 0x08u));

        /* 0x0A83F8 tst.w d0 ; bne 0A8440 */
        if (d0w != 0) {
            /* 0x0A8440 addq.w #1,0x94(A4) ; cmpi.w #4,0x94(A4) ; ble 0A8454 */
            v = (uint16_t)(rd16(m, a4 + 0x0094u) + 1u);
            wr16(m, a4 + 0x0094u, v);
            if ((int16_t)v > 4) {
                /* 0x0A844C clr.w 0x94(A4) ; bsr 0A827A */
                wr16(m, a4 + 0x0094u, 0u);
                push_long(m, r, 0x0A8454u);
                ea_0A827A(m, r);
            }
            /* 0x0A8454 jmp 0x3FD8 */
        } else {
            /* 0x0A83FC bftst {13:1} = byte 0x5F bit 2 ; bne 0A843C */
            if ((rd8(m, a4 + 0x005Fu) & 0x04u) == 0u) {
                /* 0x0A8404 addq.w #1,0x94(A4) ; cmpi.w #0x1E ; ble 0A843C */
                v = (uint16_t)(rd16(m, a4 + 0x0094u) + 1u);
                wr16(m, a4 + 0x0094u, v);
                if ((int16_t)v > 0x1E) {
                    /* 0x0A8410 bftst {0:1} = byte 0x5E bit 7 ; bne 0A843C */
                    if ((rd8(m, a4 + 0x005Eu) & 0x80u) == 0u) {
                        /* 0x0A8418 bfclr {2:1} ; bfclr {4:1} ; clr.w 0x94(A4) */
                        b = rd8(m, a4 + 0x005Eu);
                        wr8(m, a4 + 0x005Eu, (uint8_t)(b & (uint8_t)~0x20u));
                        b = rd8(m, a4 + 0x005Eu);
                        wr8(m, a4 + 0x005Eu, (uint8_t)(b & (uint8_t)~0x08u));
                        wr16(m, a4 + 0x0094u, 0u);

                        /* 0x0A8428 A4+0x1C = 0xA9034 */
                        wr32(m, a4 + 0x001Cu, 0x000A9034u);
                        /* 0x0A8430 lea 0x34(A4),A0 ; 0x0A8434 A4+0x20 = A0 */
                        r->a[0] = a4 + 0x0034u;
                        wr32(m, a4 + 0x0020u, r->a[0]);
                        /* 0x0A8438 clr.w 0x44(A4) */
                        wr16(m, a4 + 0x0044u, 0u);
                    }
                }
            }
            /* 0x0A843C jmp 0x3FD8 */
        }
    } else {
        a4 = r->a[4];

        /* 0x0A8458 A4+0x1C = 0xA8D9C */
        wr32(m, a4 + 0x001Cu, 0x000A8D9Cu);
        /* 0x0A8460 lea 0x34(A4),A0 ; 0x0A8464 A4+0x20 = A0 */
        r->a[0] = a4 + 0x0034u;
        wr32(m, a4 + 0x0020u, r->a[0]);
        /* 0x0A8468 clr.w 0x44(A4) */
        wr16(m, a4 + 0x0044u, 0u);
        /* 0x0A846C jmp 0x3FD8 */
    }

    return ea_tail_3fd8(m, r);          /* 0x0A843C / 0x0A8454 / 0x0A846C */
}

/* 0x0A83D8 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0A83D8(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    const uint32_t sp = r->a[7];
    int rc = ea_0a83d8_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    { int ea_rc = (rc); return ea_callee_bailed ? -1 : ea_rc; }
}
