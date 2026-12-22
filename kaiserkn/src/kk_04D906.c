/* ROM 0x04D906: palette row that follows the counter A5+0x615E: one color base when it is at least A6+6, else another one */
#include "kk_auto.h"

int Kk_04D906(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004D906u: goto L_04D906;
    case 0x0004D926u: goto L_04D926;
    default: goto L_04D906;
    }

L_04D906:
    wr16(m, r->a[2] - 0x4u, 0x0002u);                                  /* 0x04D906 move.w #$2, -$4(a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004D926u);                              /* 0x04D90C move.l #$4d926, -$c(a2) */
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04D914 movea.l -$8(a2), a6 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x615Eu));                /* 0x04D918 move.w $615e(a5), d0 */
    wr16(m, r->a[2], (uint16_t)r->d[0]);                               /* 0x04D91C move.w d0, (a2) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[6] + 0x6u)) ? 0xFFu : 0u); /* 0x04D91E..0x04D922 cmp.w $6(a6), d0 ; sge.b d0 */
    goto L_04D942;                                                     /* 0x04D924 bra.b $4d942 */
L_04D926:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04D926 movea.l -$8(a2), a6 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x615Eu));                /* 0x04D92A move.w $615e(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2]));                     /* 0x04D92E move.w (a2), d1 */
    wr16(m, r->a[2], (uint16_t)r->d[0]);                               /* 0x04D930 move.w d0, (a2) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[6] + 0x6u)) ? 0xFFu : 0u); /* 0x04D932..0x04D936 cmp.w $6(a6), d0 ; sge.b d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (((int16_t)r->d[1] >= (int16_t)rd16(m, r->a[6] + 0x6u)) ? 0xFFu : 0u); /* 0x04D938..0x04D93C cmp.w $6(a6), d1 ; sge.b d1 */
    if ((uint8_t)r->d[0] == (uint8_t)r->d[1]) goto L_04D964;           /* 0x04D93E..0x04D940 cmp.b d1, d0 ; beq.b $4d964 */
L_04D942:
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);   /* 0x04D942 ext.w d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, r->a[6] + 0x00000009u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x04D944 move.b $9(a6, d0.w), d2 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x4u));              /* 0x04D948 move.w $4(a6), d1 */
    r->a[0] = rd32(m, r->a[6]);                                        /* 0x04D94C movea.l (a6), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x04D94E adda.w -$7ef8(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04D952 move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFFF0u)); /* 0x04D954 andi.w #$fff0, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x000Fu)); /* 0x04D958 andi.w #$f, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x04D95C add.w d2, d0 */
L_04D95E:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x04D95E move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x04D960 dbra d1, $4d95e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04D95E;
L_04D964:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D964 rts  */
    return 0;
}
