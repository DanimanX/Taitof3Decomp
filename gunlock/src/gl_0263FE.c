/* ROM 0x0263FE: start lock-on gauge charge-down animation for P1 or P2 */
#include "gl_auto.h"

/* ROM 0x001D72: write null-terminated byte string at A1 into tilemap at A0 (stride 0x80) */
static int sGl_001D72(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]);              /* 0x001D72 move.b (a1)+,d1 */
        r->a[1] += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                            /* 0x001D74 beq.b $1d7e */
            r->a[7] += 4u;                         /* 0x001D7E rts */
            return 0;
        }
        wr16(m, r->a[0], (uint16_t)r->d[1]);       /* 0x001D76 move.w d1,(a0) */
        r->a[0] += 0x80u;                          /* 0x001D78 lea $80(a0),a0 */
    }
}

/* ROM 0x026872: draw lock-on gauge label tiles for P1 or P2 */
static int sGl_026872(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4]) == 0u) {                  /* 0x026872 tst.w (a4) ; bne $26896 */
        r->d[1] = set_word(r->d[1], 0x6200u);      /* 0x026876 move.w #$6200,d1 */
        r->a[0] = 0x0061C204u;                     /* 0x02687A lea $61c204,a0 */
        r->a[1] = 0x000268B6u;                     /* 0x026880 movea.l #$268b6,a1 */
        push_long(m, r, 0x0002688Cu);              /* 0x026886 jsr $1d72 */
        sGl_001D72(m, r);
        wr16(m, r->a[0], 0xE2E6u);                 /* 0x02688C move.w #$e2e6,(a0) */
        wr16(m, r->a[0] + 0x80u, 0u);              /* 0x026890 clr.w $80(a0) */
        r->a[7] += 4u;                             /* 0x026894 rts */
        return 0;
    }

    /* 0x026896..0x0268B4 (no capture reaches it yet, not counted) */
    r->d[1] = set_word(r->d[1], 0x6400u);
    r->a[0] = 0x0061C884u;
    wr16(m, r->a[0] - 0x80u, 0u);
    r->a[1] = 0x000268B6u;
    push_long(m, r, 0x000268B0u);
    sGl_001D72(m, r);
    wr16(m, r->a[0], 0xE4E6u);
    r->a[7] += 4u;
    return 0;
}

static void fill_gauge_tiles(const f3mem_t *m, f3regs_t *r, uint16_t tile, int16_t count, int32_t step)
{
    uint16_t d0w = tile;
    uint16_t d1w = (uint16_t)((d0w & 0xFF00u) | (uint8_t)((d0w & 0xFFu) + 1u));

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    for (;;) {
        if (step > 0 ? (r->a[0] >= r->a[3]) : (r->a[0] <= r->a[3])) {
            return;
        }
        wr16(m, r->a[0], d0w);
        wr16(m, r->a[0] - 2u, d1w);
        r->a[0] = (uint32_t)((int32_t)r->a[0] + step);
        count = (int16_t)(count - 1);
        r->d[2] = set_word(r->d[2], (uint16_t)count);
        if (count == -1) {
            return;
        }
    }
}

int Gl_0263FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v8e;
    int16_t cnt;

    push_long(m, r, 0x00026402u);                  /* 0x0263FE jsr $26a70(pc) */
    if (Gl_026A70(m, r) < 0) {
        return -1;
    }

    wr16(m, a4 + 0x00CAu, rd16(m, a4 + 0x008Eu));  /* 0x026402 move.w $8e(a4),$ca(a4) */
    wr8(m, a4 + 0x00C8u, 8u);                      /* 0x026408 move.b #$8,$c8(a4) */
    wr8(m, a4 + 0x00CFu, 0u);                      /* 0x02640E clr.b $cf(a4) */

    for (;;) {
        uint8_t c8 = (uint8_t)(rd8(m, a4 + 0x00C8u) - 1u); /* 0x026412 subq.b #1,$c8(a4) */
        wr8(m, a4 + 0x00C8u, c8);
        if ((int8_t)c8 < 0) {                      /* 0x026416 bmi.w $26220 */
            /* 0x026220 (no capture reaches it yet, not counted) */
            return Gl_026220(m, r);
        }

        push_long(m, r, 0x0002641Eu);              /* 0x02641A jsr $26872(pc) */
        sGl_026872(m, r);

        wr8(m, a4 + 0x00C9u, 8u);                  /* 0x02641E move.b #$8,$c9(a4) */
        wr32(m, a4 + 0x00C0u, 0x0002642Cu);        /* 0x026424 move.l #$2642c,$c0(a4) */

        v8e = rd16(m, a4 + 0x008Eu);               /* 0x02642C move.w $8e(a4),d0 */
        r->d[0] = set_word(r->d[0], v8e);
        if (v8e != rd16(m, a4 + 0x00CAu)) {        /* 0x026430 cmp.w $ca(a4),d0 ; bne $26220 */
            /* 0x026220 (no capture reaches it yet, not counted) */
            return Gl_026220(m, r);
        }

        r->d[0] = 0x30u;                           /* 0x026438 moveq #$30,d0 */
        push_long(m, r, 0x0002643Eu);              /* 0x02643A jsr $2683a(pc) */
        if (Gl_02683A(m, r) < 0) {
            return -1;
        }
        {
            uint8_t c9 = (uint8_t)(rd8(m, a4 + 0x00C9u) - 1u); /* 0x02643E subq.b #1,$c9(a4) */
            wr8(m, a4 + 0x00C9u, c9);
            if ((int8_t)c9 >= 0) {                 /* 0x026442 bpl.b $26488 */
                break;
            }
        }

        /* 0x026444..0x026486 (no capture reaches it yet, not counted) */
        r->a[0] = (rd16(m, a4) == 0u) ? 0x0061C204u : 0x0061C804u;
        r->a[1] = 0x00026910u;
        push_long(m, r, 0x00026460u);
        sGl_001D72(m, r);
        wr8(m, a4 + 0x00C9u, 8u);
        wr32(m, a4 + 0x00C0u, 0x0002646Eu);
        v8e = rd16(m, a4 + 0x008Eu);
        r->d[0] = set_word(r->d[0], v8e);
        if (v8e != rd16(m, a4 + 0x00CAu)) {
            return Gl_026220(m, r);
        }
        r->d[0] = 0x30u;
        push_long(m, r, 0x00026480u);
        if (Gl_02683A(m, r) < 0) {
            return -1;
        }
        {
            uint8_t c9 = (uint8_t)(rd8(m, a4 + 0x00C9u) - 1u);
            wr8(m, a4 + 0x00C9u, c9);
            if ((int8_t)c9 >= 0) {
                break;
            }
        }
    }

    /* 0x026488 */
    {
        uint8_t c9 = rd8(m, a4 + 0x00C9u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | c9;
        if (c9 != 7u && c9 != 3u) {                /* 0x02648C..0x026496 */
            r->a[7] += 4u;                         /* 0x026498 rts */
            return 0;
        }
    }

    if (rd16(m, a4) == 0u) {                       /* 0x02649A tst.w (a4) ; bne $26532 */
        r->a[0] = 0x0061C202u;                     /* 0x0264A0 lea $61c202,a0 */
        r->a[3] = r->a[0] + 0x0400u;               /* 0x0264A6 lea $400(a0),a3 */
        if (rd8(m, a5 - 0x5D1Au) != 0u && rd8(m, a5 - 0x5D18u) != 0u) { /* 0x0264AA..0x0264B4 */
            r->a[3] = r->a[0] + 0x0200u;           /* 0x0264B6 lea $200(a0),a3 */
            wr32(m, r->a[3] - 2u, 0u);             /* 0x0264BA */
            wr32(m, r->a[3] + 0x7Eu, 0u);          /* 0x0264BE */
            wr32(m, r->a[3] + 0xFEu, 0u);          /* 0x0264C2 */
            wr32(m, r->a[3] + 0x17Eu, 0u);         /* 0x0264C6 */
        }

        v8e = rd16(m, a4 + 0x008Eu);               /* 0x0264CA move.w $8e(a4),d2 */
        cnt = (int16_t)(v8e - 2u);                 /* 0x0264CE subq.w #2,d2 */
        r->d[2] = set_word(r->d[2], (uint16_t)cnt);
        if (cnt >= 0) {                            /* 0x0264D0 bmi.b $264ec */
            fill_gauge_tiles(m, r, 0x62E0u, cnt, 0x80);
            if (r->a[0] >= r->a[3]) {
                r->a[7] += 4u;                     /* 0x026530 rts */
                return 0;
            }
        }

        {
            uint16_t mid = (rd8(m, a4 + 0x00C9u) == 7u) ? 0x66E2u : 0x62E2u; /* 0x0264EC..0x0264F8 */
            r->d[0] = set_word(r->d[0], mid);
            if (r->a[0] >= r->a[3]) {              /* 0x0264FC cmpa.l a3,a0 ; bcc $26530 */
                r->a[7] += 4u;
                return 0;
            }
            {
                uint16_t d1w = (uint16_t)((mid & 0xFF00u) | (uint8_t)((mid & 0xFFu) + 1u));
                r->d[1] = set_word(r->d[1], d1w);
                wr16(m, r->a[0], mid);             /* 0x026504 */
                wr16(m, r->a[0] - 2u, d1w);        /* 0x026506 */
                r->a[0] += 0x80u;                  /* 0x02650A */
            }
        }

        cnt = (int16_t)(7 - (int16_t)rd16(m, a4 + 0x008Eu)); /* 0x02650E..0x026510 */
        r->d[2] = (uint32_t)(int32_t)cnt;          /* 0x02650E moveq #7,d2 */
        if (cnt >= 0) {                            /* 0x026514 bmi.b $26530 */
            fill_gauge_tiles(m, r, 0x62E4u, cnt, 0x80);
        }
        r->a[7] += 4u;                             /* 0x026530 rts */
        return 0;
    }

    /* 0x026532..0x0265C2 (no capture reaches it yet, not counted) */
    r->a[0] = 0x0061CB82u;
    r->a[3] = r->a[0] - 0x0400u;
    if (rd8(m, a5 - 0x5D1Au) != 0u && rd8(m, a5 - 0x5D18u) != 0u) {
        r->a[3] = r->a[0] - 0x0200u;
        wr32(m, r->a[3] - 2u, 0u);
        wr32(m, r->a[3] - 0x82u, 0u);
        wr32(m, r->a[3] - 0x102u, 0u);
        wr32(m, r->a[3] - 0x182u, 0u);
    }
    v8e = rd16(m, a4 + 0x008Eu);
    cnt = (int16_t)(v8e - 2u);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0xE2E0u, cnt, -0x80);
        if (r->a[0] <= r->a[3]) {
            r->a[7] += 4u;
            return 0;
        }
    }
    {
        uint16_t mid = (rd8(m, a4 + 0x00C9u) == 7u) ? 0xE6E2u : 0xE2E2u;
        r->d[0] = set_word(r->d[0], mid);
        if (r->a[0] <= r->a[3]) {
            r->a[7] += 4u;
            return 0;
        }
        {
            uint16_t d1w = (uint16_t)((mid & 0xFF00u) | (uint8_t)((mid & 0xFFu) + 1u));
            r->d[1] = set_word(r->d[1], d1w);
            wr16(m, r->a[0], mid);
            wr16(m, r->a[0] - 2u, d1w);
            r->a[0] -= 0x80u;
        }
    }
    cnt = (int16_t)(7 - (int16_t)rd16(m, a4 + 0x008Eu));
    r->d[2] = (uint32_t)(int32_t)cnt;
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0xE2E4u, cnt, -0x80);
    }
    r->a[7] += 4u;
    return 0;
}
