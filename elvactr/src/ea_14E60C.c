/* ROM 0x14E60C: flush up to three queued "effect request" words (A5+0x3752,
 * A5+0x3758, A5+0x375E) into the record ring at A5+0x1D08.  For each slot,
 * if the word is a live index (1..8, i.e. non-zero and below 9) and the
 * queue budget at A5+0x1CF4 is non-zero, an 18-byte record
 * {0003AD0A, 0000, 0000, elem, 0018, 0014, 0000, 0000} is pushed below the
 * current ring pointer, the budget is decremented and the pointer stored back.
 *
 *   14E60C  move.w $3752(a5),d0 ; beq.w L648 ; cmpi.w #$9,d0 ; bcc.w L648
 *           tst.w $1cf4(a5) ; beq.b L648
 *           a0 = $1d08(a5) ; 8 descending pushes (18 bytes) ; elem = $58
 *           subq.w #$1,$1cf4(a5) ; $1d08(a5) = a0
 *   14E648  same for $3758(a5), elem = $B8, next = L684
 *   14E684  same for $375e(a5), elem = $118, next = rts
 *   14E6C0  rts
 *
 * Only the low word of D0 and A0 are written; the caller's SP is untouched. */
#include "ea_auto.h"

/* 0x14E622..0x14E63A (identical shape at 0x14E65E/0x14E69A): push one 18-byte
 * record in the ROM's descending order and return the new ring pointer. */
static uint32_t ea_14E60C_push(const f3mem_t *m, uint32_t a0, uint16_t elem)
{
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0014u);                /* move.w #$14,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0018u);                /* move.w #$18,-(a0) */
    a0 -= 2u; wr16(m, a0, elem);                   /* move.w #elem,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, 0x0003AD0Au);            /* move.l #$3ad0a,-(a0) */
    return a0;
}

int Ea_14E60C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t v;

    /* 0x14E60C: slot 0 — D0 = $3752(a5) */
    v = rd16(m, a5 + 0x3752u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;
    if (v != 0u && v < 9u && rd16(m, a5 + 0x1CF4u) != 0u) {
        a0 = ea_14E60C_push(m, rd32(m, a5 + 0x1D08u), 0x0058u); /* 0x14E622 */
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u)); /* 0x14E640 */
        wr32(m, a5 + 0x1D08u, a0);                 /* 0x14E644 */
    }

    /* 0x14E648: slot 1 — D0 = $3758(a5) */
    v = rd16(m, a5 + 0x3758u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;
    if (v != 0u && v < 9u && rd16(m, a5 + 0x1CF4u) != 0u) {
        a0 = ea_14E60C_push(m, rd32(m, a5 + 0x1D08u), 0x00B8u); /* 0x14E65E */
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u)); /* 0x14E67C */
        wr32(m, a5 + 0x1D08u, a0);                 /* 0x14E680 */
    }

    /* 0x14E684: slot 2 — D0 = $375e(a5) */
    v = rd16(m, a5 + 0x375Eu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;
    if (v != 0u && v < 9u && rd16(m, a5 + 0x1CF4u) != 0u) {
        a0 = ea_14E60C_push(m, rd32(m, a5 + 0x1D08u), 0x0118u); /* 0x14E69A */
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u)); /* 0x14E6B8 */
        wr32(m, a5 + 0x1D08u, a0);                 /* 0x14E6BC */
    }

    r->a[0] = a0;                                  /* 0x14E6C0 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
