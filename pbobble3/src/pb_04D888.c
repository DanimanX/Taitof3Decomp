/* ROM 0x04D888: dead title/screen sequence task (unrelocated kernel calls $003064, $005430, $003090, $0055D6, $002E7E and trap #4/#5 yields; mid-routine entries cover all segments). */
#include "pb_auto.h"

/* Push 68020 format-0 exception frame and branch to trap vector handler. */
static void trap_frame_04D888(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

int Pb_04D888(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004D8B4u: goto L_04D8B4;
    case 0x0004D8BAu: goto L_04D8BA;
    case 0x0004D8BCu: goto L_04D8BC;
    case 0x0004D8D8u: goto L_04D8D8;
    case 0x0004D8E4u: goto L_04D8E4;
    case 0x0004D8FEu: goto L_04D8FE;
    case 0x0004D90Au: goto L_04D90A;
    case 0x0004D91Eu: goto L_04D91E;
    case 0x0004D924u: goto L_04D924;
    case 0x0004D926u: goto L_04D926;
    case 0x0004D93Au: goto L_04D93A;
    case 0x0004D940u: goto L_04D940;
    case 0x0004D95Cu: goto L_04D95C;
    case 0x0004D968u: goto L_04D968;
    case 0x0004D97Cu: goto L_04D97C;
    case 0x0004D982u: goto L_04D982;
    default: break;
    }

    wr16(m, a5 - 0x0640u, (uint16_t)(rd16(m, a5 - 0x0640u) - 8u)); /* 0x04D888 subq.w #$8, -$640(a5) */
    wr16(m, a5 - 0x0638u, (uint16_t)(rd16(m, a5 - 0x0638u) - 8u)); /* 0x04D88C subq.w #$8, -$638(a5) */
    if (rd16(m, 0x001FFFFEu) == 2u) {               /* 0x04D890..0x04D898 cmpi.w #$2, $1ffffe.l ; beq.w $4d926 */
        goto L_04D926;                              /* impossible test: 0x001FFFFE is ROM (0x0003 != 2) */
    }

    push_word(m, r, 0x0010u);                       /* 0x04D89C move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x04D8A0 move.w #$5, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D8A4 move.w #$20, -(a7) */
    push_long(m, r, 0x00124370u);                   /* 0x04D8A8 move.l #$124370, -(a7) */
    push_long(m, r, 0x0004D8B4u);                   /* 0x04D8AE jsr $3064.l ($3064 is mid-fn in Pb_00304C) */
    r->pc = 0x00003064u;
    return 0;

L_04D8B4:
    r->a[7] += 0x0Au;                               /* 0x04D8B4 lea.l $a(a7), a7 */
    trap_frame_04D888(m, r, 0x0094u, 0x0004D8BAu, 0x00001108u); /* 0x04D8B8 trap #$5 */
    return 0;

L_04D8BA:
    trap_frame_04D888(m, r, 0x0094u, 0x0004D8BCu, 0x00001108u); /* 0x04D8BA trap #$5 */
    return 0;

L_04D8BC:
    push_word(m, r, 0x0000u);                       /* 0x04D8BC clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D8BE clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D8C0 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D8C2 move.w #$20, -(a7) */
    push_long(m, r, 0x00613114u);                   /* 0x04D8C6 pea.l $613114.l */
    push_long(m, r, 0x0016EDC0u);                   /* 0x04D8CC move.l #$16edc0, -(a7) */
    push_long(m, r, 0x0004D8D8u);                   /* 0x04D8D2 jsr $5430.l ($5430 is mid-loop in 0x0053A0) */
    r->pc = 0x00005430u;
    return 0;

L_04D8D8:
    r->a[7] += 0x10u;                               /* 0x04D8D8 lea.l $10(a7), a7 */
    push_long(m, r, 0x000000D4u);                   /* 0x04D8DC move.l #$d4, -(a7) */
    r->sr &= ~0x000Fu;
    trap_frame_04D888(m, r, 0x0090u, 0x0004D8E4u, 0x000010C0u); /* 0x04D8E2 trap #$4 */
    return 0;

L_04D8E4:
    r->a[7] += 4u;                                  /* 0x04D8E4 addq.l #$4, a7 */
    push_word(m, r, 0x0010u);                       /* 0x04D8E6 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x04D8EA move.w #$6, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D8EE move.w #$20, -(a7) */
    push_long(m, r, 0x00124370u);                   /* 0x04D8F2 move.l #$124370, -(a7) */
    push_long(m, r, 0x0004D8FEu);                   /* 0x04D8F8 jsr $3090.l ($3090 is mid-fn in Pb_003078) */
    r->pc = 0x00003090u;
    return 0;

L_04D8FE:
    r->a[7] += 0x0Au;                               /* 0x04D8FE lea.l $a(a7), a7 */
    push_long(m, r, 0x00000040u);                   /* 0x04D902 move.l #$40, -(a7) */
    r->sr &= ~0x000Fu;
    trap_frame_04D888(m, r, 0x0090u, 0x0004D90Au, 0x000010C0u); /* 0x04D908 trap #$4 */
    return 0;

L_04D90A:
    r->a[7] += 4u;                                  /* 0x04D90A addq.l #$4, a7 */
    push_long(m, r, 0x00613288u);                   /* 0x04D90C pea.l $613288.l */
    push_long(m, r, 0x0016EDC0u);                   /* 0x04D912 move.l #$16edc0, -(a7) */
    push_long(m, r, 0x0004D91Eu);                   /* 0x04D918 jsr $55d6.l ($55d6 is mid-loop in $00557E) */
    r->pc = 0x000055D6u;
    return 0;

L_04D91E:
    r->a[7] += 8u;                                  /* 0x04D91E lea.l $8(a7), a7 */
    trap_frame_04D888(m, r, 0x0094u, 0x0004D924u, 0x00001108u); /* 0x04D922 trap #$5 */
    return 0;

L_04D924:
    r->pc = rd32(m, r->a[7]);                       /* 0x04D924 rts */
    r->a[7] += 4u;
    return 0;

L_04D926:
    push_word(m, r, 0x0010u);                       /* 0x04D926 move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D92A move.w #$20, -(a7) */
    push_long(m, r, 0x00124370u);                   /* 0x04D92E move.l #$124370, -(a7) */
    push_long(m, r, 0x0004D93Au);                   /* 0x04D934 jsr $2e7e.l (Pb_002E7E) */
    r->pc = 0x00002E7Eu;
    return 0;

L_04D93A:
    r->a[7] += 8u;                                  /* 0x04D93A lea.l $8(a7), a7 */
    trap_frame_04D888(m, r, 0x0094u, 0x0004D940u, 0x00001108u); /* 0x04D93E trap #$5 */
    return 0;

L_04D940:
    push_word(m, r, 0x0000u);                       /* 0x04D940 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D942 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04D944 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04D946 move.w #$20, -(a7) */
    push_long(m, r, 0x00613114u);                   /* 0x04D94A pea.l $613114.l */
    push_long(m, r, 0x0016EDC0u);                   /* 0x04D950 move.l #$16edc0, -(a7) */
    push_long(m, r, 0x0004D95Cu);                   /* 0x04D956 jsr $5430.l ($5430 is mid-loop in 0x0053A0) */
    r->pc = 0x00005430u;
    return 0;

L_04D95C:
    r->a[7] += 0x10u;                               /* 0x04D95C lea.l $10(a7), a7 */
    push_long(m, r, 0x000000B4u);                   /* 0x04D960 move.l #$b4, -(a7) */
    r->sr &= ~0x000Fu;
    trap_frame_04D888(m, r, 0x0090u, 0x0004D968u, 0x000010C0u); /* 0x04D966 trap #$4 */
    return 0;

L_04D968:
    r->a[7] += 4u;                                  /* 0x04D968 addq.l #$4, a7 */
    push_long(m, r, 0x00613288u);                   /* 0x04D96A pea.l $613288.l */
    push_long(m, r, 0x0016EDC0u);                   /* 0x04D970 move.l #$16edc0, -(a7) */
    push_long(m, r, 0x0004D97Cu);                   /* 0x04D976 jsr $55d6.l ($55d6 is mid-loop in $00557E) */
    r->pc = 0x000055D6u;
    return 0;

L_04D97C:
    r->a[7] += 8u;                                  /* 0x04D97C lea.l $8(a7), a7 */
    trap_frame_04D888(m, r, 0x0094u, 0x0004D982u, 0x00001108u); /* 0x04D980 trap #$5 */
    return 0;

L_04D982:
    r->pc = rd32(m, r->a[7]);                       /* 0x04D982 rts */
    r->a[7] += 4u;
    return 0;
}
