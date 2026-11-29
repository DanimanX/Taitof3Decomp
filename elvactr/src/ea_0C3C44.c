/* ROM 0x0C3C44: cabin-pair spawner. Runs only when the word at A4+0x80 is set
 * and the frame record pointed to by *(A4+0x9C) has flag bit 12 (byte +0x21,
 * mask 0x08). Claims a record from the A4+0x214 ring and fills it as a
 * 0x0C4234 cabin at the template pair offsets 0xA0/0xA4 (X nudged +-4 by the
 * mirror word A4+0x6A), caches the position in A4+0x82C/0x82E, then tries a
 * second record from the A4+0x414 ring for the 0x0C446C partner at pair
 * offsets 6 with a swapped/0x8000 position, and ticks down the A4+0xB4 timer
 * when A4+0xB2 is armed. D0 = -1 when the body ran, 0 on either early exit. */
#include "ea_auto.h"

/* ROM 0x0C3A90: claim a free 32-byte record out of the 16-slot ring at
 * A4+0x414 (scanned from A4+0x212 round-robin while byte 0 reads negative)
 * unless the count at A4+0x14E has already reached 15. The record goes into
 * A4+0x190, its byte 0 becomes 0xFF and the count is bumped. D0/D1/A1 are
 * restored; A0 keeps the new record. Returns the callee's Z flag: 1 when the
 * allocation failed, 0 when it succeeded. */
static int ea_alloc_414(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0, d1;
    int z = 1;

    /* 0x0C3A90 movem.l d0-d1/a1,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->a[1]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[0]);

    /* 0x0C3A94 cmpi.w #$f,$14e(a4) ; 0x0C3A9A bge.b $c3ad4 */
    if ((int16_t)rd16(m, a4 + 0x014Eu) < 15) {
        d0 = rd16(m, a4 + 0x0212u);                /* 0x0C3A9C move.w $212(a4),d0 */
        a0 = a4 + 0x0414u;                         /* 0x0C3AA0 lea.l $414(a4),a0 */
        /* 0x0C3AA4 addq.w #$1,d0 ; 0x0C3AA6 andi.w #$f,d0 ; 0x0C3AAA move.w d0,d1 ;
         * 0x0C3AAC lsl.w #$5,d1 ; 0x0C3AAE tst.b (a0,d1.w) ; 0x0C3AB2 bmi.b */
        do {
            d0 = (uint16_t)((d0 + 1u) & 0x000Fu);
            d1 = (uint16_t)(d0 << 5);
        } while ((int8_t)rd8(m, a0 + d1) < 0);
        wr16(m, a4 + 0x0212u, d0);                 /* 0x0C3AB4 move.w d0,$212(a4) */
        a0 += (uint16_t)d1;                        /* 0x0C3AB8 adda.w d1,a0 */
        r->a[0] = a0;
        wr8(m, a0 + 0x00u, 0xFFu);                 /* 0x0C3ABA st.b (a0) */
        /* 0x0C3ABC addq.w #$1,$14e(a4) */
        wr16(m, a4 + 0x014Eu, (uint16_t)(rd16(m, a4 + 0x014Eu) + 1u));
        /* 0x0C3AC0 move.w $14e(a4),d0 ; 0x0C3AC4 lea.l $190(a4),a1 ;
         * 0x0C3AC8 move.l a0,(a1,d0.w*4) */
        d0 = rd16(m, a4 + 0x014Eu);
        wr32(m, a4 + 0x0190u + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0);
        z = 0;                                     /* 0x0C3ACC moveq #$ff,d0 */
    }

    /* 0x0C3ACE / 0x0C3AD6 movem.l (a7)+,d0-d1/a1 */
    r->a[1] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                /* the rts pops the return address */
    return z;
}

int Ea_0C3C44(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp0 = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t d0, d1, p;
    uint16_t d2;
    int ok;

    /* 0x0C3C44 tst.w $80(a4) ; 0x0C3C48 beq.w $c3d24 */
    if (rd16(m, a4 + 0x0080u) == 0u)
        goto ret0;
    /* 0x0C3C4C bftst ([$9c,a4],$20){12:1} ; 0x0C3C56 beq.w $c3d24 -- bit 12 of
     * the record at *(A4+0x9C) read from +0x20, i.e. mask 0x08 of byte +0x21 */
    if ((rd8(m, rd32(m, a4 + 0x009Cu) + 0x21u) & 0x08u) == 0u)
        goto ret0;
    /* 0x0C3C5A bsr.w $c3a0e ; 0x0C3C5E beq.w $c3d24 -- the callee's Z flag is
     * the pair of counter tests it makes before claiming the record */
    ok = (int16_t)rd16(m, a4 + 0x010Au) < 11 && (int16_t)rd16(m, a4 + 0x014Cu) < 15;
    push_long(m, r, 0x000C3C5Eu);
    Ea_0C3A0E(m, r);
    if (!ok)
        goto ret0;

    /* 0x0C3C62 move.w $6a(a4),d2 ; 0x0C3C66/0x0C3C68 push d2 / #$5 ;
     * 0x0C3C6C move.l $9c(a4),-(a7) ; 0x0C3C70 jsr $bfa46 */
    d2 = rd16(m, a4 + 0x006Au);
    r->d[2] = d2;
    p = rd32(m, a4 + 0x009Cu);
    push_word(m, r, d2);
    push_word(m, r, 5u);
    push_long(m, r, p);
    push_long(m, r, 0x000C3C76u);
    Ea_0BFA46(m, r);
    /* 0x0C3C76 move.w (a7)+,d0 ; 0x0C3C78 move.w (a7)+,d1 ; 0x0C3C7A addq.w #$4,a7 */
    d0 = rd16(m, r->a[7] + 0u);
    d1 = rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
    /* 0x0C3C7C add.w $a0(a4),d0 ; 0x0C3C80 add.w $a4(a4),d1 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x00A0u));
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x00A4u));
    /* 0x0C3C84 tst.w $6a(a4) ; 0x0C3C88 bne ; 0x0C3C8A subq.w #$4 ; 0x0C3C8E addq.w #$4 */
    if (rd16(m, a4 + 0x006Au) == 0u)
        d0 = (uint16_t)(d0 - 4u);
    else
        d0 = (uint16_t)(d0 + 4u);
    /* 0x0C3C90 move.w d0,$8(a0) ; 0x0C3C94 move.w d1,$c(a0) ;
     * 0x0C3C98 move.b d2,$1(a0) ; 0x0C3C9C move.w $b2(a4),$16(a0) ;
     * 0x0C3CA2 move.l #$c4234,$4(a0) */
    a0 = r->a[0];
    wr16(m, a0 + 0x0008u, (uint16_t)d0);
    wr16(m, a0 + 0x000Cu, (uint16_t)d1);
    wr8(m, a0 + 0x0001u, (uint8_t)d2);
    wr16(m, a0 + 0x0016u, rd16(m, a4 + 0x00B2u));
    wr32(m, a0 + 0x0004u, 0x000C4234u);
    /* 0x0C3CAA move.w d0,$82c(a4) ; 0x0C3CAE move.w d1,$82e(a4) */
    wr16(m, a4 + 0x082Cu, (uint16_t)d0);
    wr16(m, a4 + 0x082Eu, (uint16_t)d1);

    /* 0x0C3CB2 bsr.w $c3a90 ; 0x0C3CB6 beq.b $c3d0c */
    push_long(m, r, 0x000C3CB6u);
    if (ea_alloc_414(m, r) == 0) {
        /* 0x0C3CB8 move.w $6a(a4),d2 ; push d2 / #$6 ;
         * 0x0C3CC2 move.l $9c(a4),-(a7) ; 0x0C3CC6 jsr $bfa46 */
        d2 = rd16(m, a4 + 0x006Au);
        r->d[2] = d2;
        p = rd32(m, a4 + 0x009Cu);
        push_word(m, r, d2);
        push_word(m, r, 6u);
        push_long(m, r, p);
        push_long(m, r, 0x000C3CCCu);
        Ea_0BFA46(m, r);
        /* 0x0C3CCC move.w (a7)+,d0 ; 0x0C3CCE move.w (a7)+,d1 ; 0x0C3CD0 addq.w #$4,a7 */
        d0 = rd16(m, r->a[7] + 0u);
        d1 = rd16(m, r->a[7] + 2u);
        r->a[7] += 8u;
        /* 0x0C3CD2 add.w $a0(a4),d0 ; 0x0C3CD6 add.w $a4(a4),d1 */
        d0 = (uint16_t)(d0 + rd16(m, a4 + 0x00A0u));
        d1 = (uint16_t)(d1 + rd16(m, a4 + 0x00A4u));
        /* 0x0C3CDA swap d0 ; 0x0C3CDC swap d1 ; then the low words become
         * 0x8000 (0x0C3CDE/0x0C3CE2) and both halves are stored as longs */
        d0 = (d0 << 16) | 0x00008000u;
        d1 = (d1 << 16) | 0x00008000u;
        /* 0x0C3CE6 move.l d0,$8(a0) ; 0x0C3CEA move.l d1,$c(a0) ;
         * 0x0C3CEE move.b d2,$1(a0) ; 0x0C3CF2 move.l #$c446c,$4(a0) ;
         * 0x0C3CFA move.w #$3c,$2(a0) */
        a0 = r->a[0];
        wr32(m, a0 + 0x0008u, d0);
        wr32(m, a0 + 0x000Cu, d1);
        wr8(m, a0 + 0x0001u, (uint8_t)d2);
        wr32(m, a0 + 0x0004u, 0x000C446Cu);
        wr16(m, a0 + 0x0002u, 0x003Cu);
        /* 0x0C3D00 tst.w $b2(a4) ; 0x0C3D04 beq.b $c3d0c ;
         * 0x0C3D06 move.w #$28,$2(a0) */
        if (rd16(m, a4 + 0x00B2u) != 0u)
            wr16(m, a0 + 0x0002u, 0x0028u);
    }

    /* 0x0C3D0C tst.w $b2(a4) ; 0x0C3D10 beq.b $c3d20 */
    if (rd16(m, a4 + 0x00B2u) != 0u) {
        /* 0x0C3D12 subq.w #$1,$b4(a4) ; 0x0C3D16 bgt.b $c3d20 */
        uint16_t n = (uint16_t)(rd16(m, a4 + 0x00B4u) - 1u);
        wr16(m, a4 + 0x00B4u, n);
        if ((int16_t)n <= 0) {
            /* 0x0C3D18 clr.w $b4(a4) ; 0x0C3D1C clr.w $b2(a4) */
            wr16(m, a4 + 0x00B4u, 0u);
            wr16(m, a4 + 0x00B2u, 0u);
        }
    }
    /* 0x0C3D20 moveq #$ff,d0 ; 0x0C3D22 rts */
    r->d[0] = 0xFFFFFFFFu;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;
    return 0;

ret0:
    /* 0x0C3D24 moveq #$00,d0 ; 0x0C3D26 rts */
    r->d[0] = 0u;
    r->a[7] = sp0 + 4u;
    return 0;
}
