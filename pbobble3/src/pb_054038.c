/* ROM 0x054038: draw timer/digit sprites from 0x135A70 and 0x135A48 tables (mid-routine segments via r->pc; calls data at 0x12BFE4 and mid-instruction 0x002AE0). */
#include "pb_auto.h"

int Pb_054038(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t q;

    switch (entry_pc) {
    case 0x00054050u:
        goto L_054050;
    case 0x00054090u:
        goto L_054090;
    case 0x000540B2u:
        goto L_0540B2;
    default:
        break;
    }

    r->a[7] -= 12u;                                 /* 0x054038 movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);

    a0 = 0x00135A70u;                               /* 0x05403C lea.l $135a70.l, a0 */
    d0 = set_word(d0, (uint16_t)d1);                /* 0x054042 move.w d1, d0 */
    d1 = set_word(d1, (uint16_t)d2);                /* 0x054044 move.w d2, d1 */
    d2 = set_word(d2, 0x01B6u);                     /* 0x054046 move.w #$1b6, d2 */
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    push_long(m, r, 0x00054050u);                   /* 0x05404A jsr $12bfe4.l (0x12BFE4 holds sprite/tile data, not code) */
    r->pc = 0x0012BFE4u;
    return 0;

L_054050:
    d0 = rd32(m, r->a[7] + 0u);                     /* 0x054050 movem.l (a7)+, d0-d2 */
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d1 = set_word(d1, (uint16_t)(d1 + 0x0010u));    /* 0x054054 addi.w #$10, d1 */
    d2 = set_word(d2, (uint16_t)(d2 + 0x0010u));    /* 0x054058 addi.w #$10, d2 */
    a0 = 0x00135A48u;                               /* 0x05405C lea.l $135a48.l, a0 */
    d1 = set_word(d1, (uint16_t)(d1 - 4u));         /* 0x054062 subq.w #$4, d1 */

    d0 = (uint32_t)(int32_t)(int16_t)d0;            /* 0x054064 ext.l d0 */
    q = d0 / 0x003Cu;                               /* 0x054066 divu.w #$3c, d0 */
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0x003Cu) << 16) | q;
    }

    d0 = (uint32_t)(int32_t)(int16_t)d0;            /* 0x05406A ext.l d0 */
    q = d0 / 0x000Au;                               /* 0x05406C divu.w #$a, d0 */
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0x000Au) << 16) | q;
    }

    if ((uint16_t)d0 != 0u) {                       /* 0x054070..0x054072 tst.w d0 ; beq.b $54096 */
        d1 = set_word(d1, (uint16_t)(d1 - 4u));     /* 0x054074 subq.w #$4, d1 */
        push_word(m, r, 0x0000u);                   /* 0x054076 move.w #$0, -(a7) */
        push_word(m, r, 0x01B6u);                   /* 0x05407A move.w #$1b6, -(a7) */
        push_word(m, r, (uint16_t)d2);              /* 0x05407E move.w d2, -(a7) */
        push_word(m, r, (uint16_t)d1);              /* 0x054080 move.w d1, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x054082 move.w #$0, -(a7) */
        push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x054086 move.l (a0, d0.w * 4), -(a7) */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        push_long(m, r, 0x00054090u);               /* 0x05408A jsr $2ae0.l (0x002AE0 is mid-instruction inside Pb_002ACA) */
        r->pc = 0x00002AE0u;
        return 0;

L_054090:
        r->a[7] += 14u;                             /* 0x054090 lea.l $e(a7), a7 */
        d1 = set_word(d1, (uint16_t)(d1 + 8u));     /* 0x054094 addq.w #$8, d1 */
    }

    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x054096 swap d0 */
    push_word(m, r, 0x0000u);                       /* 0x054098 move.w #$0, -(a7) */
    push_word(m, r, 0x01B6u);                       /* 0x05409C move.w #$1b6, -(a7) */
    push_word(m, r, (uint16_t)d2);                  /* 0x0540A0 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)d1);                  /* 0x0540A2 move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0540A4 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x0540A8 move.l (a0, d0.w * 4), -(a7) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, 0x000540B2u);                   /* 0x0540AC jsr $2ae0.l (0x002AE0 is mid-instruction inside Pb_002ACA) */
    r->pc = 0x00002AE0u;
    return 0;

L_0540B2:
    r->a[7] += 14u;                                 /* 0x0540B2 lea.l $e(a7), a7 */
    if (entry_pc != 0u) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x0540B6 rts */
    return 0;
}
