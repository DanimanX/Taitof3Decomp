/* ROM 0x0B9882: walk the 0x10-byte-stride slot table at A1 and pick the entry
 * whose +4 word lies 1..8 below D2.w (a negative word at (A1) ends the walk and
 * backs up one entry). Then nudge the chosen entry left/right (by +/-0x10,
 * breaking ties with a bit toggled in D1.w) up to (Ea_001338() & 7) times,
 * follow one more hop when the entry's bit (number = +0E word) in the bit
 * array at 0x407584 is clear, refuse when the
 * live-object counter at A5-0x60D6 is already 6 or more, otherwise stash the
 * entry's +2/+4/+0A words in the staging block at A5-0x60C6 and install the
 * handler taken from the ROM pointer table at 0xB9CDE (indexed by the entry's
 * +0C word, then by a byte from Ea_001338()). D0 = 0 on success, 0xFFFF on
 * refusal. */
#include "ea_auto.h"

int Ea_0B9882(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    /* 0x0B9882..0x0B98A0: forward scan. */
    for (;;) {
        d0 = set_word(d0, (uint16_t)d2);                /* 0B9882 move.w d2,d0 */
        if ((int16_t)rd16(m, a1) < 0) {                 /* 0B9884 tst.w (a1) */
            a1 -= 0x10u;                                /* 0B9942 lea -$10(a1),a1 */
            goto L_9978;                                /* 0B9946 bra 0B9978 */
        }
        {
            uint16_t diff = (uint16_t)((uint16_t)d0 - rd16(m, a1 + 4u)); /* 0B988A sub.w 4(a1),d0 */

            d0 = set_word(d0, diff);
            if ((int16_t)diff <= 0)                     /* 0B988E bgt 0B9894 */
                goto L_9948;                            /* 0B9890 bra 0B9948 */
            if ((int16_t)diff <= 8)                     /* 0B9894 cmpi.w #8,d0 ; 0B9898 ble */
                goto L_9948;
        }
        a1 += 0x10u;                                    /* 0B989C lea $10(a1),a1 */
    }                                                   /* 0B98A0 bra 0B9882 */

L_9948:
    /* 0B9948: ask for a pseudo-random count. */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x0B994Eu);                         /* 0B9948 jsr 0x1338 */
    Ea_001338(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    a0 = r->a[0]; a1 = r->a[1];

    d0 = set_word(d0, (uint16_t)(d0 & 7u));             /* 0B994E andi.w #$7,d0 */
    d1 = set_word(d1, 0u);                              /* 0B9952 clr.w d1 */

    /* 0B9954 bra 0B9974: the DBRA counter is bumped before the first step. */
    for (;;) {                                          /* 0B9974 dbra d0,0B9956 */
        uint16_t ctr = (uint16_t)((uint16_t)d0 - 1u);

        d0 = set_word(d0, ctr);
        if (ctr == 0xFFFFu)
            break;
        d2 = set_word(d2, 0x0010u);                     /* 0B9956 move.w #$10,d2 */
        if ((uint16_t)d1 != 0u)                         /* 0B995A tst.w d1 ; 0B995C beq */
            d2 = set_word(d2, 0xFFF0u);                 /* 0B995E neg.w d2 */
        d3 = set_word(d3, rd16(m, a1 + 4u));            /* 0B9960 move.w 4(a1),d3 */
        if ((uint16_t)d3 ==                             /* 0B9964 cmp.w 4(a1,d2.w),d3 */
            rd16(m, a1 + 4u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2))
            a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0B9970 lea (a1,d2.w),a1 */
        else
            d1 ^= 1u;                                   /* 0B996A bchg.b #$0,d1 */
    }

L_9978:
    d0 = 0u;                                            /* 0B9978 moveq #$0,d0 */
    d0 = set_word(d0, rd16(m, a1 + 0x0Eu));             /* 0B997A move.w $e(a1),d0 */
    if (rd8(m, a5 - 0x0A7Cu + (d0 >> 3)) & (0x80u >> (d0 & 7u))) /* 0B997E bftst 0x407584{d0:1} ; 0B9984 bne */
        goto L_99A2;
    d0 = set_word(d0, 0x0010u);                         /* 0B9986 move.w #$10,d0 */
    if ((int16_t)rd16(m, a1 + 0x10u) < 0)               /* 0B998A tst.w $10(a1) ; 0B998E bge */
        d0 = set_word(d0, 0xFFF0u);                     /* 0B9990 neg.w d0 */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0B9992 lea (a1,d0.w),a1 */
    d0 = set_word(d0, rd16(m, a1 + 0x0Eu));             /* 0B9996 move.w $e(a1),d0 */
    if (!(rd8(m, a5 - 0x0A7Cu + (d0 >> 3)) & (0x80u >> (d0 & 7u)))) /* 0B999A bftst {d0:1} ; 0B99A0 beq 0B99E4 */
        goto L_99E4;

L_99A2:
    if ((int16_t)rd16(m, a5 - 0x60D6u) >= 6)            /* 0B99A2 cmpi.w #$6,A5-0x60D6 ; 0B99A8 bge */
        goto L_99EA;
    wr16(m, a5 - 0x60C6u, rd16(m, a1 + 0x02u));         /* 0B99AA move.w $2(a1),A5-0x60C6 */
    wr16(m, a5 - 0x60C4u, rd16(m, a1 + 0x04u));         /* 0B99B0 move.w $4(a1),A5-0x60C4 */
    wr16(m, a5 - 0x60C0u, rd16(m, a1 + 0x0Au));         /* 0B99B6 move.w $a(a1),A5-0x60C0 */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x0B99C2u);                         /* 0B99BC jsr 0x1338 */
    Ea_001338(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    a0 = r->a[0]; a1 = r->a[1];

    d0 = set_word(d0, (uint16_t)(d0 & 0x0Fu));          /* 0B99C2 andi.w #$f,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 1));   /* 0B99C6 lsr.w #$1,d0 */
    d1 = set_word(d1, rd16(m, a1 + 0x0Cu));             /* 0B99C8 move.w $c(a1),d1 */
    a0 = 0x0B9CDEu;                                     /* 0B99CC lea $b9cde(pc),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u); /* 0B99D2 movea.l (a0,d1.w*4),a0 */
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u)); /* 0B99D6 move.w (a0,d0.w*2),d0 */
    wr16(m, a5 - 0x60C2u, (uint16_t)d0);                /* 0B99DA move.w d0,A5-0x60C2 */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x0B99E4u);                         /* 0B99DE jsr 0x3e90 */
    if (Ea_003E90(m, r) != 0) return -1;
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    a0 = r->a[0]; a1 = r->a[1];

L_99E4:
    d0 = set_word(d0, 0u);                              /* 0B99E4 move.w #$0,d0 ; rts */
    goto done;

L_99EA:
    d0 = set_word(d0, 0xFFFFu);                         /* 0B99EA move.w #$ffff,d0 ; rts */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;
}
