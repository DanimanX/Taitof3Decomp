/* ROM 0x00C7B0: copy the inputs of this side to A2+0x66..0x69 and push them into the two input histories (0xDC bytes). */
#include "kk_auto.h"

int Kk_00C7B0(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[2] + 0x14u) != 6u) goto L_00C7C6;               /* 0x00C7B0 cmpi.w #$6, $14(a2) ; 0x00C7B6 bne.b $c7c6 */
    wr16(m, r->a[2] + 0x66u, rd16(m, r->a[5] + 0x138Au));            /* 0x00C7B8 move.w $138a(a5), $66(a2) */
    wr16(m, r->a[2] + 0x68u, rd16(m, r->a[5] + 0x138Eu));            /* 0x00C7BE move.w $138e(a5), $68(a2) */
    goto L_00C7D2;                                                   /* 0x00C7C4 bra.b $c7d2 */
L_00C7C6:
    wr16(m, r->a[2] + 0x66u, rd16(m, r->a[5] + 0x138Cu));            /* 0x00C7C6 move.w $138c(a5), $66(a2) */
    wr16(m, r->a[2] + 0x68u, rd16(m, r->a[5] + 0x1390u));            /* 0x00C7CC move.w $1390(a5), $68(a2) */
L_00C7D2:
    r->d[0] = set_word(r->d[0], 0xDCu);                              /* 0x00C7D2 move.w #$dc, d0 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x00C7D6 movea.l $70(a2), a0 */
    r->a[1] = rd32(m, r->a[2] + 0x74u);                              /* 0x00C7DA movea.l $74(a2), a1 */
    r->a[0] += 0xDCu;                                                /* 0x00C7DE adda.w #$dc, a0 */
    r->a[1] += 0xDCu;                                                /* 0x00C7E2 adda.w #$dc, a1 */
L_00C7E6:
    wr8(m, r->a[0] + 1u, rd8(m, r->a[0]));                           /* 0x00C7E6 move.b (a0), $1(a0) */
    wr8(m, r->a[1] + 1u, rd8(m, r->a[1]));                           /* 0x00C7EA move.b (a1), $1(a1) */
    r->a[0] -= 1u;                                                   /* 0x00C7EE subq.w #$1, a0 */
    r->a[1] -= 1u;                                                   /* 0x00C7F0 subq.w #$1, a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00C7F2 dbra d0, $c7e6 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00C7E6;
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x00C7F6 movea.l $70(a2), a0 */
    r->a[1] = rd32(m, r->a[2] + 0x74u);                              /* 0x00C7FA movea.l $74(a2), a1 */
    wr8(m, r->a[0], rd8(m, r->a[2] + 0x67u));                        /* 0x00C7FE move.b $67(a2), (a0) */
    wr8(m, r->a[1], rd8(m, r->a[2] + 0x69u));                        /* 0x00C802 move.b $69(a2), (a1) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00C806 rts */
    r->a[7] += 4u;
    return 0;
}
