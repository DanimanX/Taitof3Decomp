/* ROM 0x0551DE: emit one extra sprite command through the script slot at
 * A4+0xB0: D0 = 0x80 | ((byte 0x38(A4) + 8) & 0xF0), D1 = 0xC, then the shared
 * command builder 0x47E0A/0x47E10 (which first calls 0x4B65C and finally jumps
 * to the emitter stored at 0xC(A3)). */
#include "gl_auto.h"

/* 0x047E32: command builder tail shared by 0x047E10 and 0x47E0A. */
static int h_47E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6;
    uint32_t a0;
    uint16_t w;
    int16_t sw;

    d2 += 0x00000100u;                          /* 0x047E32 addi.l #$100,d2 */
    a0 = rd32(m, a3 + 0x4u);                    /* 0x047E38 movea.l $4(a3),a0 (script cursor) */
    w = (uint16_t)(rd16(m, a3 + 0x0u) + 1u);    /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3 + 0x0u, w);
    d6 = set_word(0u, w);                       /* 0x047E3E move.w (a3),d6 */
    w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)w * 2)); /* 0x047E40 move.w (a0,d6.w*2),d6 */
    d6 = set_word(d6, w);
    if ((int16_t)w < 0) {                       /* 0x047E44 bpl.s $47e4a */
        d6 = 0x00000000u;                       /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3 + 0x0u, 0x0000u);            /* 0x047E48 clr.w (a3) */
    }
    d3 = (d3 << 16) | (d3 >> 16);               /* 0x047E4A swap d3 */
    d3 = set_word(d3, rd16(m, a3 + 0x2u));      /* 0x047E4C move.w $2(a3),d3 */

    sw = (int16_t)(d3 & 0xFFFFu);               /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    switch (sw) {
    case 0:                                     /* 0x047E6A */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 5));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 4u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x00FFu));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 >> 3));
        break;
    case 1:                                     /* 0x047E76 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 4));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 8u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x00FFu));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 >> 4));
        break;
    case 2:                                     /* 0x047E82 */
        d3 = set_word(d3, (uint16_t)d6);
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
        break;
    case 3:                                     /* 0x047E8A */
        d3 = set_word(d3, (uint16_t)d6);
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
        d3 = set_word(d3, (uint16_t)d5);
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 >> 8));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x00F0u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x000Fu));
        d5 = (d5 << 16) | (d5 >> 16);           /* swap d5 */
        d5 = set_word(d5, (uint16_t)d3);
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 >> 3));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - (uint16_t)d3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d5));
        d5 = (d5 << 16) | (d5 >> 16);           /* swap d5 */
        break;
    case 4: {                                   /* 0x047EAA exg.l d5,d6 */
        uint32_t t = d5;
        d5 = d6;
        d6 = t;
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d6));
        break;
    }
    default:
        return -1;
    }

    d3 = set_word(d3, (uint16_t)d6);            /* 0x047EAE move.w d6,d3 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 2));       /* 0x047EB0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d3)); /* 0x047EB2 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d3)); /* 0x047EB4 */
    d3 = (d3 << 16) | (d3 >> 16);               /* 0x047EB6 swap d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x00C0u));  /* 0x047EB8 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0012u));  /* 0x047EBC */
    a0 = rd32(m, a3 + 0x8u) + (uint32_t)(int32_t)(int16_t)(d6 & 0xFFFFu); /* 0x047EC0/0x047EC4 */
    a3 = rd32(m, a3 + 0xCu);                    /* 0x047EC6 ; 0x047ECA jmp (a3) */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[5] = d5; r->d[6] = d6;
    r->a[0] = a0; r->a[3] = a3;

    switch (a3) {
    case 0x0002A04Eu: return Gl_02A04E(m, r);
    case 0x00029BD8u: return Gl_029BD8(m, r);
    case 0x0002D244u: return Gl_02D244(m, r);
    case 0x0002DB44u: return Gl_02DB44(m, r);
    case 0x0002DE44u: return Gl_02DE44(m, r);
    case 0x0002D284u: return Gl_02D284(m, r);
    case 0x0002DE84u: return Gl_02DE84(m, r);
    default: return -1;                         /* 0x2DB84 is not translated */
    }
}

int Gl_0551DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t v;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0080u; /* 0x0551DE move.w #$80,d0 */
    r->d[1] = 0x0000000Cu;                      /* 0x0551E2 moveq #$c,d1 */
    v = rd8(m, a4 + 0x38u);                     /* 0x0551E4 move.b $38(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | v;
    v = (uint8_t)(v + 8u);                      /* 0x0551E8 addi.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | v;
    v = (uint8_t)(v & 0xF0u);                   /* 0x0551EC andi.b #$f0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | v;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)(r->d[0] & 0xFFu) + v); /* 0x0551F0 add.b d5,d0 */
    r->a[3] = a4 + 0xB0u;                       /* 0x0551F2 lea $b0(a4),a3 */

    /* 0x0551F6 jmp $47e0a.l: jsr 0x4b65c then 0x47E10..0x47E32, tail-jump */
    push_long(m, r, 0x47E10u);                  /* 0x047E0A jsr $4b65c.l */
    Gl_04B65C(m, r);

    r->d[0] += rd32(m, a4 + 0x8u);              /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0xCu);              /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);              /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x047E1C move.w $46(a4),d3 */
    return h_47E32(m, r);                       /* 0x047E20 bra.s $47e32 */
}
