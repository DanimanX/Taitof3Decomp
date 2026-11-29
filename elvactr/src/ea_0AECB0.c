/* ROM 0x0AECB0: re-seed an object's state block (clear status bits 0-2 of the
 * byte at A4+0x5E, zero the words at A4+0x8C/0x90/0x94, A4+0x56 = -1), install
 * the script block at A4+0x1C ($AF542, or $AF530 with A4+0x46 moved back by 8
 * when bit 11 of A4+0x5E is clear), then fall into the shared object-update
 * tail at 0x3F92: bump the A5+0x9F2A/0x9F2C counter pair, install the 0x4D70
 * vtable and re-arm the update chain with 0x3FBE stored at (A4).
 *
 * Post registers: A0 = A4+0x34, A6 = 0x3FBE, D2 low word = $(9f2a,a5) - $(9f2c,a5)
 * = 0x401F2A - 0x401F2C (only when (int16_t)A4+0x5C >= 0), SP popped by one rts. */
#include "ea_auto.h"

/* 0x4D70: install the four update handlers at A4+0x0C..0x18 and clear the five
 * words at A4+0x70..0x78. Called by jsr, so it pops its return address. */
static void ea_4D70_init(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    wr32(m, a4 + 0x0Cu, 0x00003FD8u);              /* 0x004D70 */
    wr32(m, a4 + 0x10u, 0x00003FDEu);              /* 0x004D76 */
    wr32(m, a4 + 0x14u, 0x00003FE4u);              /* 0x004D7C */
    wr32(m, a4 + 0x18u, 0x00003FEAu);              /* 0x004D82 */
    wr16(m, a4 + 0x70u, 0u);                       /* 0x004D88 */
    wr16(m, a4 + 0x72u, 0u);                       /* 0x004D8C */
    wr16(m, a4 + 0x74u, 0u);                       /* 0x004D90 */
    wr16(m, a4 + 0x76u, 0u);                       /* 0x004D94 */
    wr16(m, a4 + 0x78u, 0u);                       /* 0x004D98 */
    r->a[7] += 4u;                                 /* 0x004D9C rts */
}

int Ea_0AECB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2];
    uint8_t b;
    uint16_t v;

    /* 0x0AECB0..0x0AECC0: bfclr $5e(A4){1:1}, {0:1}, {2:1} -- bits 0/1/2 of a
     * memory bitfield count from the MSB of the byte at A4+0x5E. */
    b = rd8(m, a4 + 0x5Eu);
    wr8(m, a4 + 0x5Eu, (uint8_t)(b & 0x1Fu));

    wr16(m, a4 + 0x8Cu, 0u);                       /* 0x0AECC2 clr.w $8c(a4) */
    wr16(m, a4 + 0x90u, 0u);                       /* 0x0AECC6 clr.w $90(a4) */
    wr16(m, a4 + 0x94u, 0u);                       /* 0x0AECCA clr.w $94(a4) */
    wr16(m, a4 + 0x56u, 0xFFFFu);                  /* 0x0AECCE move.w #$ffff,$56(a4) */

    /* 0x0AECD4 bftst $5e(A4){11:1} -- bit 11 is bit 3 of the byte at A4+0x5F. */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u) {
        wr32(m, a4 + 0x1Cu, 0x000AF542u);          /* 0x0AECDC */
    } else {
        wr32(m, a4 + 0x1Cu, 0x000AF530u);          /* 0x0AECE6 */
        v = (uint16_t)(rd16(m, a4 + 0x46u) - 8u);  /* 0x0AECEE addi.w #$fff8,$46(a4) */
        wr16(m, a4 + 0x46u, v);
    }

    /* 0x0AECF4 jmp $3f92.w -- shared end-of-update tail. The two counters are
     * reached with d16 = $9F2A / $9F2C, which are NEGATIVE signed offsets:
     * $9F2A(a5) = 0x408000-0x60D6 = 0x401F2A, $9F2C(a5) = 0x401F2C. */
    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0) {
        /* 0x3F96 blt.b 0x3FA2 */
        wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u)); /* 0x3FA2 addq.w $9f2c(a5) */
    } else {
        v = (uint16_t)(rd16(m, a5 - 0x60D6u) - rd16(m, a5 - 0x60D4u)); /* 0x3F98..0x3F9C */
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)v;
    }
    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u)); /* 0x3FA6 addq.w $9f2a(a5) */

    push_long(m, r, 0x00003FAEu);                  /* 0x3FAA jsr $4d70.w */
    ea_4D70_init(m, r, a4);

    r->a[0] = a4 + 0x34u;                          /* 0x3FAE lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x3FB2 move.l a0,$20(a4) */
    r->a[6] = 0x00003FBEu;                         /* 0x3FB6 lea $6(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                  /* 0x3FBA move.l a6,(a4) */

    r->d[2] = d2;
    r->a[7] = sp + 4u;                             /* 0x3FBC rts pops our caller's PC */
    return 0;
}
