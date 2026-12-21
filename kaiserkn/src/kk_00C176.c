/* ROM 0x00C176: test-switch screen: clear scroll/line/text/palette RAM and print "PUSH TEST SWITCH" (backwards from 0x61C638, attribute 0x8F00), up to the input wait loop at 0x00C1B4. */
#include "kk_auto.h"

/* Capture: python3 kaiserkn/work/tools/inj.py 00C176 P_play2500 000276 N=6 MAXF=300
 *          F3_EXIT=00C1B4 F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_PAL=1 F3_EXITPC=1
 * 0x00C1B4 onwards polls the test switch at 0x4A0001 (input port): not translated here. */

/* ROM 0x00041A: initialize the line tables of the eight banks, the 0x620000 blocks and 0x626000. */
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

/* ROM 0x0022B2: print the NUL-terminated string that follows the jsr as words to -(A0), then return past it (word aligned). */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = rd32(m, r->a[7]);               /* 0x0022B2 movea.l (a7),a1 */

    for (;;) {
        uint8_t ch = rd8(m, p++);                /* 0x0022B4 move.b (a1)+,d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u) break;                     /* 0x0022B6 beq.b */
        r->a[0] -= 2u;                           /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    p = (p + 1u) & ~1u;                          /* 0x0022BE addq.l ; 0x0022C0 bclr */
    wr32(m, r->a[7], p);                         /* 0x0022C4 move.l d6,(a7) */
    r->a[1] = p;                                 /* 0x0022BC/0x0022C6 exg d6,a1 (twice) */
    r->a[7] += 4u;                               /* 0x0022C8 rts */
}

int Kk_00C176(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00C17Cu);                  /* 0x00C176 jsr $0007E0 */
    if (Kk_0007E0(m, r) < 0) return -1;
    push_long(m, r, 0x00C182u);                  /* 0x00C17C jsr $00041A */
    if (init_line_ram(m, r) < 0) return -1;
    push_long(m, r, 0x00C188u);                  /* 0x00C182 jsr $000380 */
    if (Kk_000380(m, r) < 0) return -1;
    push_long(m, r, 0x00C18Eu);                  /* 0x00C188 jsr $00032E */
    if (Kk_00032E(m, r) < 0) return -1;
    push_long(m, r, 0x00C194u);                  /* 0x00C18E jsr $000364 */
    if (Kk_000364(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x8F00u);        /* 0x00C194 move.w */
    r->a[0] = 0x0061C638u;                       /* 0x00C198 lea */
    push_long(m, r, 0x00C1A2u);                  /* 0x00C19E jsr $0022B2 ("PUSH TEST SWITCH\0" at 0x00C1A2) */
    print_inline(m, r);
    r->pc = 0x00C1B4u;                           /* capture exit: start of the test-switch wait loop */
    return 0;
}
