/* ROM 0x06848A: task body, slides a picture in step by step using one of five animation slots */
#include "kk_auto.h"

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    uint16_t w;
    int i;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A */
        r->a[7] += 4u;
        return 0;
    }
    sp = r->a[7] - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp;
    for (i = 0; i < 8; i++) wr32(m, sp + 4u * (uint32_t)i, r->d[i]);
    for (i = 0; i < 5; i++) wr32(m, sp + 32u + 4u * (uint32_t)i, r->a[i]);

    d2w = (uint16_t)(((r->d[0] >> 16) & 0xFFu) * 4u);              /* 0x05FB98 */
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC */
    d1w = rd16(m, a0 + 4u);
    a1 = rd32(m, a0);
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6 */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||                      /* 0x05FBC0 */
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;
            if ((int16_t)rd16(m, a2) < 0) {
                if ((int32_t)r->d[0] < 0) {
                    wr32(m, a0 + 6u, cur - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                    wr8(m, a0 + 0x0Fu, 0u);
                }
            }
            wr16(m, a0 + 4u, 0u);
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 */
    w = rd16(m, a2);
    if (w != 0) {
        r->d[0] = set_word(r->d[0], w);                            /* 0x05FC1A */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu)));
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u)));
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));
        push_long(m, r, r->a[0]);                                  /* 0x05FC30 */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) return -1;
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A */
        r->a[7] += 4u;
    }
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E */

    sp = r->a[7];                                                  /* 0x05FC42 */
    for (i = 0; i < 8; i++) r->d[i] = rd32(m, sp + 4u * (uint32_t)i);
    for (i = 0; i < 5; i++) r->a[i] = rd32(m, sp + 32u + 4u * (uint32_t)i);
    r->a[7] = sp + 56u;                                            /* 0x05FC46 rts */
    return 0;
}

/* ROM 0x0687E4: play one animation slot (0x0687E4..0x06883C share this shape) */
static int callee_slot(const f3mem_t *m, f3regs_t *r, uint32_t id, uint32_t ret)
{
    push_long(m, r, r->d[0]);                       /* movem.l d0,-(a7) */
    r->d[0] = id;
    push_long(m, r, ret);                           /* jsr $5fb8a */
    if (sKk_05FB8A(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                  /* pop d0, rts */
    return 0;
}

static int dispatch(const f3mem_t *m, f3regs_t *r)
{
    switch (r->a[0]) {
    case 0x0687E4u: return callee_slot(m, r, 0x0001006Eu, 0x0687F4u);
    case 0x0687FAu: return callee_slot(m, r, 0x0002006Fu, 0x06880Au);
    case 0x068810u: return callee_slot(m, r, 0x00030070u, 0x068820u);
    case 0x068826u: return callee_slot(m, r, 0x00040071u, 0x068836u);
    case 0x06883Cu: return callee_slot(m, r, 0x00050072u, 0x06884Cu);
    default: return -1;
    }
}

/* ROM 0x068882: play animation slot 7 */
static int sub_068882(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = set_word(r->d[4], 8u);                /* 0x068882 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);           /* 0x068886 */
    r->d[0] = 0x00070074u;                          /* 0x06888A */
    push_long(m, r, 0x068896u);                     /* 0x068890 */
    if (sKk_05FB8A(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x068896 rts */
    return 0;
}

/* movem.l d7/a0,-(a7); swap d7; move.w d7,$677e(a5); move.w #n,d1; jsr (a0) */
static int draw(const f3mem_t *m, f3regs_t *r, uint16_t d1, uint32_t ret)
{
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);
    wr16(m, r->a[5] + 0x677Eu, (uint16_t)r->d[7]);
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, ret);
    return dispatch(m, r);
}

/* move.l #0,$677e(a5); movem.l (a7)+,d7/a0; move.w #1,-(a7); jsr $a86 */
static int yield(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    wr32(m, r->a[5] + 0x677Eu, 0u);
    r->d[7] = rd32(m, r->a[7]);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_06848A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0684C4u: goto L_0684C4;
    case 0x0684FEu: goto L_0684FE;
    case 0x068512u: goto L_068512;
    case 0x06855Eu: goto L_06855E;
    default: break;
    }

    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x6A48u));             /* 0x06848A */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 2));               /* 0x06848E */
    r->a[0] = rd32(m, 0x068476u + (uint32_t)(int32_t)(int16_t)r->d[0]);  /* 0x068490 */
    wr16(m, r->a[5] + 0x6A48u, (uint16_t)(rd16(m, r->a[5] + 0x6A48u) + 1u)); /* 0x068494 */
    r->d[7] = 0u;                                                        /* 0x068498 */

L_06849A:
    r->d[7] -= 0x88000u;                                                 /* 0x06849A */
    if (draw(m, r, 0u, 0x0684B0u) < 0) return -1;                        /* 0x0684A0 */
    return yield(m, r, 0x0684C4u);                                       /* 0x0684B0 */

L_0684C4:
    r->a[7] += 2u;                                                       /* 0x0684C4 */
    if (r->d[7] != 0xFF9A0000u) goto L_06849A;                           /* 0x0684C6 */
L_0684D0:
    r->d[7] -= 0x28000u;                                                 /* 0x0684D0 */
    if (draw(m, r, 1u, 0x0684E6u) < 0) return -1;                        /* 0x0684D6 */
    push_long(m, r, 0x0684EAu);                                          /* 0x0684E6 */
    if (sub_068882(m, r) < 0) return -1;
    return yield(m, r, 0x0684FEu);                                       /* 0x0684EA */

L_0684FE:
    r->a[7] += 2u;                                                       /* 0x0684FE */
    r->d[0] = (r->d[7] << 16) | (r->d[7] >> 16);                         /* 0x068500 */
    if ((r->d[0] & 0xFFFFu) != 0xFF88u) goto L_0684D0;                   /* 0x068504 */
    push_word(m, r, 1u);                                                 /* 0x06850A */
    push_long(m, r, 0x068512u);
    r->pc = 0x000A86u;
    return 0;

L_068512:
    r->a[7] += 2u;                                                       /* 0x068512 */
    push_long(m, r, 0x068564u);                                          /* 0x068514 */
    push_word(m, r, 3u);
    push_long(m, r, 0x068522u);                                          /* 0x06851E */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;
    push_long(m, r, 0x04F57Cu);                                          /* 0x068524 */
    push_word(m, r, 0x2Bu);
    push_long(m, r, 0x068532u);                                          /* 0x06852E */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;
L_068534:
    r->d[7] += 0x8000u;                                                  /* 0x068534 */
    if (draw(m, r, 1u, 0x06854Au) < 0) return -1;                        /* 0x06853A */
    return yield(m, r, 0x06855Eu);                                       /* 0x06854A */

L_06855E:
    r->a[7] += 2u;                                                       /* 0x06855E */
    goto L_068534;                                                       /* 0x068560 */
}
