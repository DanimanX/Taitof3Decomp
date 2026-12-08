/* ROM 0x04D612: collision probe step.  Clears the hit mask at $70/$72(a4), then
 * runs three probe points relative to the object position at $8/$c(a4):
 *   - one point from the 4-long record at 0x04D6D0
 *   - two more from the 32-byte record at 0x04D6E0 indexed by the sprite level
 *     word $62(a4) (*32)
 * Each probe calls 0x025676 with D0-D5; a non-zero D1.w means a hit: its low
 * 14 bits are added to the mask word at $70(a4) and D1.w is kept at $72(a4).
 *
 *   04D612 clr.w $72(a4) ; clr.w $70(a4) ; lea $4d6d0(pc),a0
 *   04D620 d2..d5 = (a0), $8(a0), $4(a0), $c(a0)
 *   04D62E movem.l $8(a4),d0-d1 ; d2+=d0 ; d3+=d0 ; d4+=d1 ; d5+=d1
 *   04D63C jsr $25676.l ; 04D642 move.w d1,d0 ; beq ; andi.w #$3fff,d0
 *   04D64A add.w d0,$70(a4) ; move.w d1,$72(a4)
 *   04D652 lea $4d6e0(pc),a0 ; d6 = $62(a4) << 5  (repeated for +0, +$10)
 *   04D6CC rts
 *
 * 0x025676 is not an entry of its own in gl_auto.h: it is jsr 0x0256AA followed
 * by bra 0x025930, both translated, so it is modelled below as the same two
 * calls with the ROM's pushed return address. */
#include "gl_auto.h"

/* ROM 0x025676: push the continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                     /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                         /* 0x02567A bra.w $25930 */
}

/* ROM 0x04D612: sample the three probe points stored at 0x04D6D0 and the three
 * at 0x04D6E4*32-level.. and accumulate the hit mask in $70(a4) / $72(a4). */
int Gl_04D612(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t idx;
    uint16_t w;

    wr16(m, a4 + 0x0072u, 0u);                      /* 0x04D612 clr.w $72(a4) */
    wr16(m, a4 + 0x0070u, 0u);                      /* 0x04D616 clr.w $70(a4) */

    r->d[2] = rd32(m, 0x04D6D0u);                   /* 0x04D620 move.l (a0),d2 */
    r->d[3] = rd32(m, 0x04D6D8u);                   /* 0x04D622 move.l $8(a0),d3 */
    r->d[4] = rd32(m, 0x04D6D4u);                   /* 0x04D626 move.l $4(a0),d4 */
    r->d[5] = rd32(m, 0x04D6DCu);                   /* 0x04D62A move.l $c(a0),d5 */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D62E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] += r->d[0];                             /* 0x04D634 add.l d0,d2 */
    r->d[3] += r->d[0];                             /* 0x04D636 add.l d0,d3 */
    r->d[4] += r->d[1];                             /* 0x04D638 add.l d1,d4 */
    r->d[5] += r->d[1];                             /* 0x04D63A add.l d1,d5 */

    push_long(m, r, 0x04D642u);                     /* 0x04D63C jsr $25676.l */
    if (sub_25676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04D642 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x04D644 beq */
        r->d[0] = set_word(r->d[0],                 /* 0x04D646 andi.w #$3fff,d0 */
                           (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x0070u) + (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0070u, w);                   /* 0x04D64A add.w d0,$70(a4) */
        wr16(m, a4 + 0x0072u, (uint16_t)r->d[1]);   /* 0x04D64E move.w d1,$72(a4) */
    }

    w = (uint16_t)(rd16(m, a4 + 0x0062u) << 5);     /* 0x04D658 move.w $62(a4),d6 ; lsl.w #$5,d6 */
    r->d[6] = set_word(r->d[6], w);
    idx = (int32_t)(int16_t)(uint16_t)r->d[6];

    r->d[2] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x00));  /* 0x04D65E move.l (a0,d6.w),d2 */
    r->d[3] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x08));  /* 0x04D662 move.l $8(a0,d6.w),d3 */
    r->d[4] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x04));  /* 0x04D666 move.l $4(a0,d6.w),d4 */
    r->d[5] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x0C));  /* 0x04D66A move.l $c(a0,d6.w),d5 */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D66E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] += r->d[0];                             /* 0x04D674 add.l d0,d2 */
    r->d[3] += r->d[0];                             /* 0x04D676 add.l d0,d3 */
    r->d[4] += r->d[1];                             /* 0x04D678 add.l d1,d4 */
    r->d[5] += r->d[1];                             /* 0x04D67A add.l d1,d5 */

    push_long(m, r, 0x04D682u);                     /* 0x04D67C jsr $25676.l */
    if (sub_25676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04D682 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x04D684 beq */
        r->d[0] = set_word(r->d[0],                 /* 0x04D686 andi.w #$3fff,d0 */
                           (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x0070u) + (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0070u, w);                   /* 0x04D68A add.w d0,$70(a4) */
        wr16(m, a4 + 0x0072u, (uint16_t)r->d[1]);   /* 0x04D68E move.w d1,$72(a4) */
    }

    r->d[2] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x10));  /* 0x04D698 move.l $10(a0,d6.w),d2 */
    r->d[3] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x18));  /* 0x04D69C move.l $18(a0,d6.w),d3 */
    r->d[4] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x14));  /* 0x04D6A0 move.l $14(a0,d6.w),d4 */
    r->d[5] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x1C));  /* 0x04D6A4 move.l $1c(a0,d6.w),d5 */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D6A8 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] += r->d[0];                             /* 0x04D6AE add.l d0,d2 */
    r->d[3] += r->d[0];                             /* 0x04D6B0 add.l d0,d3 */
    r->d[4] += r->d[1];                             /* 0x04D6B2 add.l d1,d4 */
    r->d[5] += r->d[1];                             /* 0x04D6B4 add.l d1,d5 */

    push_long(m, r, 0x04D6BCu);                     /* 0x04D6B6 jsr $25676.l */
    if (sub_25676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04D6BC move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x04D6BE beq */
        r->d[0] = set_word(r->d[0],                 /* 0x04D6C0 andi.w #$3fff,d0 */
                           (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x0070u) + (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0070u, w);                   /* 0x04D6C4 add.w d0,$70(a4) */
        wr16(m, a4 + 0x0072u, (uint16_t)r->d[1]);   /* 0x04D6C8 move.w d1,$72(a4) */
    }
    r->a[7] += 4u;                                  /* 0x04D6CC rts */
    return 0;
}
