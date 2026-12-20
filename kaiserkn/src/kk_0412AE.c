/* ROM 0x0412AE: task body, scrolls two sprites apart/together (curtain), one step per frame */
#include "kk_auto.h"

#define W(n, v) (r->d[n] = set_word(r->d[n], (uint16_t)(v)))

/* 0x0412DE / 0x04134A: d4 = high-word byte of d7 doubled in the high word, 0xFB01 below */
static void pack(f3regs_t *r)
{
    uint32_t b = (r->d[7] >> 16) & 0xFFu;
    W(4, (b << 8) | b);
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    W(4, 0xFB01u);
}

int Kk_0412AE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x041314u: goto L_041314;
    case 0x041384u: goto L_041384;
    default: break;
    }

    r->d[7] = 0x00E80000u;                          /* 0x0412AE */
    r->d[5] = 0x13u;                                /* 0x0412B4 */
L_0412B6:
    push_long(m, r, r->d[5]);                       /* 0x0412B6 */
    W(0, 0x1213u); W(2, 0x9Fu); W(3, 0x7Fu); W(5, 0x32Eu); /* 0x0412B8 */
    if (r->d[7] != 0) {                             /* 0x0412C8 */
        r->d[6] += 0x40000u;                        /* 0x0412CC */
        r->d[7] -= r->d[6];                         /* 0x0412D2 */
    }
    if (r->d[7] == 0 || (r->d[7] & 0x80000000u)) {  /* 0x0412D4 */
        r->d[7] = 0;                                /* 0x0412D8 */
        W(2, r->d[2] + 1u);                         /* 0x0412DA */
        W(3, r->d[3] + 1u);                         /* 0x0412DC */
    }
    pack(r);                                        /* 0x0412DE */
    push_long(m, r, 0x0412F4u);                     /* 0x0412EE */
    Kk_003E3C(m, r);
    W(0, 0x1211u); W(2, 0xA0u); W(3, 0xC0u); W(5, 0x3F0u); /* 0x0412F4 */
    push_long(m, r, 0x04130Au);                     /* 0x041304 */
    Kk_003E3C(m, r);
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;      /* 0x04130A */
    push_word(m, r, 1u);                            /* 0x04130C */
    push_long(m, r, 0x041314u);                     /* 0x041310 */
    r->pc = 0x000A86u;
    return 0;

L_041314:
    r->a[7] += 2u;                                  /* 0x041314 */
    if (rd8(m, r->a[5] + 0x4562u) == 0)             /* 0x041316 */
        goto L_0412B6;
    W(5, r->d[5] - 1u);                             /* 0x04131C */
    if ((r->d[5] & 0xFFFFu) != 0xFFFFu)
        goto L_0412B6;
    r->d[6] = 0;                                    /* 0x041320 */

L_041322:
    if (!(r->d[7] & 0x80000000u)) {                 /* 0x041322 */
        r->d[6] += 0x20000u;                        /* 0x041326 */
        r->d[7] += r->d[6];                         /* 0x04132C */
        if (r->d[7] >= 0x00FF0000u) {               /* 0x04132E */
            r->d[7] = 0xFFFFFFFFu;                  /* 0x041336 */
        } else {
            W(0, 0x1213u); W(2, 0x9Fu); W(3, 0x7Fu); W(5, 0x32Eu); /* 0x04133A */
            pack(r);                                /* 0x04134A */
            push_long(m, r, 0x041360u);             /* 0x04135A */
            Kk_003E3C(m, r);
        }
    }
    W(0, 0x1211u); W(2, 0xA0u); W(3, 0xC0u);        /* 0x041360 */
    r->d[4] = 0;                                    /* 0x04136C */
    W(4, 0xFB01u);                                  /* 0x04136E */
    W(5, 0x3F0u);                                   /* 0x041372 */
    push_long(m, r, 0x04137Cu);                     /* 0x041376 */
    Kk_003E3C(m, r);
    push_word(m, r, 1u);                            /* 0x04137C */
    push_long(m, r, 0x041384u);                     /* 0x041380 */
    r->pc = 0x000A86u;
    return 0;

L_041384:
    r->a[7] += 2u;                                  /* 0x041384 */
    goto L_041322;                                  /* 0x041386 */
}
