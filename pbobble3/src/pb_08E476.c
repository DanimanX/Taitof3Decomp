/* ROM 0x08E476: wait 16 frames (D7 dbra loop), then spawn object 0x08EC40 and advance task PC to 0x08E4A6. */
#include "pb_auto.h"

/* ROM 0x08EC40: initialize spawned object at A4 with position (D0, D1), velocity from table 0xA65C[D2], and anim D3. */
static int sub_08EC40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    int16_t d2 = (int16_t)(int8_t)r->d[2];          /* 0x08EC54 ext.w d2 */
    int16_t d3;
    int32_t v2, v3;

    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x08EC40 move.w d0, $8(a4) */
    wr16(m, a4 + 12u, (uint16_t)r->d[1]);           /* 0x08EC44 move.w d1, $c(a4) */
    wr16(m, a4 + 10u, 0u);                          /* 0x08EC48 clr.w $a(a4) */
    wr16(m, a4 + 14u, 0u);                          /* 0x08EC4C clr.w $e(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[3]);         /* 0x08EC50 move.w d3, $22(a4) */

    d2 = (int16_t)(d2 * 4);                         /* 0x08EC56..0x08EC58 add.w d2, d2 ; add.w d2, d2 */
    d3 = (int16_t)(d2 - 0x100);                     /* 0x08EC5A..0x08EC5C move.w d2, d3 ; subi.w #$100, d3 */

    r->a[0] = 0x0000A65Cu;                          /* 0x08EC60 lea.l $a65c.l, a0 */
    v3 = (int32_t)rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)d3); /* 0x08EC66 move.l (a0, d3.w), d3 */
    v2 = (int32_t)rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)d2); /* 0x08EC6A move.l (a0, d2.w), d2 */
    v2 *= 0x18;                                     /* 0x08EC6E muls.l #$18, d2 */
    v3 *= 0x18;                                     /* 0x08EC76 muls.l #$18, d3 */
    r->d[2] = (uint32_t)v2;
    r->d[3] = (uint32_t)v3;
    wr32(m, a4 + 0x10u, (uint32_t)v2);              /* 0x08EC7E move.l d2, $10(a4) */
    wr32(m, a4 + 0x14u, (uint32_t)v3);              /* 0x08EC82 move.l d3, $14(a4) */
    wr32(m, a6, 0x0008EC8Eu);                       /* 0x08EC86 move.l #$8ec8e, (a6) */
    r->a[7] += 4u;                                  /* 0x08EC8C rts */
    return 0;
}

/* ROM 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and call handler arg0. */
static int sub_08A49C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t slot;

    wr32(m, a5 + 0x2410u, rd32(m, r->a[7] + 4u));   /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */
    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t fn = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], fn);                   /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (fn == 0x0008EC40u) {
                sub_08EC40(m, r);
            } else {
                return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

int Pb_08E476(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7 = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x08E476 dbra d7, $8e46c */

    r->d[7] = set_word(r->d[7], d7);
    if (d7 != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E476u);         /* 0x08E46C move.l #$8e476, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E474 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0xFFC8u);           /* 0x08E47A move.w #$ffc8, d0 */
    r->d[1] = set_word(r->d[1], 0x0120u);           /* 0x08E47E move.w #$120, d1 */
    r->d[2] = set_word(r->d[2], 0x0020u);           /* 0x08E482 move.w #$20, d2 */
    r->d[3] = set_word(r->d[3], 0x01A3u);           /* 0x08E486 move.w #$1a3, d3 */
    push_long(m, r, 0x0008EC40u);                   /* 0x08E48A move.l #$8ec40, -(a7) */
    push_long(m, r, 0x0008E496u);                   /* 0x08E490 jsr $8a49c.l */
    if (sub_08A49C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x08E496 addq.w #$4, a7 */
    wr8(m, a5 - 0x03EEu, 0u);                       /* 0x08E498 sf.b -$3ee(a5) */
    wr32(m, a5 - 0x03DAu, 0x0008E4A6u);             /* 0x08E49C move.l #$8e4a6, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E4A4 rts */
    return 0;
}
