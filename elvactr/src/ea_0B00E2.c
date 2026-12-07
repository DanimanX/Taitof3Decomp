/* ROM 0x0B00E2: reset the object at A4 — clear the word at +0x52 and bit 13 of
 * the word at +0x5E, ask the selector at 0x0045B2 (verdict in D0) and pick the
 * next task routine: 0x0B0FF4 when it returns 1, otherwise 0x0B0DE0.  Both
 * paths point A0 and the +0x20 field at A4+0x34 and clear the word at +0x44. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

int Ea_0B00E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0;

    /* 0x0B00E2 clr.w $52(a4) */
    wr16(m, a4 + 0x0052u, 0u);

    /* 0x0B00E6 bfclr $5e(a4){13:1}: bit 13 counts from the MSB of the byte at
     * a4+0x5E, i.e. bit 5 (mask 0x04) of the byte at a4+0x5F. */
    wr8(m, a4 + 0x005Fu, (uint8_t)(rd8(m, a4 + 0x005Fu) & ~0x04u));

    /* 0x0B00EC jsr $45B2.w */
    push_long(m, r, 0x0B00F0u);
    if (Ea_0045B2(m, r) != 0) return -1;
    d0 = r->d[0];                  /* the verified routine already left the verdict */
    r->d[0] = d0;

    /* 0x0B00F0 cmpi.w #$1,d0 ; 0x0B00F4 bne.b $0B010C */
    if ((d0 & 0xFFFFu) == 1u) {
        /* 0x0B00F6 move.l #$B0FF4,$1C(a4) */
        wr32(m, a4 + 0x001Cu, 0x000B0FF4u);
        /* 0x0B00FE lea.l $34(a4),a0 */
        a0 = a4 + 0x0034u;
        r->a[0] = a0;
        /* 0x0B0102 move.l a0,$20(a4) */
        wr32(m, a4 + 0x0020u, a0);
        /* 0x0B0106 clr.w $44(a4) */
        wr16(m, a4 + 0x0044u, 0u);
        r->a[7] = sp + 4u;         /* 0x0B010A rts */
        return 0;
    }

    /* 0x0B010C bfclr $5e(a4){5:1}: bit 5 from the MSB of the byte at a4+0x5E,
     * i.e. mask 0x04 of that byte (word mask 0x0400 at +0x5E). */
    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & ~0x04u));

    /* 0x0B0112 move.l #$B0DE0,$1C(a4) */
    wr32(m, a4 + 0x001Cu, 0x000B0DE0u);
    /* 0x0B011A lea.l $34(a4),a0 */
    a0 = a4 + 0x0034u;
    r->a[0] = a0;
    /* 0x0B011E move.l a0,$20(a4) */
    wr32(m, a4 + 0x0020u, a0);
    /* 0x0B0122 clr.w $44(a4) */
    wr16(m, a4 + 0x0044u, 0u);
    r->a[7] = sp + 4u;             /* 0x0B0126 rts */
    return 0;
}
