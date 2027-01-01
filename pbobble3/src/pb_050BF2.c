/* ROM 0x050BF2: enqueue 10 palette fade descriptors via 0x002E7E and advance state counter A5-0x46A (routine starts at 0x050BEC..0x050CE0; 0x050BF2 falls inside 0x050BF0 move.w #$19e, -(a7); dead code captured segment-by-segment). */
#include "pb_auto.h"

int Pb_050BF2(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t slot;
        uint32_t src;
        uint32_t ret_pc;
    } k_calls[10] = {
        { 0x019Eu, 0x00127730u, 0x00050C00u }, /* 0x050BEC..0x050BFF (0x050BF2 inside 0x050BF0 move.w) */
        { 0x019Fu, 0x00126FF0u, 0x00050C18u }, /* 0x050C04..0x050C17 */
        { 0x01A0u, 0x00126A70u, 0x00050C30u }, /* 0x050C1C..0x050C2F */
        { 0x01A1u, 0x00126B30u, 0x00050C48u }, /* 0x050C34..0x050C47 */
        { 0x01A2u, 0x00127370u, 0x00050C60u }, /* 0x050C4C..0x050C5F */
        { 0x01A3u, 0x00124B70u, 0x00050C78u }, /* 0x050C64..0x050C77 */
        { 0x01A4u, 0x001266B0u, 0x00050C90u }, /* 0x050C7C..0x050C8F */
        { 0x01A5u, 0x00127530u, 0x00050CA8u }, /* 0x050C94..0x050CA7 */
        { 0x01AAu, 0x001268B0u, 0x00050CC0u }, /* 0x050CAC..0x050CBF */
        { 0x01ABu, 0x001268F0u, 0x00050CD8u }  /* 0x050CC4..0x050CD7 */
    };
    uint32_t a5 = r->a[5];
    uint32_t i = 0u;
    int seg = 1;
    int rc;

    /* Game never reaches 0x050BEC; segment entries stop at 0x002E7E so Pb_002E7E's uninitialized D7 loop is not entered. */
    switch (r->pc) {
    case 0x00050BECu: i = 0u; break;
    case 0x00050C00u: i = 1u; r->a[7] += 8u; break; /* 0x050C00 lea.l $8(a7), a7 */
    case 0x00050C18u: i = 2u; r->a[7] += 8u; break; /* 0x050C18 lea.l $8(a7), a7 */
    case 0x00050C30u: i = 3u; r->a[7] += 8u; break; /* 0x050C30 lea.l $8(a7), a7 */
    case 0x00050C48u: i = 4u; r->a[7] += 8u; break; /* 0x050C48 lea.l $8(a7), a7 */
    case 0x00050C60u: i = 5u; r->a[7] += 8u; break; /* 0x050C60 lea.l $8(a7), a7 */
    case 0x00050C78u: i = 6u; r->a[7] += 8u; break; /* 0x050C78 lea.l $8(a7), a7 */
    case 0x00050C90u: i = 7u; r->a[7] += 8u; break; /* 0x050C90 lea.l $8(a7), a7 */
    case 0x00050CA8u: i = 8u; r->a[7] += 8u; break; /* 0x050CA8 lea.l $8(a7), a7 */
    case 0x00050CC0u: i = 9u; r->a[7] += 8u; break; /* 0x050CC0 lea.l $8(a7), a7 */
    case 0x00050CD8u: r->a[7] += 8u; goto L_050CDC; /* 0x050CD8 lea.l $8(a7), a7 */
    default: seg = 0; break;
    }

    for (; i < sizeof(k_calls) / sizeof(k_calls[0]); i++) {
        push_word(m, r, 0x0010u);                   /* move.w #$10, -(a7) */
        push_word(m, r, k_calls[i].slot);           /* move.w #slot, -(a7) */
        push_long(m, r, k_calls[i].src);            /* move.l #src, -(a7) */
        push_long(m, r, k_calls[i].ret_pc);         /* jsr $2e7e.l */
        if (seg) {
            r->pc = 0x00002E7Eu;
            return 0;
        }
        if ((rc = Pb_002E7E(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 8u;
    }

L_050CDC:
    wr16(m, a5 - 0x046Au, (uint16_t)(rd16(m, a5 - 0x046Au) + 1u)); /* 0x050CDC addq.w #$1, -$46a(a5) */
    if (seg) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x050CE0 rts */
    return 0;
}
