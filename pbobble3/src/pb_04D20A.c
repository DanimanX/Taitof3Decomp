/* ROM 0x04D20A: dead continuation of 0x04D1EE (unreachable behind cmpi.w #$2, $1ffffe.l; unrelocated kernel calls $002E7E, $005430, $0055D6 and trap #4/#5 yields). */
#include "pb_auto.h"

/* Push 68020 format-0 exception frame and branch to trap vector handler. */
static void trap_frame_04D20A(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

int Pb_04D20A(const f3mem_t *m, f3regs_t *r)
{
    /* Game never reaches 0x04D20A (0x04D1EE tests ROM 0x1FFFFE == 2, actual 3); mid-routine segments cover all instructions. */
    switch (r->pc) {
    case 0x0004D21Eu: goto L_04D21E;
    case 0x0004D224u: goto L_04D224;
    case 0x0004D240u: goto L_04D240;
    case 0x0004D24Cu: goto L_04D24C;
    case 0x0004D260u: goto L_04D260;
    case 0x0004D266u: goto L_04D266;
    case 0x0004D27Au: goto L_04D27A;
    case 0x0004D280u: goto L_04D280;
    case 0x0004D29Cu: goto L_04D29C;
    case 0x0004D2A8u: goto L_04D2A8;
    case 0x0004D2BCu: goto L_04D2BC;
    case 0x0004D2C2u: goto L_04D2C2;
    default: break;
    }

    push_word(m, r, 0x0010u);                       /* 0x04D20A move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D20E move.w #$20, -(a7) */
    push_long(m, r, 0x00125A30u);                   /* 0x04D212 move.l #$125a30, -(a7) */
    push_long(m, r, 0x0004D21Eu);                   /* 0x04D218 jsr $2e7e.l (unrelocated mid-fn call) */
    r->pc = 0x00002E7Eu;
    return 0;

L_04D21E:
    r->a[7] += 8u;                                  /* 0x04D21E lea.l $8(a7), a7 */
    trap_frame_04D20A(m, r, 0x0094u, 0x0004D224u, 0x00001108u); /* 0x04D222 trap #$5 */
    return 0;

L_04D224:
    push_word(m, r, 0x0000u);                       /* 0x04D224 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D226 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D228 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D22A move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x04D22E pea.l $613000.l */
    push_long(m, r, 0x0016ED00u);                   /* 0x04D234 move.l #$16ed00, -(a7) */
    push_long(m, r, 0x0004D240u);                   /* 0x04D23A jsr $5430.l (unrelocated mid-loop call) */
    r->pc = 0x00005430u;
    return 0;

L_04D240:
    r->a[7] += 0x10u;                               /* 0x04D240 lea.l $10(a7), a7 */
    push_long(m, r, 0x000000B4u);                   /* 0x04D244 move.l #$b4, -(a7) */
    r->sr &= ~0x000Fu;
    trap_frame_04D20A(m, r, 0x0090u, 0x0004D24Cu, 0x000010C0u); /* 0x04D24A trap #$4 */
    return 0;

L_04D24C:
    r->a[7] += 4u;                                  /* 0x04D24C addq.l #$4, a7 */
    push_long(m, r, 0x00613000u);                   /* 0x04D24E pea.l $613000.l */
    push_long(m, r, 0x0016ED00u);                   /* 0x04D254 move.l #$16ed00, -(a7) */
    push_long(m, r, 0x0004D260u);                   /* 0x04D25A jsr $55d6.l (unrelocated mid-loop call) */
    r->pc = 0x000055D6u;
    return 0;

L_04D260:
    r->a[7] += 8u;                                  /* 0x04D260 lea.l $8(a7), a7 */
    trap_frame_04D20A(m, r, 0x0094u, 0x0004D266u, 0x00001108u); /* 0x04D264 trap #$5 */
    return 0;

L_04D266:
    push_word(m, r, 0x0010u);                       /* 0x04D266 move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D26A move.w #$20, -(a7) */
    push_long(m, r, 0x001258F0u);                   /* 0x04D26E move.l #$1258f0, -(a7) */
    push_long(m, r, 0x0004D27Au);                   /* 0x04D274 jsr $2e7e.l (unrelocated mid-fn call) */
    r->pc = 0x00002E7Eu;
    return 0;

L_04D27A:
    r->a[7] += 8u;                                  /* 0x04D27A lea.l $8(a7), a7 */
    trap_frame_04D20A(m, r, 0x0094u, 0x0004D280u, 0x00001108u); /* 0x04D27E trap #$5 */
    return 0;

L_04D280:
    push_word(m, r, 0x0000u);                       /* 0x04D280 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D282 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D284 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D286 move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x04D28A pea.l $613000.l */
    push_long(m, r, 0x0016EC38u);                   /* 0x04D290 move.l #$16ec38, -(a7) */
    push_long(m, r, 0x0004D29Cu);                   /* 0x04D296 jsr $5430.l (unrelocated mid-loop call) */
    r->pc = 0x00005430u;
    return 0;

L_04D29C:
    r->a[7] += 0x10u;                               /* 0x04D29C lea.l $10(a7), a7 */
    push_long(m, r, 0x000000B4u);                   /* 0x04D2A0 move.l #$b4, -(a7) */
    r->sr &= ~0x000Fu;
    trap_frame_04D20A(m, r, 0x0090u, 0x0004D2A8u, 0x000010C0u); /* 0x04D2A6 trap #$4 */
    return 0;

L_04D2A8:
    r->a[7] += 4u;                                  /* 0x04D2A8 addq.l #$4, a7 */
    push_long(m, r, 0x00613000u);                   /* 0x04D2AA pea.l $613000.l */
    push_long(m, r, 0x0016EC38u);                   /* 0x04D2B0 move.l #$16ec38, -(a7) */
    push_long(m, r, 0x0004D2BCu);                   /* 0x04D2B6 jsr $55d6.l (unrelocated mid-loop call) */
    r->pc = 0x000055D6u;
    return 0;

L_04D2BC:
    r->a[7] += 8u;                                  /* 0x04D2BC lea.l $8(a7), a7 */
    trap_frame_04D20A(m, r, 0x0094u, 0x0004D2C2u, 0x00001108u); /* 0x04D2C0 trap #$5 */
    return 0;

L_04D2C2:
    r->pc = rd32(m, r->a[7]);                       /* 0x04D2C2 rts */
    r->a[7] += 4u;
    return 0;
}
