/* ROM 0x00BADA: tail of the round-end block: clear the 0x19-byte array
 * A5+0x32B..A5+0x344 and its count byte A5+0x32A (0x01BC5A), queue the record
 * 0x0000BDCC in list 5 through 0x01BC70 and push yield code 1 for Line-A
 * 0xA010.
 * Fixed (stack compare): 0x01BCA8 is PEA.L $444000(d0.w) (full-format base-suppressed),
 * not $444000(a0,d0.l): the pushed 0x00445400 had 0xBDCC added.
 * PREFIX ONLY: the capture exits inside 0x01BC70 at the Line-A 0xA01F trap
 * (0x01BCC0), so that helper is translated up to the trap; the service itself
 * (and the 0x00BAFA $A010 yield) are not translated. */
#include "bb_auto.h"

/* ROM 0x01BC70: queue record A0 in list D1 (word argument at 0x14(A7), record
 * pointer at 0x16(A7)): when the list byte A5+0x32B+D1 is non-zero just copy it
 * back to the argument; otherwise allocate the next entry (2*count+0x50, count
 * byte A5+0x32A) and push the 0xA01F display-list block, then restore and rts.
 * Returns 0 after its rts, 1 when the capture stops at the $A01F trap. */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 16u;                          /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d1 = rd16(m, r->a[7] + 0x14u);               /* 0x01BC74 move.w $14(a7),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)d1); /* 0x01BC78 move.b */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (d2 != 0u) {                              /* 0x01BC7E bne.b $bcca */
        wr16(m, r->a[7] + 0x14u, d2);            /* 0x01BCCA move.w d2,$14(a7) */
    } else {
        d0 = rd8(m, a5 + 0x32Au);                /* 0x01BC80 moveq #0,d0 ; 0x01BC82 move.b */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int8_t)d0 >= 8) {                   /* 0x01BC86 cmpi.b #$8,d0 ; 0x01BC8A bpl.b */
            wr16(m, r->a[7] + 0x14u, 0u);        /* 0x01BCD0 move.w #$0,$14(a7) */
        } else {
            d0 = (uint16_t)(d0 + d0);            /* 0x01BC8C add.w d0,d0 */
            d0 = (uint16_t)(d0 + 0x0050u);       /* 0x01BC8E addi.w #$50,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr16(m, r->a[7] + 0x14u, d0);        /* 0x01BC92 move.w d0,$14(a7) */
            wr8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)d1, (uint8_t)d0); /* 0x01BC96 */
            wr8(m, a5 + 0x32Au, (uint8_t)(rd8(m, a5 + 0x32Au) + 1u)); /* 0x01BC9C addq.b #1 */
            a0 = rd32(m, r->a[7] + 0x16u);       /* 0x01BCA0 movea.l $16(a7),a0 */
            r->a[0] = a0;
            d0 = (uint16_t)(d0 << 6);            /* 0x01BCA4 lsl.w #$6,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            push_long(m, r, a0);                 /* 0x01BCA6 pea.l (a0) */
            push_long(m, r, 0x00444000u + (uint32_t)(int32_t)(int16_t)d0); /* 0x01BCA8 pea.l $444000(d0.w): base suppressed */
            push_word(m, r, 0x0020u);            /* 0x01BCB0 move.w #$20,-(a7) */
            push_word(m, r, 4u);                 /* 0x01BCB4 move.w #$4,-(a7) */
            push_word(m, r, 4u);                 /* 0x01BCB8 move.w #$4,-(a7) */
            push_word(m, r, 4u);                 /* 0x01BCBC move.w #$4,-(a7) */
            /* 0x01BCC0 dc.w $a01f: display-list service; capture exit. */
            return 1;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);             /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                           /* 0x01BCD6 rts */
    return 0;
}

int Bb_00BADA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[7] += 2u;                               /* 0x00BADA addq.l #$2,a7 */
    push_long(m, r, 0x00BAE2u);                  /* 0x00BADC jsr $1bc5a.l */
    if (Bb_01BC5A(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BDCCu);                /* 0x00BAE2 move.l #$bdcc,-(a7) */
    push_word(m, r, 5u);                         /* 0x00BAE8 move.w #$5,-(a7) */
    push_long(m, r, 0x00BAF2u);                  /* 0x00BAEC jsr $1bc70.l */
    rc = h_01BC70(m, r);
    if (rc < 0)
        return -1;
    if (rc > 0)
        return 0;                                /* capture exit inside 0x01BC70 */
    r->a[7] += 6u;                               /* 0x00BAF2 adda.w #$6,a7 */
    push_word(m, r, 1u);                         /* 0x00BAF6 move.w #$1,-(a7) */
    /* 0x00BAFA dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
