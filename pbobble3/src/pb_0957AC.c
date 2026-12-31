/* ROM 0x0957AC: attract/select demo loop coroutine; updates sprite/scroll anims and steps A5+0x3044 until >= 0xF0. */
#include "pb_auto.h"

/* ROM 0x09609A: subtract 0x8000 from scroll positions at A5-0x640 and A5-0x638. */
static int sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x00008000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x00008000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                              /* 0x0960AA rts */
    return 0;
}

int Pb_0957AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x000957ACu: goto L_0957AC;
    case 0x000957AEu: goto L_0957AE;
    default: return -1;
    }

L_0957AC:
    r->pc = 0x000957ACu;                                        /* 0x0957AC trap #$5 */
    return 0;

L_0957AE:
    push_long(m, r, 0x000957B2u);                               /* 0x0957AE bsr.w $96068 */
    if ((rc = Pb_096068(m, r)) < 0) return rc;

    push_long(m, r, 0x000957B6u);                               /* 0x0957B2 bsr.w $9609a */
    if ((rc = sub_09609A(m, r)) < 0) return rc;

    push_long(m, r, 0x000957BAu);                               /* 0x0957B6 bsr.w $95ae8 */
    if ((rc = Pb_095AE8(m, r)) < 0) return rc;

    r->d[0] = 1u;                                               /* 0x0957BA moveq #$1, d0 */
    push_long(m, r, 0x000957C0u);                               /* 0x0957BC bsr.w $959ce */
    if ((rc = Pb_0959CE(m, r)) < 0) return rc;

    push_word(m, r, rd16(m, a5 + 0x3036u));                     /* 0x0957C0 move.w $3036(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x3034u));                     /* 0x0957C4 move.w $3034(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x3030u));                     /* 0x0957C8 move.w $3030(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x3032u));                     /* 0x0957CC move.w $3032(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x3038u));                     /* 0x0957D0 move.w $3038(a5), -(a7) */

    wr16(m, a5 + 0x3036u, 0x0002u);                             /* 0x0957D4 move.w #$2, $3036(a5) */
    wr16(m, a5 + 0x3034u, 0x0060u);                             /* 0x0957DA move.w #$60, $3034(a5) */
    wr16(m, a5 + 0x3030u, 0x0014u);                             /* 0x0957E0 move.w #$14, $3030(a5) */
    wr16(m, a5 + 0x3032u, 0x0148u);                             /* 0x0957E6 move.w #$148, $3032(a5) */
    wr16(m, a5 + 0x3038u, 0x0001u);                             /* 0x0957EC move.w #$1, $3038(a5) */

    push_long(m, r, 0x000957F6u);                               /* 0x0957F2 bsr.w $95aa4 */
    if ((rc = Pb_095AA4(m, r)) < 0) return rc;

    r->d[0] = 0u;                                               /* 0x0957F6 moveq #$0, d0 */
    push_long(m, r, 0x000957FCu);                               /* 0x0957F8 bsr.w $959c6 */
    if ((rc = Pb_0959C6(m, r)) < 0) return rc;

    wr16(m, a5 + 0x3038u, rd16(m, r->a[7]));                    /* 0x0957FC move.w (a7)+, $3038(a5) */
    r->a[7] += 2u;
    wr16(m, a5 + 0x3032u, rd16(m, r->a[7]));                    /* 0x095800 move.w (a7)+, $3032(a5) */
    r->a[7] += 2u;
    wr16(m, a5 + 0x3030u, rd16(m, r->a[7]));                    /* 0x095804 move.w (a7)+, $3030(a5) */
    r->a[7] += 2u;
    wr16(m, a5 + 0x3034u, rd16(m, r->a[7]));                    /* 0x095808 move.w (a7)+, $3034(a5) */
    r->a[7] += 2u;
    wr16(m, a5 + 0x3036u, rd16(m, r->a[7]));                    /* 0x09580C move.w (a7)+, $3036(a5) */
    r->a[7] += 2u;

    r->d[0] = set_word(r->d[0], 0x0293u);                       /* 0x095810 move.w #$293, d0 */
    r->d[1] = set_word(r->d[1], 0x0090u);                       /* 0x095814 move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);                       /* 0x095818 move.w #$c0, d2 */
    push_long(m, r, 0x00095820u);                               /* 0x09581C bsr.w $960ac */
    if ((rc = Pb_0960AC(m, r)) < 0) return rc;

    push_long(m, r, 0x00095824u);                               /* 0x095820 bsr.w $96154 */
    if ((rc = Pb_096154(m, r)) < 0) return rc;

    wr32(m, a5 + 0x3044u, rd32(m, a5 + 0x3044u) + 0x00040000u); /* 0x095824 addi.l #$40000, $3044(a5) */
    if ((int16_t)rd16(m, a5 + 0x3044u) < (int16_t)0x00F0u) {    /* 0x09582C..0x095832 cmpi.w #$f0, $3044(a5) ; blt.w $957ac */
        goto L_0957AC;
    }

    r->pc = 0x00095836u;                                        /* 0x095836 rts (no capture reaches it yet, not counted) */
    return 0;
}
