/* ROM 0x05181E: draw debug menu entry list at 0x4161A6 via 0x051984 until negative sentinel, then tail-jump to 0x0515CC. */
#include "kk_auto.h"

/* ROM 0x051A14: wait A5+0x6310 frames (returns immediately when 0). */
static int sKk_051A14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n;

    push_long(m, r, r->d[0]);                                      /* 0x051A14 movem.l d0,-(a7) */
    n = rd16(m, r->a[5] + 0x6310u);                                /* 0x051A18 move.w $6310(a5),d0 */
    r->d[0] = set_word(r->d[0], n);
    if (n != 0u) {
        /* 0x051A22..0x051A2E (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x051A34 movem.l (a7)+,d0 */
    r->a[7] += 8u;                                                 /* 0x051A38 rts (pop d0 + return addr) */
    return 0;
}

/* ROM 0x051984: draw null-terminated string A0 to text layer (inlined because kk_051984.c drops the jsr 0x051A14 return address). */
static int sKk_051984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a1;

    r->a[7] -= 16u;                                                /* 0x051984 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x051988 move.b #$ff,$6313(a5) */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x630Cu));                 /* 0x05198E move.w $630c(a5),d0 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x630Eu));                 /* 0x051992 move.w $630e(a5),d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));              /* 0x051996 lsl.w #$1,d0 */
    d1 = (uint32_t)((int32_t)(int16_t)d1 * 0x80);                  /* 0x051998 muls.w #$80,d1 */
    a1 = 0x0061CECEu;                                              /* 0x05199C movea.l #$61cece,a1 */
    a1 -= (uint32_t)(int32_t)(int16_t)d0;                          /* 0x0519A2 suba.w d0,a1 */
    a1 -= (uint32_t)(int32_t)(int16_t)d1;                          /* 0x0519A4 suba.w d1,a1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;

    if ((int16_t)rd16(m, a5 + 0x6314u) < 0) {                      /* 0x0519A6 tst.w $6314(a5) */
        r->d[0] = (uint32_t)((rd8(m, a5 + 0x6312u) & 0x7Eu) | 0x81u); /* 0x0519AE..0x0519BC */
        for (;;) {
            wr8(m, r->a[1], (uint8_t)r->d[0]);                     /* 0x0519C0 move.b d0,(a1) */
            wr8(m, r->a[1] + 1u, rd8(m, r->a[0]));                 /* 0x0519C2 move.b (a0)+,$1(a1) */
            r->a[0] += 1u;
            if (rd8(m, r->a[0]) == 0u) {                           /* 0x0519C6..0x0519C8 tst.b (a0) ; beq.w $519dc */
                break;
            }
            r->a[1] -= 2u;                                         /* 0x0519CC adda.w #$fffe,a1 */
            push_long(m, r, 0x000519D6u);                          /* 0x0519D0 jsr $51a14.l */
            if (sKk_051A14(m, r) < 0) {
                return -1;
            }
        }
    } else {
        /* 0x0519E8..0x051A0E (no capture reaches it yet, not counted) */
        return -1;
    }

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x0519DC move.b #$ff,$6313(a5) */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0519E2 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;                                                /* 0x0519E6 rts (pop regs + return addr) */
    return 0;
}

int Kk_05181E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x05181E  lea.l $4161a6.l, a1 */
    r->a[1] = 0x004161A6u;

    do {
        /* 0x051824  move.w #$a, $630c(a5) */
        wr16(m, a5 + 0x630Cu, 0x000Au);
        /* 0x05182A  move.w $2(a1), $630e(a5) */
        wr16(m, a5 + 0x630Eu, rd16(m, r->a[1] + 2u));
        /* 0x051830  move.w #$0, $6310(a5) */
        wr16(m, a5 + 0x6310u, 0x0000u);
        /* 0x051836  move.b #$4, $6312(a5) */
        wr8(m, a5 + 0x6312u, 0x04u);
        /* 0x05183C  movea.l $4(a1), a0 */
        r->a[0] = rd32(m, r->a[1] + 4u);
        /* 0x051840  jsr $51984.l */
        push_long(m, r, 0x00051846u);
        if (sKk_051984(m, r) < 0) {
            return -1;
        }
        /* 0x051846  adda.w #$10, a1 */
        r->a[1] += 16u;
        /* 0x05184A  tst.l (a1) ; 0x05184C  bpl.b $51824 */
    } while ((int32_t)rd32(m, r->a[1]) >= 0);

    /* 0x05184E  jmp $515cc.l */
    r->pc = 0x000515CCu;
    return 0;
}
