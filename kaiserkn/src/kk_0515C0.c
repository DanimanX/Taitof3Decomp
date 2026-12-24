/* ROM 0x0515C0: debug menu task: build the entry list at 0x4161A6 (0x0518C2), draw it
 * (0x05181E, 0x0515CC, 0x05189A) up to the first per-character frame wait. */
#include "kk_auto.h"

/* ROM 0x051984: draw string A0, or clear A5+0x6314 words of the text layer. */
static int sub_051984(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x051984u;
    if (Kk_051984(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

int Kk_0515C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    Kk_0518C2(m, r);                                              /* 0x0515C0 jmp $518c2 */

    r->a[1] = 0x004161A6u;                                         /* 0x05181E (via 0x0515C6) */
    do {
        wr16(m, a5 + 0x630Cu, 0x000Au);                            /* 0x051824 */
        wr16(m, a5 + 0x630Eu, rd16(m, r->a[1] + 2u));              /* 0x05182A */
        wr16(m, a5 + 0x6310u, 0u);                                 /* 0x051830 */
        wr8(m, a5 + 0x6312u, 4u);                                  /* 0x051836 */
        r->a[0] = rd32(m, r->a[1] + 4u);                           /* 0x05183C */
        push_long(m, r, 0x00051846u);                              /* 0x051840 jsr $51984 */
        if (sub_051984(m, r)) {                                    /* only in an injected capture (stack over A5+0x6310): the game has just cleared the delay */
            return 0;
        }
        r->a[1] += 16u;                                            /* 0x051846 */
    } while ((int32_t)rd32(m, r->a[1]) >= 0);                      /* 0x05184A */

    r->a[1] = 0x004161A6u;                                         /* 0x0515CC */
    r->a[0] = 0x00051978u;
    push_long(m, r, 0x000515DCu);
    if (Kk_05187A(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 + 0x6312u, 0x12u);                                   /* 0x0515DC */
    push_long(m, r, 0x000515E8u);
    if (Kk_051854(m, r) < 0) {
        return -1;
    }

    wr16(m, a5 + 0x630Cu, 0x000Au);                                /* 0x05189A */
    wr16(m, a5 + 0x630Eu, 2u);
    wr16(m, a5 + 0x6310u, 4u);
    wr8(m, a5 + 0x6312u, 0x10u);
    r->a[0] = 0x0005197Au;                                         /* 0x0518B2 */
    push_long(m, r, 0x000518BCu);
    if (sub_051984(m, r)) {
        return 0;                                                  /* yielded in 0x051A14 */
    }
    return -1;                                                     /* 0x0518BC jmp $515ee (not counted: impossible, the text is longer than one letter, so drawing it yields) */
}
