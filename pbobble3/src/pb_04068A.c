/* ROM 0x04068A: dead/unrelocated task subroutine (calls mid-instruction 0059D6, 002F54 rts, Pb_002E7E palette fade, and unrelocated 0x12Dxxx targets around trap #5 yields). */
#include "pb_auto.h"

static void trap5_04068A(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, 0x0094u);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = 0x00001108u;
}

int Pb_04068A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x0004068Cu: goto L_04068C;
    case 0x00040692u: goto L_040692;
    case 0x0004069Au: goto L_04069A;
    case 0x000406B4u: goto L_0406B4;
    case 0x000406BAu: goto L_0406BA;
    case 0x000406C0u: goto L_0406C0;
    case 0x000406C6u: goto L_0406C6;
    case 0x000406C8u: goto L_0406C8;
    case 0x000406CEu: goto L_0406CE;
    case 0x000406D0u: goto L_0406D0;
    default: break;
    }

    trap5_04068A(m, r, 0x0004068Cu);                /* 0x04068A trap #$5 -> 001108 */
    return 0;

L_04068C:
    push_long(m, r, 0x00040692u);                   /* 0x04068C jsr $59d6.l (mid-instruction inside 0059D4) */
    r->pc = 0x000059D6u;
    return 0;

L_040692:
    push_long(m, r, 0x00040698u);                   /* 0x040692 jsr $2f54.l */
    r->a[7] += 4u;                                  /* 0x002F54 rts */
    r->pc = 0x00040698u;                            /* 0x040698 trap #$5 */
    return 0;

L_04069A:
    push_word(m, r, 0x0001u);                       /* 0x04069A move.w #$1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04069E move.w #$0, -(a7) */
    push_long(m, r, 0x0000326Au);                   /* 0x0406A2 move.l #$326a, -(a7) */
    push_long(m, r, 0x000406AEu);                   /* 0x0406A8 jsr $2e7e.l */
    if ((rc = Pb_002E7E(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0406AE lea.l $8(a7), a7 */
    r->pc = 0x000406B2u;                            /* 0x0406B2 trap #$5 */
    return 0;

L_0406B4:
    push_long(m, r, 0x000406BAu);                   /* 0x0406B4 jsr $12df52.l (ROM data, not code) */
    r->pc = 0x0012DF52u;
    return 0;

L_0406BA:
    push_long(m, r, 0x000406C0u);                   /* 0x0406BA jsr $12df9e.l (ROM data, not code) */
    r->pc = 0x0012DF9Eu;
    return 0;

L_0406C0:
    push_long(m, r, 0x000406C6u);                   /* 0x0406C0 jsr $12dd0a.l (ROM data, not code) */
    r->pc = 0x0012DD0Au;
    return 0;

L_0406C6:
    trap5_04068A(m, r, 0x000406C8u);                /* 0x0406C6 trap #$5 -> 001108 */
    return 0;

L_0406C8:
    push_long(m, r, 0x000406CEu);                   /* 0x0406C8 jsr $12d37e.l (ROM data, not code) */
    r->pc = 0x0012D37Eu;
    return 0;

L_0406CE:
    trap5_04068A(m, r, 0x000406D0u);                /* 0x0406CE trap #$5 -> 001108 */
    return 0;

L_0406D0:
    r->pc = rd32(m, r->a[7]);                       /* 0x0406D0 rts */
    r->a[7] += 4u;
    return 0;
}
