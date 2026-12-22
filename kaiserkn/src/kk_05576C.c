/* ROM 0x05576C: scroll task: accumulate the velocity at A5+0x6348/0x634C several steps per frame until 0x633E reaches the limit at 0x6344. */
#include "kk_auto.h"

/* ROM 0x055FDE: D0.w = 0 on every other call while A5-0x1E96 is set, else 0xFFFF. */
static void sub_055FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x055FDE move.w #$ffff,d0 */
    if (rd16(m, a5 - 0x1E96u) != 0u) {                             /* 0x055FE2 tst.w ; beq */
        uint8_t b = rd8(m, a5 + 0x635Eu);                          /* 0x055FEA btst #0 */
        if ((b & 1u) == 0u) {
            wr8(m, a5 + 0x635Eu, (uint8_t)(b | 1u));               /* 0x055FF2 bset */
            r->d[0] = set_word(r->d[0], 0u);                       /* 0x055FF8 move.w #$0,d0 */
        } else {
            wr8(m, a5 + 0x635Eu, (uint8_t)(b & 0xFEu));            /* 0x055FFE bclr */
        }
    }
    r->a[7] += 4u;                                                 /* 0x056004 rts */
}

int Kk_05576C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int i;

    switch (r->pc) {
    case 0x05576Cu:
        goto L_05576C;
    case 0x0557BEu:
        goto L_0557BE;
    case 0x0557D2u:
        goto L_0557D2;
    case 0x0557D8u:
        goto L_0557D8;
    default:
        return -1;
    }

L_0557BE:
    r->a[7] += 2u;                                                 /* 0x0557BE addq.l ; 0x0557C0 bra.w $5576c */

L_05576C:
    r->a[7] -= 16u;                                                /* 0x05576C movem.l d0-d3,-(a7) */
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, r->d[i]);
    r->d[1] = set_word(r->d[1], 3u);                               /* 0x055770 move.w #$3,d1 */
    if ((int8_t)rd8(m, a5 + 0x6346u) < 0)                          /* 0x055774 tst.b ; 0x055778 bpl */
        r->d[1] = set_word(r->d[1], 4u);                           /* 0x05577C move.w #$4,d1 */
    push_long(m, r, 0x00055784u);                                  /* 0x055780 jsr $55fde(pc) */
    sub_055FDE(m, r);
    if ((uint8_t)r->d[0] == 0u)                                    /* 0x055784 tst.b d0 ; bne ; 0x055786 bne.b $5578a */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 6u));     /* 0x055788 addq.w #$6,d1 */
    r->d[0] = rd32(m, a5 + 0x6348u);                               /* 0x05578A move.l */
    r->d[2] = rd32(m, a5 + 0x634Cu);                               /* 0x05578E move.l */
    for (;;) {
        uint16_t c;
        wr32(m, a5 + 0x633Au, rd32(m, a5 + 0x633Au) + r->d[0]);    /* 0x055792 add.l */
        wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) - r->d[0]);    /* 0x055796 sub.l */
        wr32(m, a5 + 0x633Eu, rd32(m, a5 + 0x633Eu) + r->d[2]);    /* 0x05579A add.l */
        wr32(m, a5 - 0x7EECu, rd32(m, a5 - 0x7EECu) - r->d[2]);    /* 0x05579E sub.l */
        r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x6344u));        /* 0x0557A2 move.w */
        if ((int16_t)r->d[3] <= (int16_t)rd16(m, a5 + 0x633Eu))    /* 0x0557A6 cmp.w ; 0x0557AA ble */
            goto L_0557C4;
        c = (uint16_t)((uint16_t)r->d[1] - 1u);                    /* 0x0557AE dbra d1 */
        r->d[1] = set_word(r->d[1], c);
        if (c == 0xFFFFu)
            break;
    }
    for (i = 0; i < 4; i++)                                        /* 0x0557B2 movem.l (a7)+,d0-d3 */
        r->d[i] = rd32(m, r->a[7] + 4u * (uint32_t)i);
    r->a[7] += 16u;
    push_word(m, r, 1u);                                           /* 0x0557B6 move.w #$1,-(a7) */
    push_long(m, r, 0x000557BEu);                                  /* 0x0557BA jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0557C4:
    wr8(m, a5 + 0x6334u, (uint8_t)(rd8(m, a5 + 0x6334u) | 1u));    /* 0x0557C4 bset.b #$0 */
    push_word(m, r, 1u);                                           /* 0x0557CA move.w #$1,-(a7) */
    push_long(m, r, 0x000557D2u);                                  /* 0x0557CE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0557D2:
    r->a[7] += 2u;                                                 /* 0x0557D2 addq.l #$2,a7 */
    push_long(m, r, 0x000557D8u);                                  /* 0x0557D4 jsr $cfe.w (task exit) */
    r->pc = 0x000CFEu;
    return 0;

L_0557D8:                                                          /* the game never gets here: 0x000CFE ends the task */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                       /* 0x0557D8 rts */
    return 0;
}
