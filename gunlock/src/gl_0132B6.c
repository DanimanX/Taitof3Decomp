/* ROM 0x0132B6: Update camera horizontal scroll position (A5-0x2968) from active player X positions */
#include "gl_auto.h"

/* ROM 0x0133C2: Clamp scroll X target D0 within +-0x6600 of current camera X (A5-0x2968) and stage bounds [A5-0x3D10, A5-0x3D0C] */
static int sub_0133C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int32_t d0 = (int32_t)r->d[0];
    int32_t d1;
    int32_t max_v, min_v;

    push_long(m, r, r->d[1]);                       /* 0x0133C2 move.l d1, -(a7) */
    d1 = (int32_t)rd32(m, a5 - 0x2968u) - 0x6600;   /* 0x0133C4..0x0133C8 */
    if (d0 <= d1) {                                 /* 0x0133CE..0x0133D0 cmp.l d1, d0 ; ble */
        d0 = d1;                                    /* 0x0133E0 move.l d1, d0 */
    } else {
        d1 = (int32_t)rd32(m, a5 - 0x2968u) + 0x6600; /* 0x0133D2..0x0133D6 */
        if (d0 >= d1) {                             /* 0x0133DC..0x0133DE cmp.l d1, d0 ; blt */
            d0 = d1;                                /* 0x0133E0 move.l d1, d0 */
        }
    }

    max_v = (int32_t)rd32(m, a5 - 0x3D0Cu);         /* 0x0133E2 */
    min_v = (int32_t)rd32(m, a5 - 0x3D10u);         /* 0x0133EE */
    if (d0 > max_v) {                               /* 0x0133E6 ble */
        d0 = max_v;                                 /* 0x0133E8 */
    } else if (d0 < min_v) {                        /* 0x0133F2 bge */
        d0 = min_v;                                 /* 0x0133F4 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = rd32(m, r->a[7]);                     /* 0x0133F8 move.l (a7)+, d1 */
    r->a[7] = sp + 4u;                              /* 0x0133FA rts */
    return 0;
}

int Gl_0132B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t p1 = rd8(m, a5 - 0x5D1Au);              /* 0x0132B6 */
    uint8_t p2 = rd8(m, a5 - 0x5D18u);              /* 0x0132BA */
    uint8_t active = (uint8_t)(p1 | p2);
    int32_t d0, d1;
    uint32_t d2;
    int32_t base = (int32_t)rd32(m, a5 - 0x3D20u);
    int32_t max_v, min_v;
    uint32_t cam;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | active;
    if (active == 0u) {                             /* 0x0132BE beq $132f0 */
        d0 = 0;                                     /* 0x0132F0 moveq #0, d0 */
    } else if (p1 != 0u && p2 != 0u) {              /* 0x0132C0..0x0132CA */
        r->d[0] = rd32(m, a5 - 0x33E4u);            /* 0x0132CC */
        push_long(m, r, 0x0132D4u);                 /* 0x0132D0 jsr $133c2 */
        sub_0133C2(m, r);
        r->d[1] = r->d[0];                          /* 0x0132D4 */
        r->d[0] = rd32(m, a5 - 0x34E4u);            /* 0x0132D6 */
        push_long(m, r, 0x0132DEu);                 /* 0x0132DA jsr $133c2 */
        sub_0133C2(m, r);
        d1 = (int32_t)r->d[1];
        d0 = (int32_t)r->d[0];
        d0 = ((d0 - d1) >> 1) + d1 - base;          /* 0x0132DE..0x0132E4 */
        d1 = d0 >> 2;                               /* 0x0132E8..0x0132EA */
        d0 += d1;                                   /* 0x0132EC */
        r->d[1] = (uint32_t)d1;
    } else if (p1 != 0u) {                          /* 0x0132CA beq $132f4 */
        r->d[0] = rd32(m, a5 - 0x34E4u);            /* 0x0132F4 */
        push_long(m, r, 0x0132FCu);                 /* 0x0132F8 jsr $133c2 */
        sub_0133C2(m, r);
        d0 = (int32_t)r->d[0] - base;               /* 0x0132FC */
        d1 = d0 >> 3;                               /* 0x013300..0x013302 */
        d0 += d1;                                   /* 0x013304 */
        r->d[1] = (uint32_t)d1;
    } else {                                        /* 0x0132C4 beq $13308 */
        r->d[0] = rd32(m, a5 - 0x33E4u);            /* 0x013308 */
        push_long(m, r, 0x013310u);                 /* 0x01330C jsr $133c2 */
        sub_0133C2(m, r);
        d0 = (int32_t)r->d[0] - base;               /* 0x013310 */
        d1 = d0 >> 3;                               /* 0x013314..0x013316 */
        d0 += d1;                                   /* 0x013318 */
        r->d[1] = (uint32_t)d1;
    }

    d0 += base;                                     /* 0x01331A add.l -$3d20(a5), d0 */
    max_v = (int32_t)rd32(m, a5 - 0x3D0Cu);         /* 0x01331E */
    min_v = (int32_t)rd32(m, a5 - 0x3D10u);         /* 0x01332A */
    if (d0 > max_v) {                               /* 0x013322 ble */
        d0 = max_v;                                 /* 0x013324 */
    } else if (d0 < min_v) {                        /* 0x01332E bge */
        d0 = min_v;                                 /* 0x013330 */
    }

    d0 -= base;                                     /* 0x013334 */
    d0 = (int32_t)((uint32_t)((int64_t)d0 * (int32_t)rd32(m, a5 - 0x3D14u))); /* 0x013338 muls.l */
    d0 /= (int32_t)rd32(m, a5 - 0x3D18u);           /* 0x01333E divs.l */
    d0 += base;                                     /* 0x013344 */
    d0 -= 0x80;                                     /* 0x013348 */
    d2 = (uint32_t)d0;                              /* 0x01334E move.l d0, d2 */
    r->d[2] = d2;

    cam = rd32(m, a5 - 0x2968u);
    d0 -= (int32_t)cam;                             /* 0x013350 */
    r->d[1] = (uint32_t)d0 + 0x40u;                 /* 0x013354..0x013356 */
    if (r->d[1] <= 0x80u) {                         /* 0x01335C..0x013362 cmpi.l #$80, d1 ; bhi */
        wr32(m, a5 - 0x2968u, d2);                  /* 0x013364 */
        r->d[0] = (uint32_t)d0;
        r->a[7] = sp + 4u;                          /* 0x013368 rts */
        return 0;
    }

    d0 >>= 4;                                       /* 0x01336A asr.l #4, d0 */
    r->d[0] = (uint32_t)d0;
    if (d0 >= 0) {                                  /* 0x01336C bmi $13398 */
        if (d0 < 0x40) {                            /* 0x01336E..0x013374 blt $13384 */
            wr32(m, a5 - 0x2968u, cam + 0x40u);     /* 0x013384 */
        } else if (d0 > 0x180) {                    /* 0x013376..0x01337C bgt $1338e */
            wr32(m, a5 - 0x2968u, cam + 0x180u);    /* 0x01338E */
        } else {
            wr32(m, a5 - 0x2968u, cam + (uint32_t)d0); /* 0x01337E */
        }
    } else {
        if (d0 > -0x40) {                           /* 0x013398..0x01339E cmpi.l #$ffffffc0, d0 ; bgt $133ae */
            wr32(m, a5 - 0x2968u, cam - 0x40u);     /* 0x0133AE */
        } else if (d0 < -0x180) {                   /* 0x0133A0..0x0133A6 cmpi.l #$fffffe80, d0 ; blt $133b8 */
            wr32(m, a5 - 0x2968u, cam - 0x180u);    /* 0x0133B8 */
        } else {
            wr32(m, a5 - 0x2968u, cam + (uint32_t)d0); /* 0x0133A8 */
        }
    }

    r->a[7] = sp + 4u;                              /* 0x013382..0x0133C0 rts */
    return 0;
}
