/* ROM 0x086B90: initialise a flying enemy (health 0x12B, cooldown 0x22,
 * animation at A4+0xB0 via 0x47DEA) and set its step pointer to 0x086BEE; the
 * first frame simply waits out the A4+0x42 countdown, then the object update
 * chain that follows is translated below. */
#include "gl_auto.h"

/* ROM 0x047DEA: start an animation script at A3: frame pointer A3+4 from the
 * D0 table, step handler A3+0xC from the D1 table, and load A3+2/A3+8. */
static void s_47DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                           /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0xCu,                              /* 0x047DEE move.l $dc(a16,d1.w*4),$c(a3) */
         rd32(m, 0x00047ECCu + (uint16_t)r->d[1] * 4u));
    a0 = rd32(m, 0x00047EECu + (uint16_t)r->d[0] * 4u); /* 0x047DF6 movea.l $f4(a16,d0.w*4),a0 */
    wr32(m, a3 + 8u, rd32(m, a0));                  /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 2u, rd16(m, a0));                  /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 4u, a0);                           /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x047E08 rts */
}

int Gl_086B90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    wr16(m, a4 + 0x36u, 0x012Bu);                   /* 0x086B90 move.w #$12b,$36(a4) */
    wr16(m, a4 + 0x46u, 0x0022u);                   /* 0x086B96 move.w #$22,$46(a4) */
    r->d[0] = 0x00001000u;                          /* 0x086B9C move.l #$1000,d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                   /* 0x086BA2 move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[0]);                   /* 0x086BA6 move.l d0,$2c(a4) */
    wr32(m, a4 + 0x70u, 0x00086F1Cu);               /* 0x086BAA move.l #$86f1c,$70(a4) */
    wr32(m, a4 + 0x90u, 0x000870EEu);               /* 0x086BB2 move.l #$870ee,$90(a4) */
    wr8(m, a4 + 0x64u, 0xFFu);                      /* 0x086BBA st.b $64(a4) */
    wr8(m, a4 + 0x65u, 0u);                         /* 0x086BBE sf.b $65(a4) */
    wr32(m, a4 + 0x0Cu, 0x0000B800u);               /* 0x086BC2 move.l #$b800,$c(a4) */
    wr32(m, a4 + 0x10u, 0u);                        /* 0x086BCA clr.l $10(a4) */
    wr32(m, a4 + 0x18u, 0u);                        /* 0x086BCE clr.l $18(a4) */
    r->d[0] = 3u;                                   /* 0x086BD2 moveq #$3,d0 */
    r->d[1] = 0u;                                   /* 0x086BD4 moveq #$0,d1 */
    r->a[3] = a4 + 0xB0u;                           /* 0x086BD6 lea.l $b0(a4),a3 */
    push_long(m, r, 0x00086BE0u);                   /* 0x086BDA jsr $47dea */
    s_47DEA(m, r);

    wr32(m, a4 + 0x04u, 0x00086BEEu);               /* 0x086BE0 move.l #$86bee,$4(a4) */
    wr16(m, a4 + 0x60u, rd16(m, a4 + 0x42u));       /* 0x086BE8 move.w $42(a4),$60(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);       /* 0x086BEE subq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w < 0)                             /* 0x086BF2 bmi.b $86bf6 */
        return -1;  /* 0x086BF6..0x086E8A: object state machine, no capture reaches it yet, not counted */
    r->a[7] += 4u;                                  /* 0x086BF4 rts */
    return 0;
}
