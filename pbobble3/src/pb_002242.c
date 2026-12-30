/* ROM 0x002242: enqueue serial packet (arg0 | 0xC8), three 2-digit BCD words from *arg1, two 0x00 bytes, 4-digit BCD arg2, and 0xFF terminator via Pb_002488/Pb_00242E. */
#include "pb_auto.h"

int Pb_002242(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint8_t d0b;
    uint32_t a0;
    int rc;

    wr32(m, a6_frame, r->a[6]);                       /* 0x002242 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;

    d0b = (uint8_t)(rd8(m, a6_frame + 8u) | 0xC8u);   /* 0x002246..0x00224A move.b $8(a6), d0 ; ori.b #$c8, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;                                    /* 0x00224E move.b d0, -(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x00002254u);                     /* 0x002250 bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x002254 addq.l #$2, a7 */

    a0 = rd32(m, a6_frame + 10u);                     /* 0x002256 movea.l $a(a6), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0));         /* 0x00225A move.w (a0), d0 */
    push_word(m, r, 0x0001u);                         /* 0x00225C move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x002260 move.l d0, -(a7) */
    push_long(m, r, 0x00002266u);                     /* 0x002262 bsr.w $242e */
    if ((rc = Pb_00242E(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x002266 addq.l #$6, a7 */

    a0 = rd32(m, a6_frame + 10u);                     /* 0x002268 movea.l $a(a6), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 2u));    /* 0x00226C move.w $2(a0), d0 */
    push_word(m, r, 0x0001u);                         /* 0x002270 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x002274 move.l d0, -(a7) */
    push_long(m, r, 0x0000227Au);                     /* 0x002276 bsr.w $242e */
    if ((rc = Pb_00242E(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x00227A addq.l #$6, a7 */

    a0 = rd32(m, a6_frame + 10u);                     /* 0x00227C movea.l $a(a6), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 4u));    /* 0x002280 move.w $4(a0), d0 */
    push_word(m, r, 0x0001u);                         /* 0x002284 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x002288 move.l d0, -(a7) */
    push_long(m, r, 0x0000228Eu);                     /* 0x00228A bsr.w $242e */
    if ((rc = Pb_00242E(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x00228E addq.l #$6, a7 */

    r->d[0] &= 0xFFFFFF00u;                           /* 0x002290 clr.b d0 */
    r->a[7] -= 2u;                                    /* 0x002292 move.b d0, -(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x00002298u);                     /* 0x002294 bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x002298 addq.l #$2, a7 */

    r->d[0] &= 0xFFFFFF00u;                           /* 0x00229A clr.b d0 */
    r->a[7] -= 2u;                                    /* 0x00229C move.b d0, -(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x000022A2u);                     /* 0x00229E bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x0022A2 addq.l #$2, a7 */

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a6_frame + 14u); /* 0x0022A4..0x0022A8 move.w $e(a6), d0 ; ext.l d0 */
    push_word(m, r, 0x0002u);                         /* 0x0022AA move.w #$2, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x0022AE move.l d0, -(a7) */
    push_long(m, r, 0x000022B4u);                     /* 0x0022B0 bsr.w $242e */
    if ((rc = Pb_00242E(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x0022B4 addq.l #$6, a7 */

    r->a[7] -= 2u;                                    /* 0x0022B6 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000022BEu);                     /* 0x0022BA bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x0022BE addq.l #$2, a7 */

    r->a[7] = a6_frame;                               /* 0x0022C0 unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;                                /* 0x0022C2 rts */
    return 0;
}
