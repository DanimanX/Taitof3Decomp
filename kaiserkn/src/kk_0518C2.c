/* ROM 0x0518C2: build the menu records of 0x10 bytes at A5+0x61A6 (number, line, text, action) from the lists at ROM 0x051A42 and 0x051ADC, then go to the menu 0x0515C6 */
#include "kk_auto.h"

int Kk_0518C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x630Au, 0x00u);                                       /* 0x0518C2 move.b #$0, $630a(a5) */
    r->a[0] = 0x00051972u;                                             /* 0x0518C8 lea.l $51972(pc), a0 */
    wr32(m, a5 + 0x62FAu, r->a[0]);                                    /* 0x0518CC move.l a0, $62fa(a5) */
    r->a[0] = 0x004161A6u;                                             /* 0x0518D0 lea.l $4161a6.l, a0 */
    r->a[1] = 0x00051A42u;                                             /* 0x0518D6 lea.l $51a42.l, a1 */
    r->a[2] = 0x00051ADCu;                                             /* 0x0518DC lea.l $51adc.l, a2 */
    r->d[0] = 0u;                                                      /* 0x0518E2 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0005u);                              /* 0x0518E4 move.w #$5, d1 */
L_0518E8:
    if ((int32_t)rd32(m, r->a[1]) < 0) goto L_051918;                  /* 0x0518E8..0x0518EA tst.l (a1) ; bmi.w $51918 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0518EE move.w d0, (a0) */
    wr16(m, r->a[0] + 0x2u, (uint16_t)r->d[1]);                        /* 0x0518F0 move.w d1, $2(a0) */
    r->a[4] = rd32(m, r->a[1]);                                        /* 0x0518F4 movea.l (a1), a4 */
    if (rd8(m, r->a[4]) == 0u) goto L_05194E;                          /* 0x0518F6..0x0518F8 tst.b (a4) ; beq.w $5194e */
    goto L_051962;                                                     /* 0x0518FC jmp $51962.l */
L_051902:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x051902 addq.w #$1, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x051904 addq.w #$1, d1 */
    r->a[0] += 0x10u;                                                  /* 0x051906 adda.w #$10, a0 */
    r->a[1] += 4u;                                                     /* 0x05190A adda.w #$4, a1 */
    r->a[2] += 4u;                                                     /* 0x05190E adda.w #$4, a2 */
    goto L_0518E8;                                                     /* 0x051912 jmp $518e8.l */
L_051918:
    wr32(m, r->a[0], 0xFFFFFFFFu);                                     /* 0x051918 move.l #$ffffffff, (a0) */
    wr32(m, r->a[0] + 0x4u, 0xFFFFFFFFu);                              /* 0x05191E move.l #$ffffffff, $4(a0) */
    wr32(m, r->a[0] + 0x8u, 0xFFFFFFFFu);                              /* 0x051926 move.l #$ffffffff, $8(a0) */
    wr32(m, r->a[0] + 0xCu, 0xFFFFFFFFu);                              /* 0x05192E move.l #$ffffffff, $c(a0) */
    r->a[0] -= 0x10u;                                                  /* 0x051936 suba.w #$10, a0 */
    wr32(m, a5 + 0x62F6u, r->a[0]);                                    /* 0x05193A move.l a0, $62f6(a5) */
    r->a[1] = 0x004161A6u;                                             /* 0x05193E lea.l $4161a6.l, a1 */
    wr32(m, a5 + 0x62FAu, r->a[1]);                                    /* 0x051944 move.l a1, $62fa(a5) */
    { r->pc = 0x000515C6u; return 0; }                                 /* 0x051948 jmp $515c6.l */
L_05194E:
    wr32(m, r->a[0] + 0x4u, rd32(m, a5 + 0x62FAu));                    /* 0x05194E move.l $62fa(a5), $4(a0) */
    wr32(m, r->a[0] + 0x8u, 0x00000000u);                              /* 0x051954 move.l #$0, $8(a0) */
    goto L_051902;                                                     /* 0x05195C jmp $51902.l */
L_051962:
    wr32(m, r->a[0] + 0x4u, rd32(m, r->a[1]));                         /* 0x051962 move.l (a1), $4(a0) */
    wr32(m, r->a[0] + 0x8u, rd32(m, r->a[2]));                         /* 0x051966 move.l (a2), $8(a0) */
    goto L_051902;                                                     /* 0x05196A jmp $51902.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x051970 rts  */
    return 0;
}
