/* ROM 0x04BA0C: dispatch effect/explosion animation by A4+0x42 (0..9) */
#include "gl_auto.h"

/* 0x0B562A (only the sound-gated early-return path is reached) */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0B562A..0x0B5642 */
    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

int Gl_04BA0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t a0;

    /* 0x04BA0C  move.w $42(a4), d0 */
    d0w = rd16(m, a4 + 0x42u);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x04BA10  jmp ([$4ba16, pc, d0.w * 4]) */
    switch ((int16_t)d0w) {
    case 0:
        /* 0x04BA3E (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0058u);
        push_long(m, r, 0x04BA48u);
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        wr32(m, a4 + 0x64u, 0x000C4DE0u);
        wr32(m, a4 + 0x68u, 0x0004BA5Eu);
        goto anim_init;

    case 1:
        /* 0x04BA70  move.w #$32, -(a7) ; jsr $b562a.l ; addq.l #$2, a7 */
        push_word(m, r, 0x0032u);
        push_long(m, r, 0x04BA7Au);
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        /* 0x04BA7C  move.w #$33, -(a7) ; jsr $b562a.l ; addq.l #$2, a7 */
        push_word(m, r, 0x0033u);
        push_long(m, r, 0x04BA86u);
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        /* 0x04BA88  move.l #$c4e10, $64(a4) ; 0x04BA90  move.l #$4ba9a, $68(a4) */
        wr32(m, a4 + 0x64u, 0x000C4E10u);
        wr32(m, a4 + 0x68u, 0x0004BA9Au);
        goto anim_init;

    case 2:
        /* 0x04BAB0  move.w #$32, -(a7) ; jsr $b562a.l ; addq.l #$2, a7 */
        push_word(m, r, 0x0032u);
        push_long(m, r, 0x04BABAu);
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        /* 0x04BABC  move.w #$33, -(a7) ; jsr $b562a.l ; addq.l #$2, a7 */
        push_word(m, r, 0x0033u);
        push_long(m, r, 0x04BAC6u);
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        /* 0x04BAC8  move.l #$c4e4c, $64(a4) ; 0x04BAD0  move.l #$4bada, $68(a4) */
        wr32(m, a4 + 0x64u, 0x000C4E4Cu);
        wr32(m, a4 + 0x68u, 0x0004BADAu);
        goto anim_init;

    case 3:
        /* 0x04BB48 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x04u, 0x0004BC7Au);
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
        wr16(m, a4 + 0x46u, 0x0024u);
        wr8(m, a4 + 0x44u, 0u);
        d0w = rd16(m, a5 - 0x7F0Au) & 3u;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x34u, d0w);
        a0 = 0x000C564Au;
        if ((rd8(m, a5 - 0x7F0Au) & 1u) != 0u)
            a0 = 0x000C565Cu;
        r->a[0] = a0;
        wr32(m, a4 + 0x40u, a0);
        wr32(m, a4 + 0x60u, 0x0002A9D4u);
        goto draw_2a9d4;

    case 4:
        /* 0x04BB96  move.l #$4bc7a, $4(a4) */
        wr32(m, a4 + 0x04u, 0x0004BC7Au);
        /* 0x04BB9E  movem.l $8(a4), d0-d1 ; 0x04BBA4  movem.w d0-d1, $48(a4) */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
        /* 0x04BBAA  move.w #$24, $46(a4) */
        wr16(m, a4 + 0x46u, 0x0024u);
        /* 0x04BBB0  move.w -$7f0a(a5), d0 ; andi.w #$3, d0 ; move.w d0, $34(a4) */
        d0w = rd16(m, a5 - 0x7F0Au) & 3u;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x34u, d0w);
        /* 0x04BBBC  lea.l $c565c.l, a0 ; 0x04BBC2  moveq #$0, d0 */
        a0 = 0x000C565Cu;
        r->d[0] = 0u;
        /* 0x04BBC4  btst.b #$0, -$7f0a(a5) ; beq.b $4bbd4 */
        if ((rd8(m, a5 - 0x7F0Au) & 1u) != 0u) {
            /* 0x04BBCC  lea.l $c564a.l, a0 ; 0x04BBD2  moveq #$20, d0 */
            a0 = 0x000C564Au;
            r->d[0] = 0x20u;
        }
        r->a[0] = a0;
        /* 0x04BBD4  move.l a0, $40(a4) ; 0x04BBD8  move.b d0, $44(a4) */
        wr32(m, a4 + 0x40u, a0);
        wr8(m, a4 + 0x44u, (uint8_t)r->d[0]);
        /* 0x04BBDC  move.l #$2a9d4, $60(a4) ; 0x04BBE4  bra.w $4bc7a */
        wr32(m, a4 + 0x60u, 0x0002A9D4u);
        goto draw_2a9d4;

    case 6:
        /* 0x04BC2C (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x04u, 0x0004BC7Au);
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
        wr16(m, a4 + 0x46u, 0x009Eu);
        d0w = rd16(m, a5 - 0x7F0Au) & 3u;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x34u, d0w);
        a0 = 0x000C565Cu;
        r->d[0] = 0x10u;
        if ((rd8(m, a5 - 0x7F0Au) & 1u) != 0u) {
            a0 = 0x000C564Au;
            r->d[0] = 0x30u;
        }
        r->a[0] = a0;
        wr32(m, a4 + 0x40u, a0);
        wr8(m, a4 + 0x44u, (uint8_t)r->d[0]);
        wr32(m, a4 + 0x60u, 0x0002A9D4u);
        goto draw_2a9d4;

    default:
        /* 0x04BBE8, 0x04BCA6, 0x04BD4A, 0x04BD74 (no capture reaches it yet, not counted) */
        return -1;
    }

anim_init:
    /* 0x04BAF4  clr.w $60(a4) ; 0x04BAF8  clr.w $62(a4) ; 0x04BAFC  move.l #$4bb04, $4(a4) */
    wr16(m, a4 + 0x60u, 0u);
    wr16(m, a4 + 0x62u, 0u);
    wr32(m, a4 + 0x04u, 0x0004BB04u);
    return Gl_04BB04(m, r);

draw_2a9d4:
    /* 0x04BC7A  movem.w $48(a4), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    /* 0x04BC80  move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    /* 0x04BC84  move.b $44(a4), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
    /* 0x04BC88  move.w $34(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x34u));
    /* 0x04BC8C  movea.l $40(a4), a0 ; 0x04BC90  movea.l $60(a4), a1 */
    r->a[0] = rd32(m, a4 + 0x40u);
    r->a[1] = rd32(m, a4 + 0x60u);
    /* 0x04BC94  jsr (a1) */
    if (r->a[1] != 0x0002A9D4u)
        return -1;
    push_long(m, r, 0x04BC96u);
    if (Gl_02A9D4(m, r) < 0)
        return -1;
    /* 0x04BC96  movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    /* 0x04BC9C  cmpi.w #$ff48, d1 ; 0x04BCA0  bge.b $4bca4 */
    if ((int16_t)(uint16_t)r->d[1] < (int16_t)0xFF48u) {
        /* 0x04BCA2  clr.w (a4) */
        wr16(m, a4, 0u);
    }
    /* 0x04BCA4  rts */
    r->a[7] += 4u;
    return 0;
}
