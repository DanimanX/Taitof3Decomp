/* ROM 0x053888: task body, waits for a player (either side) to press in, then hands over to 0x053EE0 / 0x053588 */
#include "kk_auto.h"

/* ROM 0x096D0A: forward to the sound command 0x096D1A when enabled */
static int sub_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0 ||            /* 0x096D0A */
        (rd8(m, r->a[5] + 0x3156u) & 0x40u))                /* 0x096D10 */
        return Kk_096D1A(m, r);
    r->a[7] += 4u;                                          /* 0x096D18 rts */
    return 0;
}

/* move.w #$202,$6364(a5); move.w $6364(a5),-(a7); jsr $96d0a; addq.l #2,a7 */
static int sound_202(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    wr16(m, r->a[5] + 0x6364u, 0x0202u);
    push_word(m, r, rd16(m, r->a[5] + 0x6364u));
    push_long(m, r, ret);
    if (sub_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;
    return 0;
}

static int wait(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_053888(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x053896u: goto L_053896;
    case 0x0538BEu: goto L_0538BE;
    case 0x0538CCu: goto L_0538CC;
    case 0x0538FCu: goto L_0538FC;
    case 0x053910u: goto L_053910;
    case 0x053924u: goto L_053924;
    case 0x05393Au: goto L_05393A;
    default: break;
    }

    wr8(m, r->a[5] + 0x6363u, 1u);                          /* 0x053888 */
    return wait(m, r, 0x0Au, 0x053896u);                    /* 0x05388E */

L_053896:
    r->a[7] += 2u;                                          /* 0x053896 */
    if (sound_202(m, r, 0x0538A8u) < 0) return -1;          /* 0x053898 */
    r->a[0] = r->a[5] + 0x138Au;                            /* 0x0538AA */
    r->a[1] = r->a[5] + 0x138Eu;
    r->a[2] = r->a[5] + 0x138Cu;
    r->a[3] = r->a[5] + 0x1390u;
    goto L_0538F4;                                          /* 0x0538BA */

L_0538BE:
    wr8(m, r->a[5] + 0x6362u, 1u);                          /* 0x0538BE */
    return wait(m, r, 0x0Au, 0x0538CCu);                    /* 0x0538C4 */

L_0538CC:
    r->a[7] += 2u;                                          /* 0x0538CC */
    if (sound_202(m, r, 0x0538DEu) < 0) return -1;          /* 0x0538CE */
    r->a[2] = r->a[5] + 0x138Au;                            /* 0x0538E0 */
    r->a[3] = r->a[5] + 0x138Eu;
    r->a[0] = r->a[5] + 0x138Cu;
    r->a[1] = r->a[5] + 0x1390u;

L_0538F4:
    return wait(m, r, 1u, 0x0538FCu);                       /* 0x0538F4 */

L_0538FC:
    r->a[7] += 2u;                                          /* 0x0538FC */
    if (rd8(m, r->a[5] + 0x6316u) & 0x04u)                  /* 0x0538FE */
        goto L_0538F4;
L_053908:
    return wait(m, r, 1u, 0x053910u);                       /* 0x053908 */

L_053910:
    r->a[7] += 2u;                                          /* 0x053910 */
    if (rd16(m, r->a[5] - 0x1E96u) == 0) {                  /* 0x053912 */
        push_long(m, r, 0x05391Cu);                         /* 0x053918 */
        if (Kk_05415E(m, r) < 0) return -1;
    }
    push_long(m, r, 0x053920u);                             /* 0x05391C */
    if (Kk_053D94(m, r) < 0) return -1;
    if (r->d[7] & 0xFFu) {                                  /* 0x053920 */
        r->pc = 0x053EE0u;
        return 0;
    }
L_053924:
    if (!(rd8(m, r->a[5] + 0x6316u) & 0x80u))               /* 0x053924 */
        goto L_053908;
    if (rd16(m, r->a[5] + 0x45ACu) != 9u) {                 /* 0x053930 */
        r->pc = 0x053588u;
        return 0;
    }
L_05393A:
    push_word(m, r, 0u);                                    /* 0x05393A */
    push_word(m, r, 0x50u);
    push_word(m, r, 0x30u);
    push_word(m, r, rd16(m, r->a[5] + 0x6364u));
    push_long(m, r, 0x053950u);                             /* 0x05394A */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 8u;
    push_long(m, r, 0x053958u);                             /* 0x053952 */
    if (Kk_0055B2(m, r) < 0) return -1;
    r->pc = 0x053958u;                                      /* 0x053958: jsr $a974 */
    return 0;
}
