/* ROM 0x0075A0: service menu "SAVE MODIFIED DATA" prompt; returns if D2 != D3 or button 7 held, else flushes DPRAM via Gl_0B5890, draws prompt/dialog via 0x001D58, and yields via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline null-terminated string from return PC to tilemap A0 (stride 0x80). */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 movea.l (a7), a1 */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);                 /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                   /* 0x001D5C beq.b */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                               /* 0x001D60 lea $80(a0), a0 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                     /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                      /* 0x001D70 rts */
}

/* ROM 0x00704E: print "ARE YOU SURE? (   /  )", draw YES/NO options, and yield 1 frame via Gl_0014F2. */
static int sGl_00704E(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x0400u);               /* 0x00704E move.w #$400, d1 */
    push_long(m, r, 0x00007058u);                       /* 0x007052 jsr $1d58.l */
    sGl_001D58(m, r);

    r->a[3] = r->a[0] - 0x380u;                         /* 0x007070 lea -$380(a0), a3 */
    r->d[7] = 1u;                                       /* 0x007074 moveq #$1, d7 */

    r->a[0] = r->a[3];                                  /* 0x0070B6 lea (a3), a0 */
    r->d[1] = set_word(r->d[1], 0x0200u);               /* 0x0070B8 move.w #$200, d1 */
    push_long(m, r, 0x000070C2u);                       /* 0x0070BC jsr $1d58.l */
    sGl_001D58(m, r);

    r->a[0] += 0x80u;                                   /* 0x0070C6 lea $80(a0), a0 */
    r->d[1] = set_word(r->d[1], 0x0400u);               /* 0x0070CA move.w #$400, d1 */
    push_long(m, r, 0x000070D4u);                       /* 0x0070CE jsr $1d58.l */
    sGl_001D58(m, r);

    r->a[0] = r->a[3] - 2u;                             /* 0x0070D8 lea -$2(a3), a0 */
    r->d[1] = set_word(r->d[1], 0x0200u);               /* 0x0070DC move.w #$200, d1 */
    push_long(m, r, 0x000070E6u);                       /* 0x0070E0 jsr $1d58.l */
    sGl_001D58(m, r);

    push_word(m, r, 1u);                                /* 0x0070EE move.w #$1, -(a7) */
    push_long(m, r, 0x000070F8u);                       /* 0x0070F2 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000070F8u)                           /* yielded to scheduler */
        return 0;
    return -1;                                          /* 0x0070F8.. (no capture resumes past yield) */
}

int Gl_0075A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((uint16_t)r->d[2] != (uint16_t)r->d[3]) {       /* 0x0075A0..0x0075A2 cmp.w d2,d3 ; bne.w $7630 */
        r->a[7] += 4u;                                  /* 0x007630 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a5 - 0x7F64u) & 0x80u); /* 0x0075A6..0x0075AA */
    if ((uint8_t)r->d[0] == 0x80u) {                    /* 0x0075AE..0x0075B2 cmpi.b #$80,d0 ; beq.b $7630 */
        r->a[7] += 4u;                                  /* 0x007630 rts */
        return 0;
    }

    push_long(m, r, 0x000075BAu);                       /* 0x0075B4 jsr $b5890.l */
    if (Gl_0B5890(m, r) < 0)
        return -1;

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;          /* 0x0075BA move.b #$20, d1 */
    wr16(m, r->a[0] - 0x300u, (uint16_t)r->d[1]);       /* 0x0075BE move.w d1, -$300(a0) */
    r->d[1] = set_word(r->d[1], 0x0400u);               /* 0x0075C2 move.w #$400, d1 */
    r->a[0] = 0x0061C18Eu;                              /* 0x0075C6 lea.l $61c18e.l, a0 */
    push_long(m, r, 0x000075D2u);                       /* 0x0075CC jsr $1d58.l */
    sGl_001D58(m, r);

    r->a[0] = 0x0061C18Au;                              /* 0x0075E6 lea.l $61c18a.l, a0 */
    push_long(m, r, 0x000075F0u);                       /* 0x0075EC jsr $704e(pc) */
    if (sGl_00704E(m, r) < 0)
        return -1;
    if (r->pc != 0x000075F0u)                           /* yielded inside 0x00704E */
        return 0;
    return -1;                                          /* 0x0075F0.. (no capture resumes past yield) */
}
