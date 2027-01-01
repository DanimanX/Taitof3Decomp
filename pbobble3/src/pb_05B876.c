/* ROM 0x05B876: UNVERIFIED (in unver_ok.tsv; mid-routine entry inside 0x05B832 pushing args and calling 0x12BD1E which holds ROM data, not code): push args, call 0x12BD1E and 0x05B950, then draw sprite list from 0x13D270[D0.w]. */
#include "pb_auto.h"

/* partial 0x05B950: push sprite args and call 0x12BD1E (ROM data table, not code). */
static int sub_05B950(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0x0058u;                         /* 0x05B950 move.w #$58, d0 */
    uint16_t d7w = 0x0008u;                         /* 0x05B954 moveq #$8, d7 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = (uint32_t)d7w;

    push_word(m, r, 0x0005u);                       /* 0x05B956 move.w #$5, -(a7) */
    push_word(m, r, 0x01A1u);                       /* 0x05B95A move.w #$1a1, -(a7) */
    push_word(m, r, 0x0002u);                       /* 0x05B95E move.w #$2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x05B962 move.w #$0, -(a7) */
    push_word(m, r, 0x0038u);                       /* 0x05B966 move.w #$38, -(a7) */
    push_word(m, r, d0w);                           /* 0x05B96A move.w d0, -(a7) */
    push_long(m, r, 0x001671DEu);                   /* 0x05B96C move.l #$1671de, -(a7) */
    push_long(m, r, 0x0005B978u);                   /* 0x05B972 jsr $12bd1e.l (ROM data, not code) */
    r->pc = 0x0012BD1Eu;
    return 0;
}

int Pb_05B876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t d0;
    uint16_t d1w;

    push_word(m, r, 0x0000u);                       /* 0x05B876 move.w #$0, -(a7) */
    push_word(m, r, 0x0068u);                       /* 0x05B87A move.w #$68, -(a7) */
    push_word(m, r, 0x0068u);                       /* 0x05B87E move.w #$68, -(a7) */
    push_long(m, r, 0x0015EFAAu);                   /* 0x05B882 move.l #$15efaa, -(a7) */
    push_long(m, r, 0x0005B88Eu);                   /* 0x05B888 jsr $12bd1e.l (ROM data, not code) */
    r->pc = 0x0012BD1Eu;
    return 0;

    r->a[7] += 16u;                                 /* 0x05B88E lea.l $10(a7), a7 */
    push_long(m, r, r->d[0]);                       /* 0x05B892 movem.l d0, -(a7) */
    push_long(m, r, 0x0005B89Au);                   /* 0x05B896 bsr.w $5b950 */
    sub_05B950(m, r);
    return 0;

    r->d[0] = rd32(m, r->a[7]);                     /* 0x05B89A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    a0 = rd32(m, 0x0013D270u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x05B89E..0x05B8A4 */
    r->a[0] = a0;

    for (;;) {
        d0 = rd32(m, a0);                           /* 0x05B8A8 move.l (a0), d0 */
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x05B8AA beq.b $5b8de */
            break;
        }
        d1w = rd16(m, a0 + 8u);                     /* 0x05B8AC move.w $8(a0), d1 */
        if (d1w == 0u) {                            /* 0x05B8B0 bne.b $5b8b6 */
            d1w = rd16(m, r->a[4] + 0x0022u);       /* 0x05B8B2 move.w $22(a4), d1 */
        }
        r->d[1] = set_word(r->d[1], d1w);
        push_word(m, r, rd16(m, a0 + 0x0Au));       /* 0x05B8B6 move.w $a(a0), -(a7) */
        push_word(m, r, d1w);                       /* 0x05B8BA move.w d1, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x05B8BC move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x05B8C0 move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a0 + 6u));          /* 0x05B8C4 move.w $6(a0), -(a7) */
        push_word(m, r, rd16(m, a0 + 4u));          /* 0x05B8C8 move.w $4(a0), -(a7) */
        push_long(m, r, d0);                        /* 0x05B8CC move.l d0, -(a7) */
        push_long(m, r, 0x0005B8D4u);               /* 0x05B8CE jsr $12bd1e.l (ROM data, not code) */
        r->pc = 0x0012BD1Eu;
        return 0;

        r->a[7] += 16u;                             /* 0x05B8D4 lea.l $10(a7), a7 */
        a0 += 12u;                                  /* 0x05B8D8..0x05B8DC lea.l $c(a0), a0 ; bra.b $5b8a8 */
        r->a[0] = a0;
    }

    r->a[7] += 4u;                                  /* 0x05B8DE rts */
    return 0;
}
