/* ROM 0x09C7E6: initialize stage-clear transition sprite fields and script if timer A5-0x3F6 >= 0, play sound 0x1D, and advance state to 0x09C84E (else re-arm 0x09C7E6). */
#include "pb_auto.h"

/* ROM 0x09A862: look up sprite palette/priority word from ROM 0x09A8F0[D0.w]. */
static int sub_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int32_t idx = (int32_t)(int16_t)(uint16_t)r->d[0];
    uint16_t v;

    r->a[7] = save_sp;                              /* 0x09A862 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    /* 0x09A866..0x09A86C lea.l $9a8f0.l, a0 ; move.w (a0, d0.w * 2), d0 */
    v = rd16(m, (uint32_t)(0x0009A8F0 + idx * 2));
    r->d[0] = set_word(r->d[0], v);

    r->a[0] = rd32(m, save_sp);                     /* 0x09A870 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x09A874 rts */
    return 0;
}

int Pb_09C7E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    int16_t idx;
    uint16_t d0w;
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0) {       /* 0x09C7E6..0x09C7EC cmpi.w #$0, -$3f6(a5) ; blt.b $9c7de */
        wr32(m, a6, 0x0009C7E6u);                   /* 0x09C7DE move.l #$9c7e6, (a6) */
        r->a[7] += 4u;                              /* 0x09C7E4 rts */
        return 0;
    }

    d0w = rd16(m, a5 + 0x30FAu);                    /* 0x09C7EE move.w $30fa(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0009C7F8u);                   /* 0x09C7F2 jsr $9a862.l */
    if ((rc = sub_09A862(m, r)) < 0) return rc;
    wr16(m, a4 + 0x22u, (uint16_t)r->d[0]);         /* 0x09C7F8 move.w d0, $22(a4) */

    d0w = rd16(m, a5 + 0x30FAu);                    /* 0x09C7FC move.w $30fa(a5), d0 */
    idx = (int16_t)d0w;
    r->a[0] = 0x0009CB84u;                          /* 0x09C800 lea.l $9cb84.l, a0 */
    wr16(m, a4 + 0x08u, rd16(m, (uint32_t)(0x0009CB84 + (int32_t)idx * 2))); /* 0x09C806 move.w (a0, d0.w * 2), $8(a4) */

    d0w = rd16(m, a5 + 0x30FAu);                    /* 0x09C80C move.w $30fa(a5), d0 */
    idx = (int16_t)d0w;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x0009CB88u;                          /* 0x09C810 lea.l $9cb88.l, a0 */
    wr16(m, a4 + 0x28u, rd16(m, (uint32_t)(0x0009CB88 + (int32_t)idx * 4)));     /* 0x09C816 move.w (a0, d0.w * 4), $28(a4) */
    wr16(m, a4 + 0x2Au, rd16(m, (uint32_t)(0x0009CB88 + (int32_t)idx * 4 + 2))); /* 0x09C81C move.w $2(a0, d0.w * 4), $2a(a4) */
    wr16(m, a4 + 0x26u, 0x0040u);                   /* 0x09C822 move.w #$40, $26(a4) */

    push_long(m, r, a4);                            /* 0x09C828 move.l a4, -(a7) */
    push_long(m, r, 0x0009CB98u);                   /* 0x09C82A move.l #$9cb98, -(a7) */
    push_long(m, r, 0x0009C836u);                   /* 0x09C830 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x09C836 addq.w #$8, a7 */

    push_word(m, r, 0x001Du);                       /* 0x09C838 move.w #$1d, -(a7) */
    push_long(m, r, 0x0009C842u);                   /* 0x09C83C jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x09C842 lea.l $2(a7), a7 */

    wr32(m, a6, 0x0009C84Eu);                       /* 0x09C846 move.l #$9c84e, (a6) */
    r->a[7] += 4u;                                  /* 0x09C84C rts */
    return 0;
}
