/* ROM 0x090568: draw a 7x6 wrapped grid of background map tiles via sub_0905CA. */
#include "pb_auto.h"

/* ROM 0x0905CA: draw one map/scroll tile sprite at (D2, D3) offset by *(A5+0x3016)->+4. */
static int sub_0905CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];

    /* 0x0905CA movem.l d2-d3/a0, -(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = rd32(m, a5 + 0x3016u);                 /* 0x0905CE movea.l $3016(a5), a0 */
    a0 = rd32(m, a0 + 4u);                      /* 0x0905D2 movea.l $4(a0), a0 */
    d2 = (uint16_t)(d2 + rd16(m, a0 + 4u));     /* 0x0905D6 add.w $4(a0), d2 */
    d3 = (uint16_t)(d3 + rd16(m, a0 + 6u));     /* 0x0905DA add.w $6(a0), d3 */

    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);

    push_word(m, r, rd16(m, a0 + 8u));          /* 0x0905DE move.w $8(a0), -(a7) */
    push_word(m, r, 0x01A2u);                   /* 0x0905E2 move.w #$1a2, -(a7) */
    push_word(m, r, d3);                        /* 0x0905E6 move.w d3, -(a7) */
    push_word(m, r, d2);                        /* 0x0905E8 move.w d2, -(a7) */
    push_word(m, r, 0u);                        /* 0x0905EA move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a0));               /* 0x0905EE move.l (a0), -(a7) */
    push_long(m, r, 0x000905F6u);               /* 0x0905F0 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 14u;                             /* 0x0905F6 lea.l $e(a7), a7 */

    /* 0x0905FA movem.l (a7)+, d2-d3/a0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                          /* 0x0905FE rts */
    return 0;
}

int Pb_090568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d4, d5, d6, d7;

    d5 = 0xFF40u;                               /* 0x090568 move.w #$ff40, d5 */
    d7 = 0x0005u;                               /* 0x09056C move.w #$5, d7 */
    for (;;) {
        d3 = (uint16_t)(d5 + rd16(m, a4 + 0x5Au) + rd16(m, a5 + 0x300Au)); /* 0x090570..0x090576 */
        if ((int16_t)d3 < (int16_t)0xFFB4u) {   /* 0x09057A..0x09057E cmpi.w #$ffb4, d3 ; bge.b $90584 */
            d3 = (uint16_t)(d3 + 0x0180u);      /* 0x090580 addi.w #$180, d3 */
        }
        if ((int16_t)d3 > 0x0134) {             /* 0x090584..0x090588 cmpi.w #$134, d3 ; ble.b $9058e */
            d3 = (uint16_t)(d3 - 0x0180u);      /* 0x09058A subi.w #$180, d3 */
        }

        d4 = 0xFF20u;                           /* 0x09058E move.w #$ff20, d4 */
        d6 = 0x0006u;                           /* 0x090592 move.w #$6, d6 */
        for (;;) {
            d2 = (uint16_t)(d4 + rd16(m, a4 + 0x58u) + rd16(m, a5 + 0x3006u)); /* 0x090596..0x09059C */
            if ((int16_t)d2 < (int16_t)0xFFC0u) { /* 0x0905A0..0x0905A4 cmpi.w #$ffc0, d2 ; bge.b $905aa */
                d2 = (uint16_t)(d2 + 0x01C0u);  /* 0x0905A6 addi.w #$1c0, d2 */
            }
            if ((int16_t)d2 > 0x0180) {         /* 0x0905AA..0x0905AE cmpi.w #$180, d2 ; ble.b $905b4 */
                d2 = (uint16_t)(d2 - 0x01C0u);  /* 0x0905B0 subi.w #$1c0, d2 */
            }

            r->d[2] = set_word(r->d[2], d2);
            r->d[3] = set_word(r->d[3], d3);
            r->d[4] = set_word(r->d[4], d4);
            r->d[5] = set_word(r->d[5], d5);
            r->d[6] = set_word(r->d[6], d6);
            r->d[7] = set_word(r->d[7], d7);
            push_long(m, r, 0x000905B8u);       /* 0x0905B4 bsr.w $905ca */
            sub_0905CA(m, r);

            d4 = (uint16_t)(d4 + 0x0040u);      /* 0x0905B8 addi.w #$40, d4 */
            d6 = (uint16_t)(d6 - 1u);           /* 0x0905BC dbra d6, $90596 */
            if (d6 == 0xFFFFu) {
                break;
            }
        }

        d5 = (uint16_t)(d5 + 0x0040u);          /* 0x0905C0 addi.w #$40, d5 */
        d7 = (uint16_t)(d7 - 1u);               /* 0x0905C4 dbra d7, $90570 */
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                              /* 0x0905C8 rts */
    return 0;
}
