/* ROM 0x04EA80: dispatch enemy state by A4+0x70; state 2 handles swoop/hover/draw/collision */
#include "gl_auto.h"

/* 0x0308A4 (no capture reaches it yet, not counted) */
static int sub_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = 0u;
    uint16_t d2 = (uint16_t)r->d[2];

    r->d[1] = d1;
    do {
        if ((r->d[0] & (1u << (d1 & 31u))) != 0u)
            wr8(m, r->a[1], 0xFFu);
        r->a[1] += 0x1C0u;
        d1 = (d1 + 1u) & 0xFFFFu;
        r->d[1] = set_word(r->d[1], d1);
    } while ((uint16_t)d1 < d2);

    r->a[7] += 4u;
    return 0;
}

/* 0x030880 (no capture reaches it yet, not counted) */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t b;

    r->a[0] = a0;
    r->d[2] = 8u;

    b = rd8(m, a0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {
        r->a[1] = a5 + 0x464Au;
        push_long(m, r, 0x030892u);
        sub_0308A4(m, r);
    }

    b = rd8(m, a0 + 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {
        r->a[1] = a5 + 0x544Au;
        push_long(m, r, 0x0308A0u);
        sub_0308A4(m, r);
    }

    wr32(m, a0, 0u);
    r->a[7] += 4u;
    return 0;
}

int Gl_04EA80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0w;
    uint32_t d0;
    uint16_t w;

    /* 0x04EA80  move.w $70(a4), d0 */
    d0w = rd16(m, a4 + 0x70u);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x04EA84  movea.l $4ea8c(pc, d0.w*4), a0 ; 0x04EA88  nop ; 0x04EA8A  jmp (a0) */
    r->a[0] = rd32(m, 0x04EA8Cu + (uint32_t)(int32_t)(int16_t)d0w * 4u);
    if (r->a[0] != 0x0004EC82u) {
        /* 0x04EA98, 0x04EAD0 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x04EC82  cmpi.w #$1, $72(a4) ; beq.b $4ecb8 */
    w = rd16(m, a4 + 0x72u);
    if (w == 1u) {
        /* 0x04ECB8 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x04ECBCu);
        if (Gl_04EED0(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x7Au, (uint16_t)(rd16(m, a4 + 0x7Au) + 1u));
        if (rd16(m, a4 + 0x7Au) == 0x32u)
            wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u));
        goto move_y;
    }

    /* 0x04EC8A  cmpi.w #$2, $72(a4) ; beq.b $4ecce */
    if (w == 2u) {
        /* 0x04ECCE (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) - 0x30u));
        if (rd16(m, a4 + 0x78u) == 0u)
            wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u));
        goto move_y;
    }

    /* 0x04EC92  cmpi.w #$3, $72(a4) ; beq.b $4ece0 */
    if (w != 3u) {
        /* 0x04EC9A  cmpi.l #$7000, $c(a4) ; bgt.b $4ece0 */
        if ((int32_t)rd32(m, a4 + 0x0Cu) <= 0x7000) {
            /* 0x04ECA4 (no capture reaches it yet, not counted) */
            wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) + 0x60u));
            if (rd8(m, a4 + 0x78u) == 2u)
                wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u));
        }
    }

move_y:
    /* 0x04ECE0  move.l $1c(a4), d0 ; 0x04ECE4  add.l d0, $c(a4) */
    d0 = rd32(m, a4 + 0x1Cu);
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

    /* 0x04ECE8  bra.w $4edd8 */
    /* 0x04EDD8  move.w #$1c, $46(a4) */
    wr16(m, a4 + 0x46u, 0x001Cu);

    /* 0x04EDDE  jsr $25632.l */
    push_long(m, r, 0x04EDE4u);
    if (Gl_025632(m, r) < 0)
        return -1;

    /* 0x04EDE4  move.w d1, d0 ; 0x04EDE6  beq.b $4ee02 */
    d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        /* 0x04EDE8  andi.w #$3fff, d0 */
        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        /* 0x04EDEC  sub.w d0, $36(a4) */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);
        wr16(m, a4 + 0x36u, w);
        /* 0x04EDF0  bmi.w $4ee88 */
        if ((w & 0x8000u) != 0u) {
            /* 0x04EE88 (no capture reaches it yet, not counted) */
            r->d[0] = 0x00000300u;
            push_long(m, r, 0x04EE94u);
            if (Gl_001F24(m, r) < 0)
                return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));
            push_long(m, r, 0x04EE9Eu);
            sub_030880(m, r);
            r->d[4] = 1u;
            return Gl_03AD4A(m, r);
        }
        /* 0x04EDF4  tst.w $3a(a4) ; bpl.b $4ee22 */
        if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) {
            /* 0x04EDFA  move.w #$1, $3a(a4) */
            wr16(m, a4 + 0x3Au, 1u);
        }
    } else {
        /* 0x04EE02  jsr $30798.l */
        push_long(m, r, 0x04EE08u);
        if (Gl_030798(m, r) < 0)
            return -1;
        /* 0x04EE08  move.w d1, d0 ; 0x04EE0A  beq.b $4ee22 */
        d0w = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {
            /* 0x04EE0C  andi.w #$3fff, d0 */
            d0w &= 0x3FFFu;
            r->d[0] = set_word(r->d[0], d0w);
            /* 0x04EE10  sub.w d0, $36(a4) */
            w = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);
            wr16(m, a4 + 0x36u, w);
            /* 0x04EE14  bmi.b $4edb6 */
            if ((w & 0x8000u) != 0u) {
                /* 0x04EDB6 (no capture reaches it yet, not counted) */
                return -1;
            }
            /* 0x04EE16  tst.w $3a(a4) ; bpl.b $4ee22 */
            if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) {
                /* 0x04EE1C  move.w #$1, $3a(a4) */
                wr16(m, a4 + 0x3Au, 1u);
            }
        }
    }

    /* 0x04EE22  move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    /* 0x04EE26  tst.w $3a(a4) ; bmi.b $4ee34 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) {
        /* 0x04EE2C  subq.w #$1, $3a(a4) ; bmi.b $4ee34 */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u) {
            /* 0x04EE32  moveq #$2, d3 */
            r->d[3] = 2u;
        }
    }

    /* 0x04EE34  lea.l $c1aba.l, a0 */
    r->a[0] = 0x000C1ABAu;
    /* 0x04EE3A  movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x04EE40  moveq #$0, d5 ; 0x04EE42  move.b $78(a4), d5 */
    r->d[5] = rd8(m, a4 + 0x78u);

    /* 0x04EE46  jsr $2da84.l */
    push_long(m, r, 0x04EE4Cu);
    if (Gl_02DA84(m, r) < 0)
        return -1;

    /* 0x04EE4C  move.w d0, $24(a4) ; 0x04EE50  move.w d1, $26(a4) ; 0x04EE54  move.w d4, $44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);

    /* 0x04EE58  addi.w #$80, d0 ; 0x04EE5C  cmpi.w #$100, d0 ; bhi.w $4eea6 */
    d0w = (uint16_t)(r->d[0] + 0x80u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0100u)
        goto offscreen;

    /* 0x04EE64  addi.w #$b8, d1 ; 0x04EE68  cmpi.w #$170, d1 ; bhi.w $4eea6 */
    w = (uint16_t)(r->d[1] + 0xB8u);
    r->d[1] = set_word(r->d[1], w);
    if (w > 0x0170u)
        goto offscreen;

    /* 0x04EE70  move.w $24(a4), d0 ; move.w $26(a4), d1 ; move.w #$4, d2 ; move.w $44(a4), d4 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
    r->d[2] = set_word(r->d[2], 4u);
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));

    /* 0x04EE80  jsr $30738.l */
    push_long(m, r, 0x04EE86u);
    if (Gl_030738(m, r) < 0)
        return -1;

    /* 0x04EE86  rts */
    r->a[7] = sp + 4u;
    return 0;

offscreen:
    /* 0x04EEA6 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x04EEACu);
    sub_030880(m, r);
    wr16(m, a4, 0u);
    r->a[7] = sp + 4u;
    return 0;
}
