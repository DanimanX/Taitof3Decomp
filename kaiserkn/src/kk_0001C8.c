/* ROM 0x0001C8: initialize the board after the RAM test, up to the user stack handoff. */
#include "kk_auto.h"
#include <stddef.h>

/* Captures from kaiserkn/work/tools
 * inj.py 0001C8 P_play2500 0004E4 N=1 MAXF=500 F3_EXIT=000238 F3_EXITPC=1 F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_FRAMEVAR=000100 F3_INJECT_REGS=A5=410000,A0=1C8,A2=400000,A4=400000,A6=1236,D0=1FFFC,D5=1FF00 F3_PORTS=1 F3_PAL=1 F3_EEPROM=1 F3_POKE8=413148=1C,413149=00 F3_EEP_POKEW=0=5441,1=4954,2=4F03,3=434D,4=384F,5=7001,6=3527,7=3000,8=0000,9=0201,A=FF89,B=0000,C=0000,D=0000,E=0000,F=C11A F3_INPUT=none
 */

/* ROM 0x00041A: initialize all four line tables per bank and the eight control blocks. */
static int init_line_ram(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x000488u;                         /* 0x00041A lea */
    r->a[1] = 0x624000u;                         /* 0x00041E movea.l */
    r->d[3] = 7u;                                /* 0x000424 moveq */
    r->d[0] = rd8(m, r->a[5] - 0x7EFAu) ? 2u : 0x3Eu; /* 0x000426..0x00042E */
    r->a[1] += r->d[0];                          /* 0x000430 adda.l */
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]); /* 0x000432 move.w */
    do {
        for (unsigned i = 0; i < 4; ++i) {
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); /* 0x000436/3A/3E/42 move.w */
            r->a[0] += 2u;
            push_long(m, r, 0x00043Au + 4u * i); /* 0x000438/3C/40/44 bsr */
            if (Kk_000478(m, r) < 0) return -1;
        }
        r->a[1] += 0x800u;                       /* 0x000446 lea */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u)); /* 0x00044A dbra */
    } while ((uint16_t)r->d[3] != 0xFFFFu);

    r->a[1] = 0x620000u;                         /* 0x00044E movea.l */
    r->d[3] = 7u;                                /* 0x000454 moveq */
    r->d[0] = set_word(r->d[0], 0x100Fu);        /* 0x000456 move.w */
    do {
        for (unsigned i = 0; i < 256; ++i) {     /* 0x00045A..0x000460 move.w / dbra */
            wr16(m, r->a[1], (uint16_t)r->d[0]);
            r->a[1] += 2u;
        }
        r->d[1] = set_word(r->d[1], 0xFFFFu);
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28); /* 0x000464 ror.l */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x400u)); /* 0x000466 addi.w */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u)); /* 0x00046A dbra */
    } while ((uint16_t)r->d[3] != 0xFFFFu);
    wr16(m, 0x626000u, 0x800u);                  /* 0x00046E move.w */
    r->a[7] += 4u;                               /* 0x000476 rts */
    return 0;
}

int Kk_0001C8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0001CEu);                 /* 0x0001C8 jsr $0011B6 */
    if (Kk_0011B6(m, r) < 0) return -1;
    r->a[0] = 0x00C00000u;                       /* 0x0001CE lea */
    r->d[1] = 0x800u;                            /* 0x0001D4 move.l */
    push_long(m, r, 0x0001E0u);                 /* 0x0001DA jsr $001FC4 */
    if (Kk_001FC4(m, r) < 0) return -1;
    wr16(m, 0x00C80000u, 0u);                    /* 0x0001E0 clr.w */
    push_long(m, r, 0x0001ECu);                 /* 0x0001E6 jsr $096C28 */
    if (Kk_096C28(m, r) < 0) return -1;
    push_long(m, r, 0x0001F2u);                 /* 0x0001EC jsr $00BFD4 */
    if (Kk_00BFD4(m, r) < 0) return -1;
    push_long(m, r, 0x0001F6u);                 /* 0x0001F2 jsr $000306 */
    if (Kk_000306(m, r) < 0) return -1;
    push_long(m, r, 0x0001FAu);                 /* 0x0001F6 jsr $000320 */
    if (Kk_000320(m, r) < 0) return -1;
    push_long(m, r, 0x0001FEu);                 /* 0x0001FA jsr $00041A */
    if (init_line_ram(m, r) < 0) return -1;
    push_long(m, r, 0x000202u);                 /* 0x0001FE jsr $000380 */
    if (Kk_000380(m, r) < 0) return -1;
    push_long(m, r, 0x000208u);                 /* 0x000202 jsr $0026BA */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x00020Cu);                 /* 0x000208 jsr $00032E */
    if (Kk_00032E(m, r) < 0) return -1;
    push_long(m, r, 0x000210u);                 /* 0x00020C jsr $000364 */
    if (Kk_000364(m, r) < 0) return -1;
    push_long(m, r, 0x000216u);                 /* 0x000210 jsr $007C76 */
    if (Kk_007C76(m, r) < 0) return -1;
    push_long(m, r, 0x00021Cu);                 /* 0x000216 jsr $09769E */
    if (Kk_09769E(m, r) < 0) return -1;
    push_long(m, r, 0x000222u);                 /* 0x00021C jsr $001372 */
    /* 0x0019AC reads the input bits 7..4 of the shared EEPROM port.
     * rd8 with a serial device attached only returns the DO bit. */
    f3mem_t inputs = *m;
    inputs.eeprom = NULL;
    if (Kk_001372(&inputs, r) < 0) return -1;
    push_long(m, r, 0x000228u);                 /* 0x000222 jsr $002756 */
    if (Kk_002756(m, r) < 0) return -1;
    push_long(m, r, 0x00022Eu);                 /* 0x000228 jsr $002BE0 */
    if (Kk_002BE0(m, r) < 0) return -1;
    push_long(m, r, 0x000234u);                 /* 0x00022E jsr $03D4CE */
    if (Kk_03D4CE(m, r) < 0) return -1;
    r->a[0] = r->a[5] - 0x7F00u;                 /* 0x000234 lea */
    r->pc = 0x000238u;                           /* exit before move a0,usp */
    return 0;
}
