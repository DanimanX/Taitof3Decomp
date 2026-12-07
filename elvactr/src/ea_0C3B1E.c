/* ROM 0x0C3B1E: allocate a 0x20-byte block from the pool at A4+0x214 (helper
 * 0x0C3A08), then project the object's world pair through 0x0BFA46 and store
 * the screen position + the routine 0x0C3EE0 into that block.
 *
 *   0C3B1E  bsr.w  0C3A08          ; A0 = free slot (A0 survives: the helper
 *                                  ; only saves D0/D1/A1), Z set if pool full
 *   0C3B22  beq    0C3B5E          ; pool full -> just rts
 *   0C3B24  D2 = (A4+0x6A).w       ; type byte for the new block
 *   0C3B28  push.w D2 ; push.w #6 ; push.l (A4+0x9C) ; jsr 0x0BFA46
 *   0C3B38  D0 = (SP)+ ; D1 = (SP)+ ; SP += 4   ; 0x0BFA46 rewrote the long
 *                                  ; arg in place with the projected pair
 *   0C3B3E  D0 += (A4+0xA0).w ; D1 += (A4+0xA4).w
 *   0C3B46  (A0+8).w = D0 ; (A0+0xC).w = D1 ; (A0+1).b = D2
 *   0C3B52  (A0+0x1D).b = 0xFF ; (A0+4).l = 0x0C3EE0 ; rts
 *
 * The helper 0x0C3A08 walks the 16-slot ring of 0x20-byte entries at A4+0x214,
 * takes the first slot whose flag byte at +0 is non-negative, clears it and
 * seeds the entry; it returns Z=0 on success and Z=1 when A4+0x14C is full. */
#include "ea_auto.h"

/* ROM 0x0C3A08: claim the next free slot of the A4+0x214 ring.
 * Returns 1 when it allocated (the ROM's beq is not taken), 0 when the count
 * at A4+0x14C reached 15. A0 is left at the new block on success. */
static int ea_0C3A08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a1 = r->a[1];
    uint32_t a0;
    uint16_t w;

    /* 0x0C3A08 movem.l D0-D1/A1,-(A7) ; 0x0C3A0C bra 0x0C3A1A */
    r->a[7] = sp - 12u;
    wr32(m, sp - 12u, d0);
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 4u, a1);

    /* 0x0C3A1A cmpi.w #$F,(A4+0x14C) ; bge 0x0C3A88 (pool full) */
    if ((int16_t)rd16(m, a4 + 0x014Cu) >= 15)
        goto full;

    d0 = set_word(d0, rd16(m, a4 + 0x0210u));      /* 0x0C3A22 */
    a0 = a4 + 0x0214u;                             /* 0x0C3A26 */
    /* 0x0C3A2A-0x0C3A38: next ring index, skip the slots still in use. */
    do {
        d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + 1u));   /* addq.w #1 */
        d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) & 0x000Fu)); /* andi.w #$F */
        d1 = set_word(d1, (uint16_t)(((d0 & 0xFFFFu) << 5) & 0xFFFFu));
    } while ((rd8(m, a0 + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu)) & 0x80u) != 0u);

    wr16(m, a4 + 0x0210u, (uint16_t)(d0 & 0xFFFFu));            /* 0x0C3A3A */
    a0 += (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu);           /* 0x0C3A3E adda.w */
    w = (uint16_t)(rd16(m, a4 + 0x014Cu) + 1u);                 /* 0x0C3A40 */
    wr16(m, a4 + 0x014Cu, w);
    w = (uint16_t)(rd16(m, a4 + 0x0108u) + 1u);                 /* 0x0C3A44 */
    wr16(m, a4 + 0x0108u, w);
    w = (uint16_t)(rd16(m, a4 + 0x010Au) + 1u);                 /* 0x0C3A48 */
    wr16(m, a4 + 0x010Au, w);

    /* 0x0C3A4C-0x0C3A60: register the new block in both live lists. */
    d0 = set_word(d0, rd16(m, a4 + 0x014Cu));
    a1 = a4 + 0x0150u;
    wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u, a0);
    d0 = set_word(d0, rd16(m, a4 + 0x0108u));
    a1 = a4 + 0x010Cu;
    wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u, a0);

    wr8(m, a0 + 0x001Eu, 0xFFu);                   /* 0x0C3A64 st.b */
    wr8(m, a0 + 0x0000u, 0xFFu);                   /* 0x0C3A68 st.b */
    wr8(m, a0 + 0x001Fu, 0x00u);                   /* 0x0C3A6A sf.b */
    wr16(m, a0 + 0x001Cu, 0u);                     /* 0x0C3A6E */
    d0 = 0x00008000u;                              /* 0x0C3A72 move.l #$8000 */
    wr32(m, a0 + 0x0008u, d0);                     /* 0x0C3A78 */
    wr32(m, a0 + 0x000Cu, d0);                     /* 0x0C3A7C */
    r->a[0] = a0;
    r->d[0] = rd32(m, sp - 12u);                   /* 0x0C3A82 movem.l (A7)+ */
    r->d[1] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x0C3A82 movem.l (A7)+ ; rts pops the bsr return address */
    return 1;

full:
    r->d[0] = rd32(m, sp - 12u);                   /* 0x0C3A88 moveq #0 then movem */
    r->d[1] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* rts pops the bsr return address */
    return 0;
}

int Ea_0C3B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t w0, w1;

    push_long(m, r, 0x0C3B22u);                    /* 0x0C3B1E bsr.w 0x0C3A08 */
    if (!ea_0C3A08(m, r)) {                        /* 0x0C3B22 beq 0x0C3B5E */
        r->a[7] += 4u;                             /* the rts pops the caller PC */
        return 0;
    }

    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x006Au));   /* 0x0C3B24 */
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));       /* 0x0C3B28 */
    push_word(m, r, 0x0006u);                             /* 0x0C3B2A */
    push_long(m, r, rd32(m, a4 + 0x009Cu));               /* 0x0C3B2E */
    push_long(m, r, 0x0C3B38u);                           /* 0x0C3B32 jsr 0x0BFA46 */
    Ea_0BFA46(m, r);

    w0 = rd16(m, r->a[7] + 0u);                    /* 0x0C3B38 move.w (A7)+,D0 */
    w1 = rd16(m, r->a[7] + 2u);                    /* 0x0C3B3A move.w (A7)+,D1 */
    r->a[7] += 8u;                                 /* 0x0C3B3C addq.w #4,A7 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFF0000u) |
              (uint16_t)(w0 + rd16(m, a4 + 0x00A0u))));           /* 0x0C3B3E */
    r->d[1] = set_word(r->d[1], (uint16_t)(w1 + rd16(m, a4 + 0x00A4u))); /* 0x0C3B42 */

    a0 = r->a[0];
    wr16(m, a0 + 0x0008u, (uint16_t)(r->d[0] & 0xFFFFu));         /* 0x0C3B46 */
    wr16(m, a0 + 0x000Cu, (uint16_t)(r->d[1] & 0xFFFFu));         /* 0x0C3B4A */
    wr8(m, a0 + 0x0001u, (uint8_t)(r->d[2] & 0xFFu));             /* 0x0C3B4E */
    wr8(m, a0 + 0x001Du, 0xFFu);                                  /* 0x0C3B52 st.b */
    wr32(m, a0 + 0x0004u, 0x000C3EE0u);                           /* 0x0C3B56 */

    r->a[7] += 4u;                                 /* 0x0C3B5E rts */
    return 0;
}
