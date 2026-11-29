/* ROM 0x161F4E: floor probe 0x18 pixels right of A4+0x46 at height A4+0x4A.
 * 0x0BD642 returns D0 = 0x7FFF (and A0 = 0x0BD5AE) when the probe is off the
 * map; otherwise keep D1 = the hit id and, when the hit is less than 4 pixels
 * below A4+0x4A, store the id - 1 into +0xBC and the hit record's four words
 * into +0xBE..+0xC4 and answer -1. Every other case answers 0.
 *
 *   161F4E  d0 = $46(a4) + $18 ; d1 = $4a(a4) ; jsr $bd642.l
 *   161F60  cmpi.w #$7fff,d0 ; beq -> 161F76
 *   161F68  d1 = d0 ; d0 -= $4a(a4) ; cmpi.w #$4,d0 ; blt -> 161F7A
 *   161F76  moveq #$0,d0 ; rts
 *   161F7A  subq.w #$1,d0 ; $bc(a4) = d0 ; $be..$c4(a4) = (a0)..$6(a0)
 *   161F96  moveq #$ff,d0 ; rts */
#include "ea_auto.h"

/* ROM 0x0BD642: floor/edge lookup. D0 = world Y (A4+0x4A + 4), D1 = world X
 * (A4+0x46). Returns D0 = the ladder/floor id and A0 = its record (0x0BD5AE
 * and 0x7FFF when out of range). Saves D2. Entered by jsr. */
static void Sub_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t saved2 = (uint16_t)d2;

    /* 0x0BD642 move.w d2,-(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], saved2);

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));   /* 0x0BD648 asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))     /* 0x0BD64A bcc */
        goto out;

    d2 = set_word(d2, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au))); /* 0x0BD650 */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1));   /* 0x0BD656 asr.w #1 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))     /* 0x0BD658 bcc */
        goto out;

    a0 = rd32(m, a5 + 0x0988u);                    /* 0x0BD65E movea.l $988(a5),a0 */
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2))); /* 0x0BD662 */
    d0 = set_word(d0, (uint16_t)-(int16_t)(uint16_t)d0);         /* 0x0BD666 neg.w */
    /* 0x0BD668 adda.w -$2(a0,d0.w*2),a0 (brief ext 0x02FE: scale 2, disp -2);
     * the offset is added to the ORIGINAL a0, not to the addressing result. */
    {
        uint32_t src = a0 + (uint32_t)(int32_t)((int16_t)(uint16_t)d0 * 2) - 2u;
        a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, src);
    }

    a0 += 4u;                                      /* 0x0BD66C/0x0BD66E cancel out */
    while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0)) {       /* 0x0BD670 bgt */
        a0 += 4u;                                  /* 0x0BD66E addq.w #$4,a0 */
    }
    d0 = set_word(d0, rd16(m, a0));                /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);           /* 0x0BD676 adda.w (a0),a0 */
    goto pop;

out:                                               /* 0x0BD67C */
    d0 = set_word(d0, 0x7FFFu);
    a0 = 0x000BD5AEu;                              /* 0x0BD680 movea.l #$bd5ae,a0 */

pop:
    r->d[2] = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[7]);    /* 0x0BD678 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0BD67A rts */
}

int Ea_161F4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));           /* 0x161F4E */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0018u)); /* 0x161F52 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));           /* 0x161F56 */

    push_long(m, r, 0x00161F60u);                  /* 0x161F5A jsr $bd642.l */
    Sub_BD642(m, r);

    if ((uint16_t)r->d[0] == 0x7FFFu) {            /* 0x161F60 beq.w $161f76 */
        r->d[0] = 0u;                              /* 0x161F76 moveq #$0,d0 */
    } else {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);           /* 0x161F68 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                               - rd16(m, a4 + 0x004Au))); /* 0x161F6A */
        if ((int16_t)(uint16_t)r->d[0] < 4) {      /* 0x161F6E blt.w $161f7a */
            uint32_t a0 = r->a[0];

            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x161F7A */
            wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);          /* 0x161F7C */
            wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x0u));         /* 0x161F80 */
            wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x2u));         /* 0x161F84 */
            wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x4u));         /* 0x161F8A */
            wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x6u));         /* 0x161F90 */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x161F96 moveq #$ff,d0 */
        } else {
            r->d[0] = 0u;                          /* 0x161F76 moveq #$0,d0 */
        }
    }
    r->a[7] += 4u;                                 /* 0x161F98 rts */
    return 0;
}
