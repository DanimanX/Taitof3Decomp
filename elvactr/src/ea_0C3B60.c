/* ROM 0x0C3B60: spawn effect records for the object whose template pointer is
 * at A4+0x9C, after checking the template's flag bit 12 (the byte at
 * (template+0x20)+1, bit 3):
 *
 *   0C3B60  tst.w A4+0x80 ; beq -> return 0
 *   0C3B68  bftst ([A4+0x9C],0x20){12:1} ; beq -> return 0
 *   0C3B76  bsr 0x0C3A0E (claim a ring record) ; beq -> return 0
 *   0C3B7E  node[0] = (template pair 5 X/Y + A4+0xA0/0xA4, byte A4+0x6A,
 *           word A4+0xB2), update routine 0xC3EF0, and the same X/Y mirrored
 *           into A4+0x82C/0x82E
 *   0C3BCE  bsr 0x0C3A90 (claim a second ring record) ; beq -> skip
 *   0C3BD4  node[1] = (swap of the pair-6 X/Y sums as long at +8/+0xC with
 *           the low words forced to 0x8000), update routine 0xC446C, +2 = 0x3C
 *           (0x28 while A4+0xB2 is set)
 *   0C3C28  if A4+0xB2 is set, count A4+0xB4 down, clamping both to 0
 *   0C3C3C  D0 = -1 ; rts      (0x0C3C40, the early exit: D0 = 0 ; rts)
 *
 * Callees 0x0C3A0E and 0x0BFA46 are already translated and are called from
 * ea_auto.h; 0x0C3A90 is written here as a static helper. */
#include "ea_auto.h"

/* 0x0C3A90 (not translated yet): claim a 32-byte record out of the 16-slot
 * ring at A4+0x414 (a slot is free when the sign bit of its byte 0 is clear),
 * scanning round-robin from the index at A4+0x212, mark it used (byte 0 =
 * 0xFF), bump A4+0x14E and store it in the A4+0x190 pointer array. Returns 1
 * when a record was claimed and 0 at the 15-record limit, which is the Z flag
 * the ROM's `beq` after the bsr tests (0x0C3AD4 moveq #0). D0/D1/A1 come back
 * from the movem, so only A0 keeps the new record. */
static int alloc_0C3A90(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0, d1;
    int ok = 0;

    /* 0x0C3A90 movem.l d0-d1/a1,-(a7): all three are restored at the end */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->a[1]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[0]);

    /* 0x0C3A94 cmpi.w #$f,$14e(a4) ; 0x0C3A9A bge.b $c3ad4 */
    if ((int16_t)rd16(m, a4 + 0x014Eu) < 15) {
        /* 0x0C3A9C move.w $212(a4),d0 ; 0x0C3AA0 lea.l $414(a4),a0 */
        d0 = rd16(m, a4 + 0x0212u);
        a0 = a4 + 0x0414u;
        /* 0x0C3AA4 addq.w #$1,d0 ; 0x0C3AA6 andi.w #$f,d0 ;
         * 0x0C3AAA move.w d0,d1 ; 0x0C3AAC lsl.w #$5,d1 ;
         * 0x0C3AAE tst.b (a0,d1.w) ; 0x0C3AB2 bmi.b $c3aa4 */
        do {
            d0 = (uint16_t)((d0 + 1u) & 0x000Fu);
            d1 = (uint16_t)(d0 << 5);
        } while ((int8_t)rd8(m, a0 + (uint32_t)d1) < 0);
        wr16(m, a4 + 0x0212u, d0);                 /* 0x0C3AB4 */
        a0 += (uint32_t)(int32_t)(int16_t)d1;      /* 0x0C3AB8 adda.w d1,a0 */
        r->a[0] = a0;
        wr8(m, a0 + 0x00u, 0xFFu);                 /* 0x0C3ABA st.b (a0) */
        wr16(m, a4 + 0x014Eu,
             (uint16_t)(rd16(m, a4 + 0x014Eu) + 1u)); /* 0x0C3ABC */
        /* 0x0C3AC0 move.w $14e(a4),d0 ; 0x0C3AC4 lea.l $190(a4),a1 ;
         * 0x0C3AC8 move.l a0,(a1,d0.w*4) */
        d0 = rd16(m, a4 + 0x014Eu);
        wr32(m, a4 + 0x0190u + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0);
        ok = 1;
    }

    /* 0x0C3ACC/0x0C3AD4 moveq #$ff/#$0,d0 ; 0x0C3ACE/0x0C3AD6 movem.l (a7)+ */
    r->a[1] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                /* pop + the rts return address */
    return ok;
}

int Ea_0C3B60(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t p;
    uint16_t v;

    /* 0x0C3B60 tst.w $80(a4) ; 0x0C3B64 beq.w $c3c40 */
    if (rd16(m, a4 + 0x0080u) == 0u)
        goto L_C3C40;

    /* 0x0C3B68 bftst ([$9c,a4],$20){12:1}: memory-indirect through the
     * template pointer at A4+0x9C plus outer displacement 0x20; the field
     * offset counts from the MSB of that byte, so bit 12 is bit 3 of the
     * second byte. 0x0C3B72 beq.w $c3c40. */
    p = rd32(m, a4 + 0x009Cu);
    if ((rd8(m, p + 0x000021u) & 0x08u) == 0u)
        goto L_C3C40;

    /* 0x0C3B76 bsr.w $c3a0e ; 0x0C3B7A beq.w $c3c40. The callee leaves the
     * Z flag set only through its 0x0C3A88 moveq #0 exit, i.e. when either
     * ring limit at +0x10A (11) / +0x14C (15) is reached. */
    {
        int ok = (int16_t)rd16(m, a4 + 0x010Au) < 11 &&
                 (int16_t)rd16(m, a4 + 0x014Cu) < 15;
        push_long(m, r, 0x0C3B7Au);
        Ea_0C3A0E(m, r);
        if (!ok)
            goto L_C3C40;
    }

    /* 0x0C3B7E move.w $6a(a4),d2 ; 0x0C3B82/0x0C3B84/0x0C3B88 push the
     * template-pair request (template, pair 5, mirror flag) ; 0x0C3B8C jsr */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x006Au));
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, 5u);
    push_long(m, r, rd32(m, a4 + 0x009Cu));
    push_long(m, r, 0x0C3B92u);
    Ea_0BFA46(m, r);

    /* 0x0C3B92 move.w (a7)+,d0 ; 0x0C3B94 move.w (a7)+,d1 ;
     * 0x0C3B96 addq.w #$4,a7: the pair overwrote the long argument (X in
     * its high word, Y in its low word). */
    v = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], v);
    v = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], v);
    r->a[7] += 4u;

    /* 0x0C3B98/0x0C3B9C add.w $a0(a4),d0 / $a4(a4),d1 ; 0x0C3BA0 tst.w
     * $6a(a4) ; 0x0C3BA4 bne / 0x0C3BA6 subq.w #4 / 0x0C3BAA addq.w #4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) +
                                           rd16(m, a4 + 0x00A0u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) +
                                           rd16(m, a4 + 0x00A4u)));
    if (rd16(m, a4 + 0x006Au) == 0u)
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) - 4u));
    else
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 4u));

    /* 0x0C3BAC..0x0C3BCA fill the first record and mirror the position */
    wr16(m, r->a[0] + 0x0008u, (uint16_t)r->d[0]);      /* 0x0C3BAC */
    wr16(m, r->a[0] + 0x000Cu, (uint16_t)r->d[1]);      /* 0x0C3BB0 */
    wr8(m, r->a[0] + 0x0001u, (uint8_t)r->d[2]);        /* 0x0C3BB4 */
    wr16(m, r->a[0] + 0x0016u, rd16(m, a4 + 0x00B2u));  /* 0x0C3BB8 */
    wr32(m, r->a[0] + 0x0004u, 0x000C3EF0u);            /* 0x0C3BBE */
    wr16(m, a4 + 0x082Cu, (uint16_t)r->d[0]);           /* 0x0C3BC6 */
    wr16(m, a4 + 0x082Eu, (uint16_t)r->d[1]);           /* 0x0C3BCA */

    /* 0x0C3BCE bsr.w $c3a90 ; 0x0C3BD2 beq.b $c3c28 */
    push_long(m, r, 0x0C3BD2u);
    if (!alloc_0C3A90(m, r))
        goto L_C3C28;

    /* 0x0C3BD4..0x0C3BE2 second pair request, index 6 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x006Au));
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, 6u);
    push_long(m, r, rd32(m, a4 + 0x009Cu));
    push_long(m, r, 0x0C3BE8u);
    Ea_0BFA46(m, r);

    /* 0x0C3BE8 move.w (a7)+,d0 ; 0x0C3BEA move.w (a7)+,d1 ;
     * 0x0C3BEC addq.w #$4,a7 */
    v = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], v);
    v = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], v);
    r->a[7] += 4u;

    /* 0x0C3BEE/0x0C3BF2 add.w $a0(a4),d0 / $a4(a4),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) +
                                           rd16(m, a4 + 0x00A0u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) +
                                           rd16(m, a4 + 0x00A4u)));

    /* 0x0C3BF6/0x0C3BF8 swap d0/d1: the word results become the high halves;
     * 0x0C3BFA/0x0C3BFE move.w #$8000,d0/d1 put 0x8000 in the low halves */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    r->d[0] = set_word(r->d[0], 0x8000u);
    r->d[1] = set_word(r->d[1], 0x8000u);

    /* 0x0C3C02..0x0C3C22 fill the second record */
    wr32(m, r->a[0] + 0x0008u, r->d[0]);                /* 0x0C3C02 */
    wr32(m, r->a[0] + 0x000Cu, r->d[1]);                /* 0x0C3C06 */
    wr8(m, r->a[0] + 0x0001u, (uint8_t)r->d[2]);        /* 0x0C3C0A */
    wr32(m, r->a[0] + 0x0004u, 0x000C446Cu);            /* 0x0C3C0E */
    wr16(m, r->a[0] + 0x0002u, 0x003Cu);                /* 0x0C3C16 */
    if (rd16(m, a4 + 0x00B2u) != 0u)                    /* 0x0C3C1C beq */
        wr16(m, r->a[0] + 0x0002u, 0x0028u);            /* 0x0C3C22 */

L_C3C28:
    /* 0x0C3C28 tst.w $b2(a4) ; 0x0C3C2C beq.b $c3c3c */
    if (rd16(m, a4 + 0x00B2u) != 0u) {
        /* 0x0C3C2E subq.w #$1,$b4(a4) ; 0x0C3C32 bgt.b $c3c3c */
        v = (uint16_t)(rd16(m, a4 + 0x00B4u) - 1u);
        wr16(m, a4 + 0x00B4u, v);
        if ((int16_t)v <= 0) {
            wr16(m, a4 + 0x00B4u, 0u);                  /* 0x0C3C34 */
            wr16(m, a4 + 0x00B2u, 0u);                  /* 0x0C3C38 */
        }
    }

    /* 0x0C3C3C moveq #$ff,d0 ; 0x0C3C3E rts */
    r->d[0] = 0xFFFFFFFFu;
    r->a[7] += 4u;                                      /* pop the return address */
    return 0;

L_C3C40:
    /* 0x0C3C40 moveq #$0,d0 ; 0x0C3C42 rts */
    r->d[0] = 0x00000000u;
    r->a[7] += 4u;
    return 0;
}
