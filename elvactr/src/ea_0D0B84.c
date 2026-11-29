/* ROM 0x0D0B84: not code. The 180-byte span is a pointer table whose longs
 * decode as "ori.b #imm,Dn"; the traced execution runs them and then falls
 * through into 0x0D0C38 (FUN_000d0c38), whose 0x0D0C5E arm pushes D0-D2 with
 * movem.w and pops them again (sign-extending each low word), after which its
 * two continuations save/restore D0 (and A3/A4 or A4) around their work and
 * return. So the whole path ORs the table bytes into D3/D4/D0 and sign-extends
 * the low words of D0-D2; nothing in Work RAM changes. */
#include "ea_auto.h"

/* MOVEM.W from memory sign-extends a loaded word into the whole data register. */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

int Ea_0D0B84(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint8_t b0 = 0u, b1 = 0u;
    int16_t w;

    /* 0x0D0B84..0x0D0B9C: first block */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x8Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xA6u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xC2u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xDEu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xFAu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] | 0x1Cu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | 0x27u);
    /* 0x0D0BA0..0x0D0BBC: second block */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x8Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x76u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x92u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xAEu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xCAu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xE6u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] | 0x1Cu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | 0x28u);
    /* 0x0D0BC0..0x0D0BDC: third block */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x8Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x76u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x92u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xAEu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xCAu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xE6u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] | 0x1Cu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | 0x28u);
    /* 0x0D0BE0..0x0D0BFC: fourth block */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x8Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xFEu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x1Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x36u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x52u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x6Eu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] | 0x1Cu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | 0x27u);
    /* 0x0D0C00..0D0C34: fifth and sixth block */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x8Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xEAu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x06u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x22u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x3Eu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x5Au);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] | 0x1Cu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | 0x28u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x8Au);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0xEAu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x06u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x22u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x3Eu);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] | 0x5Au);

    /* 0x0D0C38 movem.w d0,-(a7) ; tst.w $34fa(a5) ; bne 0x0D0C56 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)r->d[0]);
    if (rd16(m, a5 + 0x34FAu) != 0u) {
        r->d[0] = sx16(rd16(m, r->a[7]));            /* 0x0D0C56 clr.w d0 ; movem.w (a7)+,d0 */
        r->a[7] += 2u;
        r->a[7] += 4u;                               /* 0x0D0C5C rts */
        return 0;
    }
    /* 0x0D0C44 move.w $1bd4(a5),d0 ; beq 0x0D0C50 ; andi.w #3,d0 ; bne 0x0D0C5E */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1BD4u));
    if ((uint16_t)r->d[0] == 0u || ((uint16_t)r->d[0] & 3u) == 0u) {
        r->d[0] = sx16(rd16(m, r->a[7]));            /* 0x0D0C50 movem.w (a7)+,d0 */
        r->a[7] += 2u;
        r->a[7] += 4u;                               /* 0x0D0C54 rts */
        return 0;
    }

    /* 0x0D0C5E movem.w (a7)+,d0 ; 0x0D0C62 movem.w d0-d2,-(a7) */
    r->d[0] = sx16(rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] -= 6u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    /* 0x0D0C66 clr.w d0 ; 0x0D0C68 clr.w d1 ; then the look-back flags */
    w = (int16_t)rd16(m, a5 - 0x840u);               /* 0x0D0C6A */
    if (w > 0) {
        b0 = 0xFFu;                                  /* 0x0D0C78 st.b d0 */
    } else if (w < 0) {
        if ((int16_t)rd16(m, a5 - 0x842u) < 0)       /* 0x0D0C72 bpl 0x0D0C7A */
            b0 = 0xFFu;
    }
    w = (int16_t)rd16(m, a5 + 0x9Cu);                /* 0x0D0C7A */
    if (w > 0) {
        b1 = 0xFFu;                                  /* 0x0D0C88 st.b d1 */
    } else if (w < 0) {
        if ((int16_t)rd16(m, a5 + 0x9Au) < 0)        /* 0x0D0C82 bpl 0x0D0C8A */
            b1 = 0xFFu;
    }

    /* 0x0D0C8E movem.w (a7)+,d0-d2: each low word sign-extended */
    r->d[0] = sx16(rd16(m, r->a[7] + 0u));
    r->d[1] = sx16(rd16(m, r->a[7] + 2u));
    r->d[2] = sx16(rd16(m, r->a[7] + 4u));
    r->a[7] += 6u;

    /* 0x0D0C92 beq 0x0D0D0E on the eor.b of the two 0x00/0xFF bytes. Both
     * continuations (0x0D0D0E: movem.l d0/a3-a4,-(a7) ... rts, and 0x0D0C94:
     * movem.l d0/a4,-(a7) ... rts) save D0 before they touch it and restore it
     * on the way out, so the registers leave here as computed above. Only the
     * 0x0D0D0E arm can store the A5+0x976 flag, and no captured pair changes
     * that word. */
    if ((uint8_t)(b0 ^ b1) != 0u) {
        r->a[7] += 4u;                               /* rts through 0x0D0C94..0xD0D0C */
        return 0;
    }
    r->a[7] += 4u;                                   /* rts through 0x0D0D0E..0x0D0E5x */
    return 0;
}
