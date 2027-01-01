/* ROM 0x049CEE: enqueue 4-palette-row transfer blocks via unrelocated kernel call 0x002E7E (mid-0x002E5C); captured segment-by-segment. */
#include "pb_auto.h"

int Pb_049CEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i = 0u;
    int seg = 1;
    int rc;

    switch (r->pc) {
    case 0x00049CEEu: break;
    case 0x00049D08u: i = 0u; goto L_resume_step;    /* 0x049D08..0x049D0E */
    case 0x00049D22u: i = 1u; goto L_resume_step;    /* 0x049D22..0x049D28 */
    case 0x00049D3Cu: i = 2u; goto L_resume_step;    /* 0x049D3C..0x049D42 */
    case 0x00049D56u: i = 3u; goto L_resume_step;    /* 0x049D56..0x049D5C */
    default: seg = 0; break;
    }

    r->a[1] = rd32(m, r->a[0] + r->d[0]);           /* 0x049CEE movea.l (a0, d0.l), a1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x0472u)); /* 0x049CF2 move.w -$472(a5), d1 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[1]));  /* 0x049CF6 move.w (a1)+, d7 */
    r->a[1] += 2u;

L_049CF8:
    r->d[2] = rd32(m, r->a[1]);                     /* 0x049CF8 move.l (a1)+, d2 */
    r->a[1] += 4u;
    i = 0u;

    for (; i < 4u; i++) {
        uint32_t ret_pc;

        switch (i) {
        case 0u: ret_pc = 0x00049D08u; break;       /* 0x049CFA..0x049D02 */
        case 1u: ret_pc = 0x00049D22u; break;       /* 0x049D14..0x049D1C */
        case 2u: ret_pc = 0x00049D3Cu; break;       /* 0x049D2E..0x049D36 */
        default: ret_pc = 0x00049D56u; break;       /* 0x049D48..0x049D50 */
        }

        push_word(m, r, 0x0010u);                   /* move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* move.w d1, -(a7) */
        push_long(m, r, r->d[2]);                   /* move.l d2, -(a7) */
        push_long(m, r, ret_pc);                    /* jsr $2e7e.l */
        if (seg) {
            r->pc = 0x00002E7Eu;
            return 0;
        }
        if ((rc = Pb_002E7E(m, r)) < 0) {
            return rc;
        }
L_resume_step:
        r->a[7] += 8u;                              /* lea.l $8(a7), a7 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* addq.w #$1, d1 */
        r->d[2] += 0x40u;                           /* addi.l #$40, d2 */
    }

    {
        uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x049D62 dbra d7, $49cf8 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            goto L_049CF8;
        }
    }

    r->d[2] = rd32(m, r->a[7]);                     /* 0x049D66 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    if (seg) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x049D6A rts */
    return 0;
}
