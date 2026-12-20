/* ROM 0x011D38: fighter airborne grab loop: latch the partner fighter, then animate until landing. */
#include "kk_auto.h"

int Kk_011D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], sp;

L_11D38:
    if (rd32(m, a2 + 8u) == 0u) {                           /* 0x011D38 */
        /* 0x011DE2 -> jmp 0x005A74 (no capture reaches it yet) */
        return -1;
    }
    if (!(rd8(m, a2 + 2u) & 0x08u)) {                       /* 0x011D40 */
        if (rd8(m, a4 + 6u) != 0u) {                        /* 0x011D48 */
            uint32_t a0 = rd32(m, a2 + 0x2Cu);              /* 0x011D4E */
            r->a[0] = a0;
            wr32(m, a0 + 0x2Cu, a2);                        /* 0x011D52 */
            wr8(m, a0 + 1u, 0x80u);                         /* 0x011D56 */
            if (rd16(m, a2 + 0x14u) != 6u)                  /* 0x011D5C */
                wr8(m, a0 + 1u, rd8(m, a0 + 1u) | 0x40u);   /* 0x011D64 */
            wr16(m, a0 + 4u, rd16(m, a2 + 4u));             /* 0x011D6A */
            wr16(m, a0 + 8u, rd16(m, a2 + 8u));             /* 0x011D70 */
            wr16(m, a0 + 0xCu, rd16(m, a2 + 0xCu));         /* 0x011D76 */
            wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));       /* 0x011D7C */
            wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);         /* 0x011D82 */
            wr16(m, a0 + 0x14u, 0x001Bu);                   /* 0x011D86 */
            wr16(m, a0 + 0x1Au, 0u);                        /* 0x011D8C */
            push_long(m, r, a0);                            /* 0x011D90 */
            push_word(m, r, 0x001Bu);                       /* 0x011D92 */
            push_long(m, r, 0x00011D9Au);                   /* 0x011D96 */
            if (Kk_000C3E(m, r)) return -1;
            r->a[7] += 6u;                                  /* 0x011D9A */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 0x08u);       /* 0x011D9C */
        }
    }
    if (rd16(m, a2 + 0x40u) == 0u && rd8(m, a4 + 6u) == 3u) /* 0x011DA2..0x011DAE */
        wr32(m, a2 + 0x40u, 0xFFFFC000u);                   /* 0x011DB0 */
    if (rd16(m, a2 + 0x62u) == 0x000Bu) {                   /* 0x011DB8 */
        push_long(m, r, r->d[0]);                           /* 0x011DC0 */
        r->d[0] = set_word(r->d[0], 0x0092u);               /* 0x011DC4 */
        push_long(m, r, 0x00011DCEu);                       /* 0x011DC8 */
        if (Kk_007C16(m, r)) return -1;
        r->d[0] = rd32(m, r->a[7]);                         /* 0x011DCE */
        r->a[7] += 4u;
    }
    push_long(m, r, r->d[6]);                               /* 0x011DD2 */
    push_long(m, r, 0x00011DDAu);                           /* 0x011DD6 jsr $66de */
    sp = r->a[7];
    if (Kk_0066DE(m, r)) {
        if (r->a[7] != sp) return -1;
        /* 0x006902: 0x0066DE yields; the segment ends inside the callee */
        push_word(m, r, 1u);
        push_long(m, r, 0x0000690Au);                       /* 0x006906 jsr $a86 */
        r->pc = 0x000A86u;
        return 0;
    }
    /* 0x011DDA: 0x0066DE returned (end of animation script) */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    a2 = r->a[2];
    a4 = r->a[4];
    goto L_11D38;                                           /* 0x011DDE */
}
