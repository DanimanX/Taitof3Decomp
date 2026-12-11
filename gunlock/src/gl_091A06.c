/* ROM 0x091A06: Spawn and cycle 32 offset-positioned sub-effects, then draw. */
#include "gl_auto.h"

/* ROM 0x091B6A: Clear all 32 8-byte slots at A4+0x80. */
static int sGl_091B6A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091B6A lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x091B6E move.w #$1f, d0 */
    r->d[0] = set_word(r->d[0], 0x1Fu);
loc_091B72:
    /* 0x091B72 clr.w (a3) */
    wr16(m, r->a[3], 0u);
    /* 0x091B74 clr.w $2(a3) */
    wr16(m, r->a[3] + 2u, 0u);
    /* 0x091B78 clr.l $4(a3) */
    wr32(m, r->a[3] + 4u, 0u);
    /* 0x091B7C addq.w #$8, a3 */
    r->a[3] += 8u;
    /* 0x091B7E dbra d0, $91b72 */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto loc_091B72;
    /* 0x091B82 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_091A06(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091A06 clr.b $66(a4) */
    wr8(m, r->a[4] + 0x66u, 0u);
    /* 0x091A0A moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x091A0C move.w #$b4, $64(a4) */
    wr16(m, r->a[4] + 0x64u, 0xB4u);
    /* 0x091A12 jsr $91b6a(pc) */
    push_long(m, r, 0x091A16u);
    if (sGl_091B6A(m, r) < 0)
        return -1;
    /* 0x091A16 move.b $41(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x41u);
    /* 0x091A1A beq.b $91a76 */
    if ((uint8_t)r->d[0] == 0)
        goto loc_091A76;
    /* 0x091A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);
    /* 0x091A1E subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
loc_091A20:
    /* 0x091A20 jsr $91a7a(pc) */
    push_long(m, r, 0x091A24u);
    if (Gl_091A7A(m, r) < 0)
        return -1;
    /* 0x091A24 dbra d0, $91a20 */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto loc_091A20;

    /* 0x091A28 move.l #$91a30, $4(a4) */
    wr32(m, r->a[4] + 4u, 0x091A30u);
    /* 0x091A30 tst.w $64(a4) */
    /* 0x091A34 bmi.b $91a76 */
    if ((int16_t)rd16(m, r->a[4] + 0x64u) < 0)
        goto loc_091A76;
    /* 0x091A36 movea.l $60(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x091A3A move.l (a0)+, $8(a4) */
    wr32(m, r->a[4] + 8u, rd32(m, r->a[0]));
    r->a[0] += 4u;
    /* 0x091A3E move.l (a0), $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[0]));
    /* 0x091A42 lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x091A46 move.w #$1f, d7 */
    r->d[7] = set_word(r->d[7], 0x1Fu);
loc_091A4A:
    /* 0x091A4A tst.w (a3) */
    /* 0x091A4C beq.b $91a68 */
    if ((uint16_t)rd16(m, r->a[3]) == 0)
        goto loc_091A68;
    /* 0x091A4E addi.w #$60, $2(a3) */
    wr16(m, r->a[3] + 2u, rd16(m, r->a[3] + 2u) + 0x60u);
    /* 0x091A54 cmpi.b #$a, $2(a3) */
    /* 0x091A5A beq.b $91a5e */
    /* 0x091A5C bra.b $91a68 */
    if (rd8(m, r->a[3] + 2u) != 0xAu)
        goto loc_091A68;
    /* 0x091A5E clr.w (a3) */
    wr16(m, r->a[3], 0u);
    /* 0x091A60 subq.b #$1, $66(a4) */
    wr8(m, r->a[4] + 0x66u, rd8(m, r->a[4] + 0x66u) - 1u);
    /* 0x091A64 jsr $91a7a(pc) */
    push_long(m, r, 0x091A68u);
    if (Gl_091A7A(m, r) < 0)
        return -1;
loc_091A68:
    /* 0x091A68 addq.w #$8, a3 */
    r->a[3] += 8u;
    /* 0x091A6A dbra d7, $91a4a */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto loc_091A4A;
    /* 0x091A6E subq.w #$1, $64(a4) */
    wr16(m, r->a[4] + 0x64u, rd16(m, r->a[4] + 0x64u) - 1u);
    /* 0x091A72 bra.w $91b36 */
    return Gl_091B36(m, r);

loc_091A76:
    /* 0x091A76 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x091A78 rts */
    r->a[7] += 4u;
    return 0;
}
