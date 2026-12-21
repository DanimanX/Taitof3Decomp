/* ROM 0x0095EA: redraw the tile/character viewer screen for code D0 and width D1: clear the preview layers (0x0024D6), print the title and the CODE/COLOR/WIDTH readouts, draw the tiles (0x0096BE), then yield via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline null-terminated byte string after return address as words to -(A0) with D6 high byte, advancing return address to even boundary. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];

    for (;;) {
        uint8_t b = rd8(m, a1++);                                  /* 0x0022B4 move.b (a1)+, d6 */
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u)                                               /* 0x0022B6 beq.b $22bc */
            break;
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C4 align return addr */
    wr32(m, r->a[7], a1);
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x0024D6: clear tile/sprite preview buffers via Kk_001FC4 and Kk_001FC6. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0)
        return -1;
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x009844: print CODE, COLOR, and WIDTH hex readouts via sKk_0022B2 and Kk_002370. */
static int sKk_009844(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x009844 move.l d0, -(a7) */
    r->a[0] = 0x0061CEC8u;                                         /* 0x009846 lea.l $61cec8.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8100u);                          /* 0x00984C move.w #$8100, d6 */
    push_long(m, r, 0x00009854u);                                  /* 0x009850 jsr $22b2.w ("CODE:") */
    sKk_0022B2(m, r);
    push_long(m, r, 0x0000985Eu);                                  /* 0x00985A jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->a[0] = 0x0061CEB2u;                                         /* 0x00985E lea.l $61ceb2.l, a0 */
    push_long(m, r, 0x00009868u);                                  /* 0x009864 jsr $22b2.w ("COLOR:") */
    sKk_0022B2(m, r);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x009870 swap d0 */
    r->d[0] &= 0xFFFF00FFu;                                        /* 0x009872 andi.w #$ff, d0 */
    push_long(m, r, 0x0000987Au);                                  /* 0x009876 jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->a[0] = 0x0061CE9Au;                                         /* 0x00987A lea.l $61ce9a.l, a0 */
    push_long(m, r, 0x00009884u);                                  /* 0x009880 jsr $22b2.w ("WIDTH:") */
    sKk_0022B2(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                /* 0x00988C move.w d1, d0 */
    push_long(m, r, 0x00009892u);                                  /* 0x00988E jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x009892 move.l (a7)+, d0 */
    r->a[7] += 8u;                                                 /* pop d0 + rts */
    return 0;
}

int Kk_0095EA(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x000095EAu)
        return -1;

    push_long(m, r, r->d[1]);                                      /* 0x0095EA movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000095F4u);                                  /* 0x0095EE jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0095F4 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[0] = 0x0061CED0u;                                         /* 0x0095F8 lea.l $61ced0.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8300u);                          /* 0x0095FE move.w #$8300, d6 */
    push_long(m, r, 0x00009606u);                                  /* 0x009602 jsr $22b2.w ("SCN") */
    sKk_0022B2(m, r);
    push_long(m, r, 0x0000960Eu);                                  /* 0x00960A bsr.w $9844 */
    if (sKk_009844(m, r) < 0)
        return -1;
    push_long(m, r, 0x00009612u);                                  /* 0x00960E bsr.w $96be */
    if (Kk_0096BE(m, r) < 0)
        return -1;
    push_word(m, r, 0x0001u);                                      /* 0x009612 move.w #$1, -(a7) */
    push_long(m, r, 0x0000961Au);                                  /* 0x009616 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
