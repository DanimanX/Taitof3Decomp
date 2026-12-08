/* ROM 0x05B1AA: make a sprite/particle entry out of the object's 3D angle
 * bytes: $7e(a4) gives D5 (vertical byte) and the scaled sine of it gives D0,
 * $7c(a4) indexes the squash table 0x5B1EA for D1. Then it falls into the
 * shared attribute emit 0x47E0A/0x47E10 with A3 = A4+0x170 and tail-jumps to
 * the callback stored at $c(A3) (0x29BD8 into the screen-projection code). */
#include "gl_auto.h"

int Gl_05B1AA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a3;
    uint16_t w, d6w;
    uint8_t b;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);   /* 0x05B1AA move.b $7e(a4),d0 */
    r->d[1] = 0u;                                             /* 0x05B1AE moveq #$0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);   /* 0x05B1B0 move.b $7c(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[1] & 0xFFu) + 8u); /* 0x05B1B4 addq.b #$8,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[1] >> 4);             /* 0x05B1B6 lsr.w #$4,d1 */
    /* 0x05B1B8 move.w $5b1ea(pc,d1.w*2),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, 0x05B1EAu
            + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] * 2));

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);   /* 0x05B1BE move.b $7e(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05B1C2 addq.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[5] & 0x00F0u);        /* 0x05B1C4 andi.w #$f0,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(((uint16_t)r->d[5] & 0xFFu) << 8); /* 0x05B1C8 lsl.w #$8,d5 */

    r->d[6] = 0u;                                             /* 0x05B1CA moveq #$0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);   /* 0x05B1CC move.b $7c(a4),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[6] & 0xFFu) + 8u); /* 0x05B1D0 addq.b #$8,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[6] >> 4);             /* 0x05B1D2 lsr.w #$4,d6 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[6] & 0xFFu);    /* 0x05B1D4 move.b d6,d7 */
    b = (uint8_t)((uint8_t)r->d[6] + (uint8_t)r->d[6]);       /* 0x05B1D6 add.b d6,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)b;
    b = (uint8_t)(b + (uint8_t)r->d[7]);                      /* 0x05B1D8 add.b d7,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)b;
    b = (uint8_t)((int8_t)b >> 2);                            /* 0x05B1DA asr.b #$2,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)b;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)b;          /* 0x05B1DC move.b d6,d5 */

    a3 = a4 + 0x170u;                                         /* 0x05B1DE lea.l $170(a4),a3 */
    r->a[3] = a3;
    push_long(m, r, 0x05B1E8u);                               /* 0x05B1E2 jsr $47e0a */
    push_long(m, r, 0x047E10u);                               /* 0x047E0A jsr $4b65c */
    if (Gl_04B65C(m, r) < 0) return -1;

    /* 0x047E10 (fall-through of the 0x47E0A thunk) */
    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);                  /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);                  /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                            /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);  /* 0x047E1C move.w $46(a4),d3 */

    /* 0x047E32 */
    r->d[2] = r->d[2] + 0x0100u;                              /* 0x047E32 addi.l #$100,d2 */
    r->a[0] = rd32(m, a3 + 4u);                               /* 0x047E38 movea.l $4(a3),a0 */
    w = (uint16_t)(rd16(m, a3) + 1u);                         /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3, w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;                    /* 0x047E3E move.w (a3),d6 */
    d6w = rd16(m, r->a[0] + (uint32_t)(w * 2u));              /* 0x047E40 move.w (a0,d6.w*2),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    if ((d6w & 0x8000u) != 0u) {                              /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                         /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                                      /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);              /* 0x047E4A swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a3 + 2u);     /* 0x047E4C move.w $2(a3),d3 */

    switch ((uint16_t)r->d[3]) {                              /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    case 0:                                                   /* 0x047E6A */
        d6w = (uint16_t)((uint16_t)r->d[6] << 5);             /* 0x047E6A lsl.w #$5,d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
        w = (uint16_t)((uint16_t)r->d[5] + 4u);               /* 0x047E6C addq.w #$4,d5 */
        w = (uint16_t)(w & 0xFFu);                            /* 0x047E6E andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047E72 lsr.w #$3,d5 */
        break;
    case 1:                                                   /* 0x047E76 */
        d6w = (uint16_t)((uint16_t)r->d[6] << 4);             /* 0x047E76 lsl.w #$4,d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
        w = (uint16_t)((uint16_t)r->d[5] + 8u);               /* 0x047E78 addq.w #$8,d5 */
        w = (uint16_t)(w & 0xFFu);                            /* 0x047E7A andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 4); /* 0x047E7E lsr.w #$4,d5 */
        break;
    case 2:                                                   /* 0x047E82 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x047E82 move.w d6,d3 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - (uint16_t)r->d[3]); /* 0x047E84/0x047E86 */
        break;
    case 3:                                                   /* 0x047E8A */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x047E8A move.w d6,d3 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - (uint16_t)r->d[3]); /* 0x047E8C/0x047E8E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x047E90 move.w d5,d3 */
        w = (uint16_t)((uint16_t)r->d[3] >> 8);               /* 0x047E92 lsr.w #$8,d3 */
        w = (uint16_t)(w & 0x00F0u);                          /* 0x047E94 andi.w #$f0,d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x000Fu); /* 0x047E98 andi.w #$f,d5 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);          /* 0x047E9C swap d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)w;      /* 0x047E9E move.w d3,d5 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047EA0 lsr.w #$3,d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[3]); /* 0x047EA2 sub.w d3,d5 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5]); /* 0x047EA4 add.w d5,d6 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);          /* 0x047EA6 swap d5 */
        break;
    case 4:                                                   /* 0x047EAA */
        w = (uint16_t)r->d[5];                                /* 0x047EAA exg.l d5,d6 */
        r->d[5] = r->d[6];
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[6]); /* 0x047EAC add.w d6,d6 */
        break;
    default:
        return -1;                                            /* no capture reaches it yet, not counted */
    }

    /* 0x047EAE */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);  /* 0x047EAE move.w d6,d3 */
    d6w = (uint16_t)((uint16_t)r->d[6] << 2);                 /* 0x047EB0 lsl.w #$2,d6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3]); /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(d6w + (uint16_t)r->d[3]);   /* 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);              /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[3] & 0x00C0u);        /* 0x047EB8 andi.w #$c0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[3] + 0x12u); /* 0x047EBC addi.w #$12,d3 */
    r->a[0] = rd32(m, a3 + 8u);                               /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6]; /* 0x047EC4 adda.w d6,a0 */
    a3 = rd32(m, a3 + 0x0Cu);                                 /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = a3;
    if (a3 == 0x00029BD8u) {                                  /* 0x047ECA jmp (a3) */
        /* that routine's rts returns to the rts at 0x05B1E8, which pops our
         * own return address: G1 + 4 at the end. */
        if (Gl_029BD8(m, r) < 0) return -1;
        r->a[7] += 4u;                                        /* 0x05B1E8 rts */
        return 0;
    }
    return -1;                                                /* other callbacks: no capture reaches it yet, not counted */
}
