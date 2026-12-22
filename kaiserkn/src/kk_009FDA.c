/* ROM 0x009FDA: palette viewer of the test menu: the 32 colour values of the row in hex, the selected one highlighted. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00239C: write D0 as 4 hex digits downwards from A0 with the attribute in D6 */
static int sub_00239C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[5]);                                        /* 0x00239C movem.l d4-d5, -(a7) */
    push_long(m, r, r->d[4]);
    r->d[5] = set_word(r->d[5], 3u);                                 /* 0x0023A0 move.w #$3, d5 */
    r->d[4] = r->d[0];                                               /* 0x0023A4 move.l d0, d4 */
L_0023A6:
    r->d[4] = set_word(r->d[4], (uint16_t)(((uint16_t)r->d[4] << 4) | ((uint16_t)r->d[4] >> 12))); /* 0x0023A6 rol.w #$4, d4 */
    r->d[6] = set_byte(r->d[6], (uint8_t)r->d[4]);                   /* 0x0023A8 move.b d4, d6 */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] & 0xFu));          /* 0x0023AA andi.b #$f, d6 */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 0x30u));         /* 0x0023AE addi.b #$30, d6 */
    if ((uint8_t)r->d[6] < 0x3Au) goto L_0023BA;                     /* 0x0023B2 cmpi.b #$3a, d6 ; 0x0023B6 bcs.b $23ba */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 7u));            /* 0x0023B8 addq.b #$7, d6 */
L_0023BA:
    wr16(m, r->a[0], (uint16_t)r->d[6]);                             /* 0x0023BA move.w d6, (a0) */
    r->a[0] += 0xFFFFFF80u;                                          /* 0x0023BC adda.l #$ffffff80, a0 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));           /* 0x0023C2 dbra d5, $23a6 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_0023A6;
    r->d[4] = rd32(m, r->a[7]);                                      /* 0x0023C6 movem.l (a7)+, d4-d5 */
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x0023CA rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_009FDA(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x61C44Cu;                                             /* 0x009FDA lea.l $61c44c.l, a1 */
    r->a[2] = r->a[5] + 0x2802u;                                     /* 0x009FE0 lea.l $2802(a5), a2 */
    r->d[7] = set_word(r->d[7], 0u);                                 /* 0x009FE4 clr.w d7 */
L_009FE6:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x009FE6 move.w #$8300, d6 */
    if ((uint16_t)r->d[7] != rd16(m, r->a[5] + 0x27F8u)) goto L_009FF4; /* 0x009FEA cmp.w $27f8(a5), d7 ; 0x009FEE bne.b $9ff4 */
    r->d[6] = set_word(r->d[6], 0xC700u);                            /* 0x009FF0 move.w #$c700, d6 */
L_009FF4:
    r->a[0] = r->a[1];                                               /* 0x009FF4 movea.l a1, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                   /* 0x009FF6 move.w (a2)+, d0 */
    r->a[2] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                  /* 0x009FF8 move.w d0, d0 */
    CALL(sub_00239C, 0x00239Cu, 0x00A000u);                           /* 0x009FFA jsr $239c.l */
    r->a[1] -= 2u;                                                   /* 0x00A000 subq.w #$2, a1 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));           /* 0x00A002 addq.w #$1, d7 */
    if ((uint16_t)r->d[7] != 0x20u) goto L_009FE6;                   /* 0x00A004 cmpi.w #$20, d7 ; 0x00A008 bne.b $9fe6 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00A00A rts */
    r->a[7] += 4u;
    return 0;
}
