/* ROM 0x051378: loop body of 0x051370..0x0513C2 (0x051370 saves d0-d1/d6-d7 and sets D7=9) drawing 10x8 RLE tilemap blocks via Pb_005430 and restoring d0-d1/d6-d7. */
#include "pb_auto.h"

int Pb_051378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint16_t d0w, d1w, d6w, d7w;
    int rc;

    if (entry_pc == 0x0005137Cu) {
        goto L_05137C;
    }

L_051378:
    r->d[6] = set_word(r->d[6], 0x0007u);           /* 0x051378 move.w #$7, d6 */
    if (entry_pc == 0x00051378u) {
        r->pc = 0x0005137Cu;
        return 0;
    }

L_05137C:
    for (;;) {
        uint32_t d0l;

        d6w = (uint16_t)r->d[6];
        d7w = (uint16_t)r->d[7];
        d1w = (uint16_t)(d6w << 1);                 /* 0x05137C move.w d6, d1 ; 0x051380 lsl.w #$1, d1 */
        d0w = (uint16_t)(d7w << 1);                 /* 0x05137E move.w d7, d0 ; 0x051382 lsl.w #$1, d0 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[0] = set_word(r->d[0], d0w);

        push_long(m, r, r->d[1]);                   /* 0x051384 movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[0]);
        push_word(m, r, 0x0000u);                   /* 0x051388 clr.w -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x05138A clr.w -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x05138C clr.w -(a7) */
        push_word(m, r, 0x0020u);                   /* 0x05138E move.w #$20, -(a7) */

        d0w = (uint16_t)((int16_t)d0w << 2);        /* 0x051392 asl.w #$2, d0 */
        d1w = (uint16_t)((int16_t)d1w << 7);        /* 0x051394 asl.w #$7, d1 */
        d0w = (uint16_t)(d0w + d1w);                /* 0x051396 add.w d1, d0 */
        d0l = (uint32_t)(int32_t)(int16_t)d0w;      /* 0x051398 ext.l d0 */
        d0l += 0x00610000u;                         /* 0x05139A addi.l #$610000, d0 */
        r->d[0] = d0l;
        r->d[1] = set_word(r->d[1], d1w);

        push_long(m, r, d0l);                       /* 0x0513A0 move.l d0, -(a7) */
        push_long(m, r, 0x0016D8FCu);               /* 0x0513A2 move.l #$16d8fc, -(a7) */
        push_long(m, r, 0x000513AEu);               /* 0x0513A8 jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) return rc;

        r->a[7] += 0x10u;                           /* 0x0513AE lea.l $10(a7), a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0513B2 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d6w = (uint16_t)r->d[6];
        if (d6w == 0u) {                            /* 0x0513B6 dbra d6, $5137c */
            r->d[6] = set_word(r->d[6], 0xFFFFu);
            break;
        }
        r->d[6] = set_word(r->d[6], (uint16_t)(d6w - 1u));
    }

    d7w = (uint16_t)r->d[7];
    if (d7w == 0u) {                                /* 0x0513BA dbra d7, $51378 */
        r->d[7] = set_word(r->d[7], 0xFFFFu);
    } else {
        r->d[7] = set_word(r->d[7], (uint16_t)(d7w - 1u));
        entry_pc = 0u;
        goto L_051378;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0513BE movem.l (a7)+, d0-d1/d6-d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->pc = rd32(m, r->a[7]);                       /* 0x0513C2 rts */
    r->a[7] += 4u;
    return 0;
}
