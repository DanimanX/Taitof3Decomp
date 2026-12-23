/* ROM 0x0508A6: reset input/sound state variables and send a batch of
 * sound commands (play/stop) via Kk_000C4C, Kk_000CD2, Kk_000B98 */
#include "kk_auto.h"

int Kk_0508A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0508A6 jsr $4FD3E */
    push_long(m, r, 0x0508AC);
    if (Kk_04FD3E(m, r) < 0) return -1;

    /* 0x0508AC move.w #$7FFF, $6158(A5) */
    wr16(m, a5 + 0x6158u, 0x7FFFu);

    /* 0x0508B2 clr.w $6156(A5) */
    wr16(m, a5 + 0x6156u, 0u);

    /* 0x0508B6 clr.w $618A(A5) */
    wr16(m, a5 + 0x618Au, 0u);

    /* 0x0508BA move.w #$FFFF, $618C(A5) */
    wr16(m, a5 + 0x618Cu, 0xFFFFu);

    /* 0x0508C0 move.w #$FFFF, $6188(A5) */
    wr16(m, a5 + 0x6188u, 0xFFFFu);

    /* 0x0508C6 sf.b $5EA0(A5) */
    wr8(m, a5 + 0x5EA0u, 0u);

    /* 0x0508CA sf.b $5EA2(A5) */
    wr8(m, a5 + 0x5EA2u, 0u);

    /* 0x0508CE sf.b $5EA1(A5) */
    wr8(m, a5 + 0x5EA1u, 0u);

    /* 0x0508D2 sf.b $6177(A5) */
    wr8(m, a5 + 0x6177u, 0u);

    /* 0x0508D6 move.w #$4E, -(A7) */
    push_word(m, r, 0x004E);
    /* 0x0508DA jsr $C4C */
    push_long(m, r, 0x0508DE);
    if (Kk_000C4C(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x0508DE addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x0508E0 move.w #$0C, -(A7) */
    push_word(m, r, 0x000C);
    /* 0x0508E4 jsr $C4C */
    push_long(m, r, 0x0508E8);
    if (Kk_000C4C(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x0508E8 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x0508EA move.w #$0D, -(A7) */
    push_word(m, r, 0x000D);
    /* 0x0508EE jsr $C4C */
    push_long(m, r, 0x0508F2);
    if (Kk_000C4C(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x0508F2 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x0508F4 move.w #$57, -(A7) */
    push_word(m, r, 0x0057);
    /* 0x0508F8 jsr $CD2 */
    push_long(m, r, 0x0508FC);
    if (Kk_000CD2(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x0508FC addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x0508FE move.w #$52, -(A7) */
    push_word(m, r, 0x0052);
    /* 0x050902 jsr $CD2 */
    push_long(m, r, 0x050906);
    if (Kk_000CD2(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x050906 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050908 move.l #$4F570, -(A7) */
    push_long(m, r, 0x0004F570);
    /* 0x05090E move.w #$53, -(A7) */
    push_word(m, r, 0x0053);
    /* 0x050912 jsr $CD2 */
    push_long(m, r, 0x050916);
    if (Kk_000CD2(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x050916 addq.l #6, A7 */
    r->a[7] += 6u;

    /* 0x050918 move.l #$4F570, -(A7) */
    push_long(m, r, 0x0004F570);
    /* 0x05091E move.w #$54, -(A7) */
    push_word(m, r, 0x0054);
    /* 0x050922 jsr $CD2 */
    push_long(m, r, 0x050926);
    if (Kk_000CD2(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x050926 addq.l #6, A7 */
    r->a[7] += 6u;

    /* 0x050928 move.w #$5A, -(A7) */
    push_word(m, r, 0x005A);
    /* 0x05092C jsr $CD2 */
    push_long(m, r, 0x050930);
    if (Kk_000CD2(m, r) < 0) { r->pc = 0x000A86u; return 0; } /* the task killed itself: 0x000B94 bra.w $a86 */
    /* 0x050930 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050932 move.w #$0C, -(A7) */
    push_word(m, r, 0x000C);
    /* 0x050936 jsr $B98 */
    push_long(m, r, 0x05093A);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x05093A addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x05093C move.w #$0D, -(A7) */
    push_word(m, r, 0x000D);
    /* 0x050940 jsr $B98 */
    push_long(m, r, 0x050944);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x050944 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050946 move.w #$57, -(A7) */
    push_word(m, r, 0x0057);
    /* 0x05094A jsr $B98 */
    push_long(m, r, 0x05094E);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x05094E addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050950 move.w #$52, -(A7) */
    push_word(m, r, 0x0052);
    /* 0x050954 jsr $B98 */
    push_long(m, r, 0x050958);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x050958 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x05095A move.w #$5A, -(A7) */
    push_word(m, r, 0x005A);
    /* 0x05095E jsr $B98 */
    push_long(m, r, 0x050962);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x050962 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050964 move.w #$4E, -(A7) */
    push_word(m, r, 0x004E);
    /* 0x050968 jsr $B98 */
    push_long(m, r, 0x05096C);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x05096C addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x05096E move.w #$53, -(A7) */
    push_word(m, r, 0x0053);
    /* 0x050972 jsr $B98 */
    push_long(m, r, 0x050976);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x050976 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050978 move.w #$54, -(A7) */
    push_word(m, r, 0x0054);
    /* 0x05097C jsr $B98 */
    push_long(m, r, 0x050980);
    if (Kk_000B98(m, r) < 0) return -1;
    /* 0x050980 addq.l #2, A7 */
    r->a[7] += 2u;

    /* 0x050982 rts */
    r->a[7] += 4u;
    return 0;
}
