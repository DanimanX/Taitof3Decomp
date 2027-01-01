/* ROM 0x091954: stage/round palette init coroutine step: increment D7.w, look up stage palette index in A5+0x3074 (or D7.w/slot 3 if A5+0x305A != 0), call Pb_08CCC8, clear A5-0x640/-0x638/-0x650/-0x648, save D4-D7 to (A4), and set resume PC (A6)=0x000919A8. */
#include "pb_auto.h"

int Pb_091954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0, d1, d4, d6, d7;
    int rc;

    d6 = rd32(m, r->a[4] + 0u);                    /* 0x091954 movem.l (a4), d6-d7 */
    d7 = rd32(m, r->a[4] + 4u);
    a0 = a5 + 0x3074u;                              /* 0x091958 lea.l $3074(a5), a0 */
    d7 = set_word(d7, (uint16_t)(d7 + 1u));         /* 0x09195C addq.w #$1, d7 */
    d4 = set_word(r->d[4], rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2))); /* 0x09195E move.w (a0, d7.w * 2), d4 */
    d4 = set_word(d4, (uint16_t)(d4 - 1u));         /* 0x091962 subq.w #$1, d4 */
    if ((int16_t)(uint16_t)d4 < 0) {                /* 0x091964 bpl.b $91968 */
        d4 = 0u;                                    /* 0x091966 moveq #$0, d4 */
    }
    d0 = set_word(r->d[0], (uint16_t)d4);           /* 0x091968 move.w d4, d0 */
    d1 = set_word(r->d[1], 0u);                     /* 0x09196A move.w #$0, d1 */
    if (rd16(m, a5 + 0x305Au) != 0u) {              /* 0x09196E..0x091972 tst.w $305a(a5) ; beq.b $9197a */
        d0 = set_word(d0, (uint16_t)d7);            /* 0x091974 move.w d7, d0 */
        d1 = set_word(d1, 3u);                      /* 0x091976 move.w #$3, d1 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], 6u);                /* 0x09197A move.w #$6, d2 */
    r->d[4] = d4;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;

    r->a[7] -= 16u;                                 /* 0x09197E movem.l d4-d7, -(a7) */
    wr32(m, r->a[7] + 0u, d4);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, d6);
    wr32(m, r->a[7] + 12u, d7);
    push_long(m, r, 0x00091988u);                   /* 0x091982 jsr $8ccc8.l */
    if ((rc = Pb_08CCC8(m, r)) < 0) return rc;
    r->d[4] = rd32(m, r->a[7] + 0u);                /* 0x091988 movem.l (a7)+, d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    wr16(m, a5 - 0x0640u, 0u);                      /* 0x09198C clr.w -$640(a5) */
    wr16(m, a5 - 0x0638u, 0u);                      /* 0x091990 clr.w -$638(a5) */
    wr16(m, a5 - 0x0650u, 0u);                      /* 0x091994 clr.w -$650(a5) */
    wr16(m, a5 - 0x0648u, 0u);                      /* 0x091998 clr.w -$648(a5) */
    wr32(m, r->a[4] + 0u, r->d[4]);                 /* 0x09199C movem.l d4-d7, (a4) */
    wr32(m, r->a[4] + 4u, r->d[5]);
    wr32(m, r->a[4] + 8u, r->d[6]);
    wr32(m, r->a[4] + 12u, r->d[7]);
    wr32(m, r->a[6], 0x000919A8u);                  /* 0x0919A0 move.l #$919a8, (a6) */
    r->a[7] += 4u;                                  /* 0x0919A6 rts */
    return 0;
}
