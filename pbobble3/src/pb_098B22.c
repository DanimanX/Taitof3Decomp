/* ROM 0x098B22: scroll parallax background (0x0977CC), queue character portrait (0x0991AE), run/draw objects and sprites, and re-arm 0x098B22. */
#include "pb_auto.h"

/* ROM 0x0991AE: look up character sprite for side A5+0x30D0 and queue it via Pb_08A5E2. */
static int sub_0991AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00099220u;                      /* 0x0991B2 lea.l $99220.l, a0 */
    uint32_t a1 = 0x00099250u;                      /* 0x0991B8 lea.l $99250.l, a1 */
    uint32_t a2 = 0x0009916Eu;                      /* 0x0991BE lea.l $9916e.l, a2 */
    uint32_t a3 = 0x00099240u;                      /* 0x0991C4 lea.l $99240.l, a3 */
    int16_t d7w = (int16_t)rd16(m, a5 + 0x30D0u);   /* 0x0991CA move.w $30d0(a5), d7 */
    uint32_t a4;
    uint32_t d0;
    uint16_t d1w, d2w, d4w;
    int rc;

    push_long(m, r, r->a[4]);                       /* 0x0991AE movem.l a4, -(a7) */
    a4 = rd32(m, a2 + (uint32_t)((int32_t)d7w * 4)); /* 0x0991CE movea.l (a2, d7.w * 4), a4 */
    d0 = (uint32_t)rd8(m, a4);                      /* 0x0991D2..0x0991D4 moveq #0, d0 ; move.b (a4), d0 */
    a4 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0991D6 movea.l (a1, d0.w * 4), a4 */

    d1w = (uint16_t)(((uint16_t)d0 << 1) + (uint16_t)d7w); /* 0x0991DA..0x0991DE */
    d1w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d1w * 2)); /* 0x0991E0 move.w (a0, d1.w * 2), d1 */

    d2w = (uint16_t)((((uint16_t)rd8(m, a4) + 1u) << 4)); /* 0x0991E4..0x0991EE */
    d2w = (uint16_t)(0x00E0u - d2w);                /* 0x0991F0..0x0991F2 neg.w d2 ; addi.w #$e0, d2 */

    d4w = (uint16_t)(rd16(m, a3 + (uint32_t)((int32_t)(int16_t)d0 * 2)) ^ (uint16_t)d7w); /* 0x0991F6..0x0991FA */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (uint32_t)d2w;
    r->d[4] = set_word(r->d[4], d4w);
    r->d[7] = set_word(r->d[7], (uint16_t)d7w);

    push_word(m, r, 0x0004u);                       /* 0x0991FC move.w #$4, -(a7) */
    push_word(m, r, 0x01AFu);                       /* 0x099200 move.w #$1af, -(a7) */
    push_word(m, r, d4w);                           /* 0x099204 move.w d4, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x099206 move.w #$0, -(a7) */
    push_word(m, r, d2w);                           /* 0x09920A move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x09920C move.w d1, -(a7) */
    push_long(m, r, a4);                            /* 0x09920E move.l a4, -(a7) */
    push_long(m, r, 0x00099216u);                   /* 0x099210 jsr $8a5e2.l */
    rc = Pb_08A5E2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x099216 lea.l $10(a7), a7 */

    r->a[4] = rd32(m, r->a[7]);                     /* 0x09921A movem.l (a7)+, a4 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x09921E rts */
    return 0;
}

int Pb_098B22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00098B28u);                   /* 0x098B22 jsr $977cc.l */
    rc = Pb_0977CC(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00098B2Cu);                   /* 0x098B28 bsr.w $991ae */
    rc = sub_0991AE(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00098B32u);                   /* 0x098B2C jsr $8a4e2.l */
    rc = Pb_08A4E2(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00098B38u);                   /* 0x098B32 jsr $8a51c.l */
    rc = Pb_08A51C(m, r);
    if (rc < 0) {
        return rc;
    }

    wr32(m, a5 - 0x03DAu, 0x00098B22u);             /* 0x098B38 bra.b $98b18 -> move.l #$98b22, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098B20 rts */
    return 0;
}
