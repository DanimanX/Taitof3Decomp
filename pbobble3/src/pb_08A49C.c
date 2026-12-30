/* ROM 0x08A49C: allocate an object slot in A5+0xA10 (128 slots, 0x30-byte data at A5+0xC10) and call its init routine. */
#include "pb_auto.h"

/* ROM 0x08EC40: init bullet/particle object fields from angle D2.b and param D3.w. */
static int sub_08EC40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x0000A65Cu;
    uint16_t d2_w = (uint16_t)(int16_t)(int8_t)r->d[2]; /* 0x08EC54 ext.w d2 */
    uint16_t d3_w;
    uint32_t d2, d3;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x08EC40 move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x08EC44 move.w d1, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x08EC48 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x08EC4C clr.w $e(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[3]);         /* 0x08EC50 move.w d3, $22(a4) */

    d2_w = (uint16_t)(d2_w << 2);                   /* 0x08EC56..0x08EC58 add.w d2, d2 ; add.w d2, d2 */
    d3_w = (uint16_t)(d2_w - 0x0100u);              /* 0x08EC5A..0x08EC5C move.w d2, d3 ; subi.w #$100, d3 */

    d3 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3_w); /* 0x08EC60..0x08EC66 */
    d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d2_w); /* 0x08EC6A */
    d2 = (uint32_t)((int32_t)d2 * 0x18);            /* 0x08EC6E muls.l #$18, d2 */
    d3 = (uint32_t)((int32_t)d3 * 0x18);            /* 0x08EC76 muls.l #$18, d3 */

    wr32(m, a4 + 0x10u, d2);                        /* 0x08EC7E move.l d2, $10(a4) */
    wr32(m, a4 + 0x14u, d3);                        /* 0x08EC82 move.l d3, $14(a4) */
    wr32(m, r->a[6], 0x0008EC8Eu);                  /* 0x08EC86 move.l #$8ec8e, (a6) */

    r->a[0] = a0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                  /* 0x08EC8C rts */
    return 0;
}

/* ROM 0x08EDA4: init moving sprite object fields from speed D0.w, pos (D1.w, D2.w), angle D3.b, draw fn A0. */
static int sub_08EDA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = 0x0000A65Cu;
    uint16_t d0_w = (uint16_t)((uint16_t)r->d[0] + 3u); /* 0x08EDA4 addq.w #$3, d0 */
    int32_t d0_s = (int32_t)(int16_t)d0_w;          /* 0x08EDA6 ext.l d0 */
    uint16_t d3_w = (uint16_t)(int16_t)(int8_t)r->d[3]; /* 0x08EDA8 ext.w d3 */
    uint16_t d4_w;
    uint32_t d3, d4;

    d3_w = (uint16_t)(d3_w << 2);                   /* 0x08EDAA..0x08EDAC add.w d3, d3 ; add.w d3, d3 */
    d4_w = (uint16_t)(d3_w - 0x0100u);              /* 0x08EDAE..0x08EDB0 move.w d3, d4 ; subi.w #$100, d4 */

    d4 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d4_w); /* 0x08EDB4..0x08EDBA */
    d3 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d3_w); /* 0x08EDBE */
    d3 = (uint32_t)((int32_t)d3 * d0_s);            /* 0x08EDC2 muls.l d0, d3 */
    d4 = (uint32_t)((int32_t)d4 * d0_s);            /* 0x08EDC6 muls.l d0, d4 */

    wr16(m, a4 + 0x08u, (uint16_t)r->d[1]);         /* 0x08EDCA move.w d1, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[2]);         /* 0x08EDCE move.w d2, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x08EDD2 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x08EDD6 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, d3);                        /* 0x08EDDA move.l d3, $10(a4) */
    wr32(m, a4 + 0x14u, d4);                        /* 0x08EDDE move.l d4, $14(a4) */
    wr32(m, a4 + 0x1Cu, r->a[0]);                   /* 0x08EDE2 move.l a0, $1c(a4) */
    wr32(m, r->a[6], 0x0008EDEEu);                  /* 0x08EDE6 move.l #$8edee, (a6) */

    r->d[0] = (uint32_t)d0_s;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x08EDEC rts */
    return 0;
}

/* ROM 0x08EE4A: init 4-corner frame sprites and advance state to 0x08EF04. */
static int sub_08EE4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 0x28u, 0xFFFFu);                   /* 0x08EE4A move.w #$ffff, $28(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)(rd16(m, a4 + 0x28u) + 1u)); /* 0x08EE50 addq.w #$1, $28(a4) -> 0 */
    /* 0x08EE54..0x08EE6C: $28(a4) is always 0 here, so cmpi.w #$6 branches to 0x08EE6C and divu.w #$3 yields 0. */
    r->a[0] = 0x0008EF12u;                          /* 0x08EE70 lea.l $8ef12(pc), a0 */
    d0 = rd32(m, r->a[0]);                          /* 0x08EE74 move.l (a0, d0.w * 4), d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x08EE78 beq.w $8ef08 */
        static const struct { uint16_t flg, pal, y, x; uint32_t ret; } quads[4] = {
            { 0u, 0x01A6u, 0x0054u, 0x0060u, 0x0008EE98u },
            { 2u, 0x01A6u, 0x0074u, 0x0060u, 0x0008EEB8u },
            { 1u, 0x01A6u, 0x0054u, 0x00A0u, 0x0008EED8u },
            { 3u, 0x01A6u, 0x0074u, 0x00A0u, 0x0008EEF8u },
        };
        int i;
        for (i = 0; i < 4; i++) {                   /* 0x08EE7C..0x08EEF8 */
            push_word(m, r, quads[i].flg);
            push_word(m, r, quads[i].pal);
            push_word(m, r, quads[i].y);
            push_word(m, r, quads[i].x);
            push_word(m, r, 0u);
            push_long(m, r, d0);
            push_long(m, r, quads[i].ret);
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;
        }
        wr32(m, r->a[6], 0x0008EF04u);              /* 0x08EEFC move.l #$8ef04, (a6) */
    } else {
        /* 0x08EF08 (no capture reaches it yet, not counted) */
        wr32(m, r->a[6], 0u);
    }
    r->a[7] += 4u;                                  /* 0x08EF02 rts */
    return 0;
}

int Pb_08A49C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) { /* 0x08A4B6..0x08A4D6 */
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            switch (target) {
            case 0x0008E1F4u: wr32(m, r->a[6], 0x0008E1FCu); r->a[7] += 4u; break; /* 0x08E1F4 */
            case 0x0008E876u: wr32(m, r->a[6], 0x0008E87Eu); r->a[7] += 4u; break; /* 0x08E876 */
            case 0x0008EA04u: wr32(m, r->a[6], 0x0008EA0Cu); r->a[7] += 4u; break; /* 0x08EA04 */
            case 0x0008EA46u: wr32(m, r->a[6], 0x0008EA4Eu); r->a[7] += 4u; break; /* 0x08EA46 */
            case 0x0008EA88u: wr32(m, r->a[6], 0x0008EA90u); r->a[7] += 4u; break; /* 0x08EA88 */
            case 0x0008EACCu: wr32(m, r->a[6], 0x0008EAD4u); r->a[7] += 4u; break; /* 0x08EACC */
            case 0x0008EC40u: sub_08EC40(m, r); break;
            case 0x0008EDA4u: sub_08EDA4(m, r); break;
            case 0x0008EE4Au: sub_08EE4A(m, r); break;
            case 0x0008EF90u: wr32(m, r->a[6], 0x0008EF98u); r->a[7] += 4u; break; /* 0x08EF90 */
            case 0x0008F14Au: wr32(m, r->a[6], 0x0008F152u); r->a[7] += 4u; break; /* 0x08F14A */
            default: return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u)); /* 0x08A4CC */
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}
