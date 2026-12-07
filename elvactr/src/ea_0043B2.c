/* ROM 0x0043B2: stage a spawn request for the hit effect — shift D2.w right by
 * 8 and, unless bit 4 of the shifted byte is set, copy D0.w/D1.w into the
 * staging block at A5-0x60C6/-0x60C4, set the id word A5-0x60C2 = 0x40 and
 * hand the record to the spawner 0x393C. A0 is preserved across the body.
 *
 *   0043B2  movem.l a0,-(a7)
 *   0043B6  lsr.w   #$8,d2        ; flags byte into the low byte of D2.w
 *   0043B8  btst.b  #$4,d2
 *   0043BC  bne.b   $43d2         ; bit 4 set: no request this frame
 *   0043BE  move.w  d0,-$60c6(a5) ; x
 *   0043C2  move.w  d1,-$60c4(a5) ; y
 *   0043C6  move.w  #$40,-$60c2(a5) ; spawn id 0x40
 *   0043CC  jsr     $393c.l       ; 0x393C builds the object from the record
 *   0043D2  movem.l (a7)+,a0
 *   0043D6  rts
 *
 * Caller 0x0057EA sets D0 = word $14(a0), D1 = word $16(a0)-6, D2 = word
 * $10(a0), so bit 12 of that flags word skips the spawn. */
#include "ea_auto.h"

int Ea_0043B2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                              /* 0x0043B2 movem.l a0,-(a7) */
    wr32(m, r->a[7], r->a[0]);

    /* 0x0043B6 lsr.w #$8,d2: the long's high half is untouched */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 8));

    if ((r->d[2] & 0x0010u) == 0u) {                /* 0x0043B8 btst.b #4,d2 ; 0x0043BC bne */
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);   /* 0x0043BE */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);   /* 0x0043C2 */
        wr16(m, a5 - 0x60C2u, 0x0040u);             /* 0x0043C6 */
        push_long(m, r, 0x000043D2u);               /* 0x0043CC jsr $393c.l */
        if (Ea_00393C(m, r) != 0) return -1;                      /* pops the return PC itself */
    }

    r->a[0] = rd32(m, sp - 4u);                     /* 0x0043D2 movem.l (a7)+,a0 */
    r->a[7] = sp + 4u;                              /* 0x0043D6 rts pops the caller's PC */
    return 0;
}
