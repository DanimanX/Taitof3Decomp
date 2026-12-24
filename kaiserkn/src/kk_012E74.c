/* ROM 0x012E74: set fighter A2 priority 0xC, anim 0x11, and callback pointer A2+0xB8 (0x012EF2 when ROM 0x1FFFFE != 1), then tail-jump to 0x00605A -> Kk_006066. */
#include "kk_auto.h"

/* 0x001FF4: two random words: first one in the high half of D0, second in the low half */
static int random_long(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                        /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                            /* falls into 0x001FFA */
}

int Kk_012E74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* This ROM has 3 (not 1) at 0x1FFFFE, so the game never runs 0x012E8A-0x012EA4: captures enter there through r->pc. */
    switch (r->pc) {
    case 0x001FF4u: { if (random_long(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    case 0x012E8Au: goto L_012E8A;
    case 0x012E90u: goto L_012E90;
    case 0x012E9Cu: goto L_012E9C;
    default: break;
    }
    wr16(m, a2 + 0x10u, 0x000Cu);                                  /* 0x012E74 move.w #$c,$10(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                  /* 0x012E7A move.w #$11,$5a(a2) */

    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x012E80..0x012E88 cmpi.w #$1,$1ffffe.l ; bne.b $12ea8 */
        wr32(m, a2 + 0xB8u, 0x00012EF2u);                          /* 0x012EA8..0x012EB0 move.l #$12ef2,$b8(a2) ; jmp $605a.w */
        goto L_00605A;
    }
L_012E8A:
    push_long(m, r, 0x00012E8Eu);                                  /* 0x012E8A jsr $1ff4.w */
    if (random_long(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x012E8E bmi.b $12e9c (flags of the second word) */
        goto L_012E9C;
    }
L_012E90:
    wr32(m, a2 + 0xB8u, 0x00012EE6u);                              /* 0x012E90..0x012E98 move.l #$12ee6,$b8(a2) ; jmp $605a.w */
    goto L_00605A;
L_012E9C:
    wr32(m, a2 + 0xB8u, 0x00012EECu);                              /* 0x012E9C..0x012EA4 move.l #$12eec,$b8(a2) ; jmp $605a.w */

L_00605A:
    push_long(m, r, 0x0000605Eu);                                  /* 0x00605A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0010u);                                      /* 0x00605E move.w #$10,-(a7) */
    push_long(m, r, 0x00006066u);                                  /* 0x006062 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */

    if (Kk_006066(m, r) < 0) {                                     /* 0x006066..0x00609A */
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
    r->pc = r->a[0];                                                   /* 0x00609A jmp (a0) */
    return 0;
}
