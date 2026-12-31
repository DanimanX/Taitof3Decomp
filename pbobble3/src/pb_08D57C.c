/* ROM 0x08D57C: region-2 (US/export) warning/disclaimer screens task coroutine with palette loads, tilemap draws, and trap #4/#5 yields. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                       /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                       /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                       /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                       /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                       /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                      /* 0x005950 rts */
    return 0;
}

int Pb_08D57C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x08D57Cu: goto L_08D57C;
    case 0x08D588u: goto L_08D588;
    case 0x08D590u: goto L_08D590;
    case 0x08D59Eu: goto L_08D59E;
    case 0x08D5B8u: goto L_08D5B8;
    case 0x08D5E0u: goto L_08D5E0;
    case 0x08D5FAu: goto L_08D5FA;
    case 0x08D614u: goto L_08D614;
    case 0x08D63Cu: goto L_08D63C;
    case 0x08D656u: goto L_08D656;
    default: return -1;
    }

L_08D57C:
    if (rd16(m, 0x001FFFFEu) != 2u) {                   /* 0x08D57C..0x08D584 cmpi.w #$2, $1ffffe.l ; bne.w $8d65a */
        r->pc = 0x0008D65Au;                            /* 0x08D65A rts */
        return 0;
    }

L_08D588:
    push_long(m, r, 0x0008D58Eu);                       /* 0x08D588 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    r->pc = 0x0008D58Eu;                                /* 0x08D58E trap #$5 */
    return 0;

L_08D590:
    wr32(m, a5 - 0x640u, 0u);                           /* 0x08D590 clr.l -$640(a5) */
    wr32(m, a5 - 0x638u, 0u);                           /* 0x08D594 clr.l -$638(a5) */
    wr8(m, a5 - 0x46Eu, 0xFFu);                         /* 0x08D598 st.b -$46e(a5) */
    r->pc = 0x0008D59Cu;                                /* 0x08D59C trap #$5 */
    return 0;

L_08D59E:
    push_word(m, r, 0x0010u);                           /* 0x08D59E move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                           /* 0x08D5A2 move.w #$20, -(a7) */
    push_long(m, r, 0x000842F4u);                       /* 0x08D5A6 move.l #$842f4, -(a7) */
    push_long(m, r, 0x0008D5B2u);                       /* 0x08D5AC jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) return -1;
    r->a[7] += 8u;                                      /* 0x08D5B2 lea.l $8(a7), a7 */
    r->pc = 0x0008D5B6u;                                /* 0x08D5B6 trap #$5 */
    return 0;

L_08D5B8:
    push_word(m, r, 0x0000u);                           /* 0x08D5B8 clr.w -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08D5BA clr.w -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08D5BC clr.w -(a7) */
    push_word(m, r, 0x0020u);                           /* 0x08D5BE move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                       /* 0x08D5C2 pea.l $613000.l */
    push_long(m, r, 0x0002798Eu);                       /* 0x08D5C8 move.l #$2798e, -(a7) */
    push_long(m, r, 0x0008D5D4u);                       /* 0x08D5CE jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                     /* 0x08D5D4 lea.l $10(a7), a7 */
    push_long(m, r, 0x000000B4u);                       /* 0x08D5D8 move.l #$b4, -(a7) */
    r->pc = 0x0008D5DEu;                                /* 0x08D5DE trap #$4 */
    return 0;

L_08D5E0:
    r->a[7] += 4u;                                      /* 0x08D5E0 addq.l #$4, a7 */
    push_long(m, r, 0x00613000u);                       /* 0x08D5E2 pea.l $613000.l */
    push_long(m, r, 0x0002798Eu);                       /* 0x08D5E8 move.l #$2798e, -(a7) */
    push_long(m, r, 0x0008D5F4u);                       /* 0x08D5EE jsr $5546.l */
    if (Pb_005546(m, r) < 0) return -1;
    r->a[7] += 8u;                                      /* 0x08D5F4 lea.l $8(a7), a7 */
    r->pc = 0x0008D5F8u;                                /* 0x08D5F8 trap #$5 */
    return 0;

L_08D5FA:
    push_word(m, r, 0x0010u);                           /* 0x08D5FA move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                           /* 0x08D5FE move.w #$20, -(a7) */
    push_long(m, r, 0x000841B4u);                       /* 0x08D602 move.l #$841b4, -(a7) */
    push_long(m, r, 0x0008D60Eu);                       /* 0x08D608 jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) return -1;
    r->a[7] += 8u;                                      /* 0x08D60E lea.l $8(a7), a7 */
    r->pc = 0x0008D612u;                                /* 0x08D612 trap #$5 */
    return 0;

L_08D614:
    push_word(m, r, 0x0000u);                           /* 0x08D614 clr.w -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08D616 clr.w -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08D618 clr.w -(a7) */
    push_word(m, r, 0x0020u);                           /* 0x08D61A move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                       /* 0x08D61E pea.l $613000.l */
    push_long(m, r, 0x000278C6u);                       /* 0x08D624 move.l #$278c6, -(a7) */
    push_long(m, r, 0x0008D630u);                       /* 0x08D62A jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                     /* 0x08D630 lea.l $10(a7), a7 */
    push_long(m, r, 0x000000B4u);                       /* 0x08D634 move.l #$b4, -(a7) */
    r->pc = 0x0008D63Au;                                /* 0x08D63A trap #$4 */
    return 0;

L_08D63C:
    r->a[7] += 4u;                                      /* 0x08D63C addq.l #$4, a7 */
    push_long(m, r, 0x00613000u);                       /* 0x08D63E pea.l $613000.l */
    push_long(m, r, 0x000278C6u);                       /* 0x08D644 move.l #$278c6, -(a7) */
    push_long(m, r, 0x0008D650u);                       /* 0x08D64A jsr $5546.l */
    if (Pb_005546(m, r) < 0) return -1;
    r->a[7] += 8u;                                      /* 0x08D650 lea.l $8(a7), a7 */
    r->pc = 0x0008D654u;                                /* 0x08D654 trap #$5 */
    return 0;

L_08D656:
    wr8(m, a5 - 0x46Eu, 0x00u);                         /* 0x08D656 sf.b -$46e(a5) */
    r->pc = 0x0008D65Au;                                /* 0x08D65A rts */
    return 0;
}
