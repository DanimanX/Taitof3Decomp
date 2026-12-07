/* ROM 0x026F28: active player control handler (shield, invulnerability, movement, death, wing/option) */
#include "gl_auto.h"

/* ROM 0x0272C6: check P1/P2 score against 1UP threshold A4+0xD4 */
static int sGl_0272C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (rd16(m, r->a[4]) == 0u) {
        d0 = rd32(m, r->a[5] - 0x5D16u);
    } else {
        d0 = rd32(m, r->a[5] - 0x5D12u);
    }
    r->d[0] = d0;
    if (d0 < rd32(m, r->a[4] + 0xD4u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    return -1; /* 0x0272E0..0x027310 (no capture reaches it yet, not counted) */
}

int Gl_026F28(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d5w;
    uint8_t b2, d6b, d7b;
    uint32_t a0, d0;

    /* 0x026F28 jsr $272c6(pc) */
    push_long(m, r, 0x00026F2Cu);
    if (sGl_0272C6(m, r) < 0) {
        return -1;
    }

    /* 0x026F2C move.w $b0(a4),d5 ; tst.b $b2(a4) */
    d5w = rd16(m, r->a[4] + 0xB0u);
    b2 = rd8(m, r->a[4] + 0xB2u);
    if ((b2 & 0x80u) != 0u) {
        goto inc_b0;
    }
    if (b2 != 0u) {
        goto dec_b0;
    }

    /* 0x026F38 move.b #$ff,$b2(a4) */
    wr8(m, r->a[4] + 0xB2u, 0xFFu);
    if ((rd8(m, r->a[4] + 0x90u) & 0x80u) != 0u ||
        (rd8(m, r->a[5] + 0x45ECu) & 0x80u) != 0u ||
        (rd16(m, r->a[5] - 0x5CFAu) & 0x8000u) != 0u) {
        goto inc_b0;
    }
    wr8(m, r->a[4] + 0xB2u, 1u);

dec_b0:
    /* 0x026F56 subi.w #$55,d5 ; bpl.b $26f76 ; moveq #$0,d5 ; sf.b $b2(a4) */
    d5w = (uint16_t)(d5w - 0x55u);
    if ((d5w & 0x8000u) != 0u) {
        r->d[5] = 0u;
        d5w = 0u;
        wr8(m, r->a[4] + 0xB2u, 0u);
    } else {
        r->d[5] = set_word(r->d[5], d5w);
    }
    goto save_b0;

inc_b0:
    /* 0x026F64 addi.w #$55,d5 ; cmpi.w #$300,d5 ; bls.b $26f76 ; move.w #$300,d5 ; sf.b $b2(a4) */
    d5w = (uint16_t)(d5w + 0x55u);
    if (d5w > 0x300u) {
        d5w = 0x300u;
        wr8(m, r->a[4] + 0xB2u, 0u);
    }
    r->d[5] = set_word(r->d[5], d5w);

save_b0:
    /* 0x026F76 move.w d5,$b0(a4) ; bclr.b #$5,$28(a4) */
    wr16(m, r->a[4] + 0xB0u, d5w);
    wr8(m, r->a[4] + 0x28u, rd8(m, r->a[4] + 0x28u) & (uint8_t)~0x20u);

    /* 0x026F80 move.w $e0(a4),d0 ; bmi.b $26fa6 */
    d0w = rd16(m, r->a[4] + 0xE0u);
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x8000u) == 0u) {
        /* 0x026F86 subq.w #$1,d0 ; move.w d0,$e0(a4) ; andi.w #$3,d0 ; bne.w $27122 */
        d0w = (uint16_t)(d0w - 1u);
        wr16(m, r->a[4] + 0xE0u, d0w);
        d0w &= 3u;
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u && (rd16(m, r->a[5] - 0x5CFAu) & 0x8000u) == 0u) {
            /* 0x026F9C bset.b #$5,$28(a4) */
            wr8(m, r->a[4] + 0x28u, rd8(m, r->a[4] + 0x28u) | 0x20u);
        }
        goto move_player;
    }

    /* 0x026FA6 tst.b $28(a4) ; bpl.w $27122 ; tst.w -$5ce4(a5) ; bne.w $27122 */
    if ((rd8(m, r->a[4] + 0x28u) & 0x80u) != 0u && rd16(m, r->a[5] - 0x5CE4u) == 0u) {
        /* 0x026FB6..0x027120 (no capture reaches it yet, not counted) */
        return -1;
    }

move_player:
    /* 0x027122 tst.w (a4) ; bne.b $27130 */
    if (rd16(m, r->a[4]) == 0u) {
        d6b = rd8(m, r->a[5] - 0x7F67u);
        d7b = rd8(m, r->a[5] - 0x7F64u);
    } else {
        d6b = rd8(m, r->a[5] - 0x7F65u);
        d7b = rd8(m, r->a[5] - 0x7F63u);
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6b;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;

    /* 0x027138 tst.w -$5cfa(a5) ; bpl.b $27142 */
    if ((rd16(m, r->a[5] - 0x5CFAu) & 0x8000u) != 0u) {
        r->d[6] = 0xFFFFFFFFu;
        r->d[7] = 0xFFFFFFFFu;
        d6b = 0xFFu;
    }

    /* 0x027142 move.b d6,d0 ; not.b d0 ; andi.w #$f,d0 ; add.w d0,d0 ; lea.l $27316(pc,d0.w*4),a0 */
    d0w = (uint16_t)(((uint8_t)(~d6b)) & 0x0Fu);
    d0w = (uint16_t)(d0w + d0w);
    a0 = 0x00027316u + (uint32_t)(int32_t)(int16_t)d0w * 4u;
    /* 0x027152 move.l (a0)+,d0 ; cmpi.w #$8000,d0 ; bne.b $27166 */
    d0 = rd32(m, a0);
    a0 += 4u;
    if ((uint16_t)d0 == 0x8000u) {
        r->d[0] = 0u;
        wr32(m, r->a[4] + 0x18u, 0u);
        wr32(m, r->a[4] + 0x1Cu, 0u);
    } else {
        wr32(m, r->a[4] + 0x18u, d0);
        wr32(m, r->a[4] + 0x08u, rd32(m, r->a[4] + 0x08u) + d0);
        d0 = rd32(m, a0);
        a0 += 4u;
        r->d[0] = d0;
        wr32(m, r->a[4] + 0x1Cu, d0);
        wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + d0);
    }
    r->a[0] = a0;

    /* 0x027178 tst.w -$5cfa(a5) ; bmi.b $271a4 */
    if ((rd16(m, r->a[5] - 0x5CFAu) & 0x8000u) == 0u) {
        int32_t y = (int32_t)rd32(m, r->a[4] + 0x0Cu);
        if (y > 0x5800) {
            y = 0x5800;
        } else if (y < -33536) {
            y = -33536; /* 0xFFFF7D00 */
        }
        r->d[0] = (uint32_t)y;
        wr32(m, r->a[4] + 0x0Cu, (uint32_t)y);
    }

    /* 0x0271A4..0x0271C6 */
    {
        int32_t vx = (int32_t)rd32(m, r->a[4] + 0x18u);
        int32_t target = 0x8000;
        if (vx < 0) {
            target = (int32_t)0xFFFD1000u;
        } else if (vx > 0) {
            target = 0x3F000;
        }
        target -= (int32_t)rd32(m, r->a[4] + 0x88u);
        target >>= 4;
        r->d[0] = (uint32_t)target;
        wr32(m, r->a[4] + 0x88u, rd32(m, r->a[4] + 0x88u) + (uint32_t)target);
    }

    /* 0x0271CA move.w $98(a4),d0 ; beq.b $27210 */
    d0w = rd16(m, r->a[4] + 0x98u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        /* 0x0271D0..0x02720E (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x027210 rts */
    r->a[7] += 4u;
    return 0;
}
